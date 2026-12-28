"""Verificación externa y renovación exclusiva de fechas de una distribución aprobada."""
from pathlib import Path
import os,json,hashlib,subprocess as sp,tempfile,urllib.request as http,sys,time,re
from email.utils import parsedate_to_datetime,format_datetime
from datetime import datetime,timezone
base=Path(__file__).resolve().parent
url='https://wonderskydive.github.io/birdtray/'
release='apt/dists/resolute/'
key='apt/keys/birdtray.gpg'
def require(ok,why):
    if not ok: raise ValueError(why)
def digest(b):return hashlib.sha256(b).hexdigest()
def get(u):
    with http.urlopen(http.Request(u,headers={'User-Agent':'Birdtray-monitor/1','Cache-Control':'no-cache'}),timeout=7) as r:
        require(r.geturl().startswith('https://'),'Redirección insegura')
        b=r.read(4000001)
        require(len(b)<4000001,'Respuesta demasiado grande')
        return b
def stamp(b,label):
    value=re.search('^'+label+': (.+)$',b.decode(),re.M)[1]
    dt=parsedate_to_datetime(value)
    if dt.tzinfo is None:
        require(value.endswith(' -0000'),'Falta zona UTC en '+label)
        dt=dt.replace(tzinfo=timezone.utc)
    return int(dt.timestamp())
def utcdate(epoch):
    return format_datetime(datetime.fromtimestamp(epoch,timezone.utc))
def dated(template,now):
    return template.replace('\nDate:\n','\nDate: '+utcdate(now)+'\n').replace('\nValid-Until:\n','\nValid-Until: '+utcdate(now+90*86400)+'\n')
def validate(raw,cfg,now):
    body=raw.decode()
    require(re.sub(r'^(Date|Valid-Until): [^\n]+',r'\1:',body,flags=re.M)==cfg['plantilla'],'Contenido de Release inesperado')
    start,end=stamp(raw,'Date'),stamp(raw,'Valid-Until')
    require(start<=now+10 and start<end<=start+90*86400,'Fechas de Release incorrectas')
    return start,end
def channels(cfg):
    templates=cfg.get('suites',{'resolute':cfg['plantilla']})
    require(set(templates) in ({'resolute'},{'resolute','stonking'}),'Distribuciones inesperadas')
    for suite,template in templates.items():
        require(f'\nSuite: {suite}\n' in template and f'\nCodename: {suite}\n' in template,'Canal incorrecto')
        yield 'apt/dists/'+suite+'/',dict(cfg,plantilla=template)

def verify(read,cfg,now,allow_old=False,aligned=False):
    for f,sha in cfg['archivos'].items():
        require(digest(read(f))==sha,'SHA256 inesperado en '+f)
    checks=[single(read,sub,now,allow_old,path) for path,sub in channels(cfg)]
    require(not aligned or len(set(x[:2] for x in checks))==1,'Fechas de publicación distintas')
    return min(x[0] for x in checks),min(x[1] for x in checks),checks[0][2]

def single(read,cfg,now,allow_old,release):
    with tempfile.TemporaryDirectory() as tmp:
        t=Path(tmp);k=t/'public.gpg';k.write_bytes(read(key))
        for f in ('Release','InRelease','Release.gpg'):(t/f).write_bytes(read(release+f))
        raw=(t/'Release').read_bytes()
        for signed in ("InRelease","Release.gpg"):
            data=(t/signed).read_bytes()
            require(data.endswith(b"-----END PGP SIGNATURE-----\n") and data.count(b"-----BEGIN PGP SIGNATURE-----")==1,"Formato de firma inesperado")
        for args in [['Release.gpg','Release'],['--output','extraido','InRelease']]:
            out=sp.check_output(['gpgv','--homedir',tmp,'--keyring',k,'--status-fd','1',*args],cwd=t,stderr=sp.PIPE,text=True)
            valid=[x.split() for x in out.splitlines() if x.startswith('[GNUPG:] VALIDSIG ')]
            require(len(valid)==1 and valid[0][2] in cfg['firmantes'] and valid[0][-1]==cfg['principal'],'Firmante desconocido')
        require(raw==(t/'extraido').read_bytes(),'InRelease no coincide')
        info=sp.check_output(['gpg','--homedir',tmp,'--no-autostart','--with-colons','--show-keys',k],stderr=sp.PIPE,text=True)
        expiries={}
        for line in info.splitlines():
            a=line.split(':')
            if a[0] in ('pub','sub'): expiry=int(a[6]);require(a[1]!='r','Clave revocada')
            if a[0]=='fpr':expiries[a[9]]=expiry
        require(set(expiries)==set([cfg['principal']]+cfg['firmantes']),'Huellas distintas')
        start,end=validate(raw,cfg,now)
        require(allow_old or (end>now and min(expiries.values())>now),'Índice o clave caducados')
        return start,end,expiries
