#!/bin/sh
set -eu
cd "$(dirname "$0")"
make -B FINALPACKAGE=1
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
mkdir "$tmp/Payload"
app=Payload/FlapeeBird.app
cp -R ".theos/obj/FlapeeBird.app" "$tmp/Payload/"
(
 cd "$tmp"
 plutil -lint "$app/Info.plist"
 codesign --force --sign - --digest-algorithm=sha1,sha256 "$app"
 codesign --verify --verbose=2 "$app"
 codesign -dv "$app" 2>&1
 test "$(lipo -archs "$app/FlapeeBird")" = armv7
 COPYFILE_DISABLE=1 zip -qrX out.ipa Payload
 unzip -tq out.ipa
)
mv "$tmp/out.ipa" FlapeeBird.ipa
