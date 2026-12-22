#!/bin/bash
# builds full.img: Ubuntu 24.04 with the complete ubuntu-desktop package set and its default services
# needs root, mmdebstrap and about 8 GB of disk space
cd "$(dirname "$0")" || exit 1
R=${1:-/tmp/full}
[ -d "$R" ] || mmdebstrap --variant=important --include=ubuntu-minimal,ubuntu-standard,ubuntu-desktop,linux-image-virtual \
  --aptopt='Apt::Install-Recommends "true"' --dpkgopt='force-unsafe-io' noble "$R" \
  "deb http://archive.ubuntu.com/ubuntu noble main restricted universe" \
  "deb http://archive.ubuntu.com/ubuntu noble-updates main restricted universe" \
  "deb http://archive.ubuntu.com/ubuntu noble-security main restricted universe" || exit 1
echo metro-kiosk > "$R/etc/hostname"
echo "/dev/vda / ext4 defaults 0 1" > "$R/etc/fstab"
install -m 755 boot-report.sh "$R/usr/local/bin/"; install -m 644 boot-report.service "$R/etc/systemd/system/"
ln -sf /etc/systemd/system/boot-report.service "$R/etc/systemd/system/multi-user.target.wants/"
rm -f "${2:-full.img}"; truncate -s 7G "${2:-full.img}" && mke2fs -q -t ext4 -d "$R" "${2:-full.img}"
ls -l "${2:-full.img}"
