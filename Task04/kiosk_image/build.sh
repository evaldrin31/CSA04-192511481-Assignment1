#!/bin/bash
# builds kiosk.img, the complete user part of the reduced kiosk OS (needs: musl-tools busybox-static cpio)
cd "$(dirname "$0")" || exit 1
python3 make_font.py
musl-gcc -static -Os -s -Wall -Wextra -idirafter /usr/include -idirafter /usr/include/x86_64-linux-gnu -o kiosk_ui kiosk_ui.c || exit 1
r=$(mktemp -d); mkdir -p "$r"/{bin,proc,sys,dev}
cp /bin/busybox kiosk_ui "$r/bin/"; cp init "$r/init"; chmod +x "$r/init"
for c in sh mount sleep ps grep free head echo ls wc find; do ln -s busybox "$r/bin/$c"; done
(cd "$r" && find . | cpio -o -H newc --quiet | gzip -9) > "${1:-kiosk.img}"; rm -rf "$r"
ls -l "${1:-kiosk.img}"
