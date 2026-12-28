// Community edition. Only check for updates. Never execute downloaded files.
#include "autoupdater.h"
#include <QNetworkReply>
#include <QSettings>
#include <QTimer>
#include <QFile>
#include <QDesktopServices>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>
#include <QVersionNumber>
#include <QLocale>
#include <QDateTime>

static QString root() { return "https://wonderskydive.github.io/birdtray/"; }
static QByteArray readFile(const QString &path) {
    QFile f(path);
    return f.open(QIODevice::ReadOnly) ? f.read(65536) : QByteArray();
}
static QSettings *history() {
    static QSettings settings("WonderSkydive", "BirdtrayUpdates");
    return &settings;
}
QString AutoUpdater::text(const char *es, const char *en) {
    return QString::fromUtf8(QLocale::system().language()==QLocale::Spanish ? es : en);
}
QString AutoUpdater::channel(const QByteArray &os) {
    QMap<QByteArray,QByteArray> fields;
    for (auto line : os.split('\n')) {
        int i=line.indexOf('=');
        if (i>0) fields.insert(line.left(i),line.mid(i+1).trimmed().replace("\"","").replace("'",""));
    }
    if (fields["ID"]!="ubuntu") return {};
    return QString::fromLatin1(fields.value("VERSION_CODENAME"));
}
// Compare application and Debian packaging revision, ignoring +repo transport suffixes.
int AutoUpdater::compare(const QString &a,const QString &b) {
    static const QRegularExpression format(R"(^([0-9]{1,6}\.[0-9]{1,6}\.[0-9]{1,6})-([0-9]{1,6})$)");
    auto x=format.match(a), y=format.match(b);
    if (!x.hasMatch() || !y.hasMatch()) return -2;
    int d=QVersionNumber::compare(QVersionNumber::fromString(y.captured(1)),QVersionNumber::fromString(x.captured(1)));
    if (!d) d=y.captured(2).toInt()-x.captured(2).toInt();
    return d>0 ? 1 : d<0 ? -1 : 0;
}
AutoUpdater::AutoUpdater(QObject *parent):QObject(parent) {
    suite=channel(readFile("/etc/os-release"));
    const QString build=QString::fromLatin1(readFile("/usr/share/birdtray/build-version").trimmed());
    installed=build.section('.',0,2);
    if (suite.isEmpty() || build!=installed+"."+suite+"1" || compare(installed,installed)!=0)
        suite.clear();
    if (!suite.isEmpty() && history()->value("suite").toString()==suite) {
        latest=history()->value("latest").toString();
        available=compare(installed,latest)==1;
    }
}
void AutoUpdater::schedule(bool enabled) {
    if (!enabled || busy || suite.isEmpty()) return;
    auto elapsed=history()->value("attempt").toDateTime().secsTo(QDateTime::currentDateTimeUtc());
    if (!history()->contains("attempt") || elapsed<0 || elapsed>=86400) checkForUpdates();
}
void AutoUpdater::checkForUpdates(bool interactive) {
    manual |= interactive;
    if (busy) return;
    if (suite.isEmpty()) {
        finish(text("No hay un canal validado para esta combinación de sistema y paquete. Consulta las versiones compatibles.",
                    "No verified channel for this system and package. Check supported versions."));
        return;
    }
    busy=true;
    history()->setValue("attempt",QDateTime::currentDateTimeUtc());
    QNetworkRequest req(QUrl(root()+"versions.json"));
    req.setAttribute(QNetworkRequest::RedirectPolicyAttribute,QNetworkRequest::ManualRedirectPolicy);
    req.setTransferTimeout(12000);
    auto *reply=network.get(req);
    QTimer::singleShot(15000,reply,[reply]{if(reply->isRunning()) reply->abort();});
    connect(reply,&QIODevice::readyRead,reply,[reply]{if(reply->bytesAvailable()>65536) reply->abort();});
    connect(reply,&QNetworkReply::finished,this,[this,reply] {
        reply->deleteLater();
        if (reply->error() || reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt()!=200 || reply->bytesAvailable()>65536) {
            finish(text("No se pudo consultar la versión. Inténtalo más tarde.","Version check failed. Try again later."));
            return;
        }
        auto json=QJsonDocument::fromJson(reply->readAll()).object();
        auto channels=json.value("channels").toObject();
        auto next=channels.value(suite).toString();
        if (json.value("schema").toInt()!=1 || channels.isEmpty() || (channels.contains(suite) && compare(installed,next)==-2)) {
            finish(text("Datos de actualización incorrectos.","Invalid update information."));
            return;
        }
        if (!channels.contains(suite)) {
            finish(text("Canal no disponible. Consulta las versiones compatibles.","Channel unavailable. Check supported versions."));
            return;
        }
        latest=next;
        history()->setValue("suite",suite);
        history()->setValue("latest",next);
        available=compare(installed,next)==1;
        history()->setValue("success",QDateTime::currentDateTimeUtc());
        finish({});
    });
}
static bool usesApt(const QString &suite) {
    auto entry=readFile("/etc/apt/sources.list.d/birdtray.sources");
    return entry.contains("URIs: https://wonderskydive.github.io/birdtray/apt") &&
           entry.contains("Suites: "+suite.toLatin1()) && !entry.toLower().contains("enabled: no");
}
void AutoUpdater::finish(const QString &error) {
    busy=false;
    const bool show=manual;
    manual=false;
    status=error;
    if (error.isEmpty()) {
        if (!available) status=text("Birdtray está al día.","Birdtray is up to date.");
        else status=usesApt(suite)
            ? text("Actualiza mediante Discover o APT.","Update through Discover or APT.")
            : text("Nueva versión disponible. Si ya usas APT, actualiza desde tu gestor.","Update available. If using APT, update through your package manager.");
    }
    emit displayChanged();
    emit onCheckUpdateFinished(available,error);
    if (!show) return;
    auto *box=new QMessageBox(QMessageBox::Information,"Birdtray",summary(),QMessageBox::Close);
    box->setAttribute(Qt::WA_DeleteOnClose);
    box->setTextFormat(Qt::PlainText);
    auto *site=box->addButton(text("Ver versiones compatibles","Supported versions"),QMessageBox::ActionRole);
    connect(site,&QPushButton::clicked,this,[this]{openSite();});
    if (available) {
        auto *news=box->addButton(text("Ver novedades","Release notes"),QMessageBox::ActionRole);
        connect(news,&QPushButton::clicked,this,[this]{openSite(true);});
    }
    box->show();
}
void AutoUpdater::openSite(bool news) const {
    // All destinations are fixed locally, never supplied by the feed.
    QString path=suite=="stonking" ? text("stonking.html","stonking-en.html") : text("","en.html");
    QDesktopServices::openUrl(QUrl(news ? QString("https://github.com/WonderSkydive/birdtray/releases") : root()+path+"#downloads"));
}
QString AutoUpdater::summary() const {
    auto date=history()->value("success").toDateTime().toLocalTime();
    return text("Instalada: ","Installed: ")+(installed.isEmpty()?"—":installed)+"  "+suite+
        text("\nÚltima versión consultada: ","\nLast known version: ")+(latest.isEmpty()?"—":latest)+
        text("\nÚltima consulta correcta: ","\nLast successful check: ")+
        (date.isValid()?QLocale().toString(date,QLocale::ShortFormat):"—")+"\n"+status;
}
void AutoUpdater::attach(QAction *action) {
    auto refresh=[this,action]{
        action->setText(available ? text("Birdtray %1 disponible…","Birdtray %1 available…").arg(latest)
                                  : text("Comprobar actualizaciones…","Check for updates…"));
    };
    refresh();
    connect(this,&AutoUpdater::displayChanged,action,refresh);
    connect(action,&QAction::triggered,this,[this]{checkForUpdates(true);});
}