def renew(site,cfg,home,now):
    read=lambda f:(site/f).read_bytes()
    signer=cfg['automatica']
    require(signer in cfg['firmantes'],'Falta autorizar la subclave automática')
    start,end,exp=verify(read,cfg,now,True)
    require(min(exp[signer],exp[cfg['principal']])>now+90*86400,'Renovar claves antes de firmar por 90 días')
    for release,sub in channels(cfg):
        rel=site/release
        text=dated(sub['plantilla'],now)
        (rel/'Release').write_text(text)
        for f,flags in [('InRelease',['--clearsign']),('Release.gpg',['--armor','--detach-sign'])]:
            sp.run(['gpg','--homedir',home,'--batch','--yes','--pinentry-mode','loopback','--passphrase-fd','0','--local-user',signer+'!','--digest-algo','SHA256','--output',rel/f,*flags,rel/'Release'],input=os.environ['BT_PASS'].encode(),check=True)
    require(verify(read,cfg,now,aligned=True)[:2]==(now,now+90*86400),'Fechas finales incorrectas')
def run(site,cfg,now):
    require(not any(f.is_symlink() for f in site.rglob('*')),'Enlace inesperado')
    require({str(f.relative_to(site)) for f in site.rglob('*') if f.is_file()}==set(cfg['archivos'])|{release+x for release,_ in channels(cfg) for x in ['Release','InRelease','Release.gpg']},'Archivos sin autorizar')
    with tempfile.TemporaryDirectory() as tmp:
        try:
            import base64
            sp.run(['gpg','--homedir',tmp,'--batch','--import',site/key],check=True)
            (Path(tmp)/'sub.bin').write_bytes(base64.b64decode(os.environ.pop('BT_SUBKEY'),validate=True))
            sp.run(['gpg','--homedir',tmp,'--batch','--pinentry-mode','loopback','--passphrase-fd','0','--import',str(Path(tmp)/'sub.bin')],input=os.environ['BT_PASS'].encode(),check=True)
            out=sp.check_output(['gpg','--homedir',tmp,'--with-colons','--list-secret-keys'],text=True)
            flags=[x.split(':')[14] for x in out.splitlines() if x.startswith(('sec:','ssb:'))]
            require(flags.count('+')==1 and flags[0]=='#','Se requiere exclusivamente la subclave automática')
            private=[]
            for row in out.splitlines():
                parts=row.split(':')
                if parts[0] in ('sec','ssb'): available=parts[14]=='+'
                if parts[0]=='fpr' and available: private.append(parts[9])
            require(private==[cfg['automatica']] and len(list((Path(tmp)/'private-keys-v1.d').glob('*.key')))==1,'Material privado inesperado')
            renew(site,cfg,tmp,now)
        finally:sp.run(['gpgconf','--homedir',tmp,'--kill','gpg-agent'])
if __name__=='__main__':
    cfg=json.loads((base/'autorizado.json').read_text())
    now=int(time.time())
    if sys.argv[1]=='firmar':run(Path('public').resolve(),cfg,now)
    else:
        # dual publication v1
        if sys.argv[1]=='plan' and os.environ.get('GITHUB_EVENT_NAME')=='push' and os.environ.get('GITHUB_REF')=='refs/heads/main':
            event=json.loads(Path(os.environ['GITHUB_EVENT_PATH']).read_text())
            commit=event.get('head_commit') or {}
            expected='Birdtray publish '+digest((base/'autorizado.json').read_bytes())
            if commit.get('message')==expected and commit.get('id')==os.environ.get('GITHUB_SHA'):
                with open(os.environ['GITHUB_OUTPUT'],'a') as f:print('due=true',file=f)
                sys.exit(0)
        start,end,_=verify(lambda f:get(url+f),cfg,now,True,aligned=sys.argv[1]=='comprobar')
        age=now-start
        if sys.argv[1]=='comprobar':require(age<86400 and end>now,'Despliegue pendiente o antiguo')
        elif sys.argv[1]=='plan':
            with open(os.environ['GITHUB_OUTPUT'],'a') as f:print('due='+str(age>=30*86400 or end-now<=15*86400).lower(),file=f)
