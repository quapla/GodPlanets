#!/bin/bash
# android.sh OUT.apk [x86_64]   the app for Android (arm64), signed with the key in $GP_KEY (godplanets.keystore, passwort.txt); needs the Android SDK/NDK
set -e; OUT=$(realpath -m "$1"); cd "$(dirname "$0")/../.."; K=${GP_KEY:?folder of the key}; P=android; [ "$2" = x86_64 ] && P=androidx86
rm -f android/vpa64.zip; mkdir -p android; T=$(mktemp -d); cp vpa64/{DISTTABL.DAT,FCODES.TXT,PICTURES.GP,VPA64.HLP,VPA64_RUS.HLP,VPA64.INI,VPA64.MSG,VPA64RUS.FNT} $T/; touch -t 202601010000 $T/*; (cd $T; TZ=UTC zip -qX9 "$OLDPWD/android/vpa64.zip" *)
bash tools/build/ext.sh $P | tail -1; C=$(mktemp); cp export_presets.cfg $C; trap 'cp $C export_presets.cfg' EXIT
[ $P = android ] || sed -i 's/arm64-v8a=true/arm64-v8a=false/; s/x86_64=false/x86_64=true/' export_presets.cfg
export GODOT_ANDROID_KEYSTORE_RELEASE_PATH=$K/godplanets.keystore GODOT_ANDROID_KEYSTORE_RELEASE_USER=godplanets; GODOT_ANDROID_KEYSTORE_RELEASE_PASSWORD=$(cat $K/passwort.txt) godot --headless --path . --export-release Android "$OUT"
