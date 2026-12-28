#!/bin/bash
# Ensayo aislado. Solo genera archivos, nunca instala o publica.
set -euo pipefail
umask 022
here=$(dirname "$(realpath "$0")")
app=$(realpath "$1")
key=$(realpath "$2")
out=$(realpath -m "$3")
uri=${4:-https://wonderskydive.github.io/birdtray/apt/}
case "$uri" in https://wonderskydive.github.io/birdtray/apt/|file:/tmp/fixture/repo/) ;; *) exit 2;; esac
test "$(dpkg-deb -f "$app" Package)" = birdtray
test "$(dpkg-deb -f "$app" Architecture)" = amd64
test "$(dpkg-deb -f "$key" Package)" = birdtray-archive-keyring
test "$(dpkg-deb -f "$key" Architecture)" = all
ver=$(dpkg-deb -f "$app" Version)
kv=$(dpkg-deb -f "$key" Version)
[[ "$ver" =~ ^[0-9.]+-[0-9]+\.(resolute|stonking)[0-9]+$ && "$kv" =~ ^[0-9]+$ ]]
suite=${ver##*.}; suite=${suite%%[0-9]*}

export SOURCE_DATE_EPOCH=$(dpkg-deb --fsys-tarfile "$app" | tar -tv --full-time --utc | awk 'NR==1 {print $4" "$5}' | xargs -I{} date -ud '{}' +%s)
[[ "$SOURCE_DATE_EPOCH" =~ ^[0-9]+$ ]]
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
ring=/usr/share/keyrings/birdtray-archive-keyring.gpg
boot=/usr/share/birdtray/initial-archive-keyring.gpg
target=/usr/share/birdtray/repository.sources
dpkg-deb -x "$key" "$tmp/key"
test -s "$tmp/key$ring"
mkdir "$out"
mkdir "$out"/{directa,con-apt,indice}
cp "$app" "$out/directa/birdtray_${ver}_amd64.deb"
cp "$key" "$out/indice/birdtray-archive-keyring_${kv}_all.deb"
for i in 1 2; do
 d="$tmp/build$i"
 dpkg-deb -R "$app" "$d"
 test -z "$(find "$d/DEBIAN" ! -name DEBIAN ! -name control ! -name md5sums -print)"
 mkdir -p "$d/usr/share/birdtray"
 sed -i "/^Version:/s/$/+repo$i/" "$d/DEBIAN/control"
 signed=$ring
 folder=indice
 if [ "$i" = 1 ]; then
   folder=con-apt
   cp "$tmp/key$ring" "$d$boot"
   signed=$boot
   install -m755 "$here/postinst" "$d/DEBIAN/postinst"
   sed -i 's/^Description:.*/Description: Birdtray for Thunderbird with APT repository/' "$d/DEBIAN/control"
   sed -i "/^Description:/a\\ This package also configures the signed Birdtray APT repository to receive future updates through APT and Discover." "$d/DEBIAN/control"
 else
   sed -i "s/^Depends: /Depends: birdtray-archive-keyring (>= $kv), /" "$d/DEBIAN/control"
 fi
 sed "s/@SUITE@/$suite/g" "$here/preinst" > "$d/DEBIAN/preinst"
 chmod 755 "$d/DEBIAN/preinst"
 install -m755 "$here/postrm" "$d/DEBIAN/postrm"
 printf 'Types: deb\nURIs: %s\nSuites: %s\nComponents: main\nArchitectures: amd64\nSigned-By: %s\n' "$uri" "$suite" "$signed" > "$d$target"
 (cd "$d"; find usr -type f -print0 | LC_ALL=C sort -z | xargs -0 md5sum > DEBIAN/md5sums)
 dpkg-deb --root-owner-group -b "$d" "$out/$folder/birdtray_${ver}+repo${i}_amd64.deb"
done
(cd "$out"; sha256sum */*.deb > SHA256SUMS)
