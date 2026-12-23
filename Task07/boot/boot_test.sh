#!/bin/bash
# Task 7: builds the module for the kernel of the disk image and boots Ubuntu on an emulated PC with UEFI firmware (OVMF) and a boot loader (systemd-boot)
# needs: qemu-system-x86, ovmf, systemd-boot-efi, dosfstools, mtools, gcc, make and the full Ubuntu image of Task 4 (Task04/full_desktop/build.sh)
# usage: sudo bash boot_test.sh full.img KERNEL_HEADERS_DIR        SHOW=1 opens the screen of the PC in a window
set -e
IMG=$1; KDIR=$2; HERE=$(cd "$(dirname "$0")"; pwd); W=${TMPDIR:-/tmp}/task7; mkdir -p $W/m
make -s -C "$HERE" KDIR="$KDIR" > $W/make.log 2>&1 || { cat $W/make.log; exit 1; }
mount -o loop "$IMG" $W/m
K=$(ls $W/m/lib/modules | head -1); mkdir -p $W/m/opt/task7
cp "$HERE/brake_sensor.ko" "$HERE/evidence.sh" $W/m/opt/task7/
printf '[Unit]\nDescription=Evidence for Task 7\n[Service]\nType=simple\nExecStart=/bin/bash /opt/task7/evidence.sh\n[Install]\nWantedBy=multi-user.target\n' > $W/m/etc/systemd/system/task7.service
ln -sf /etc/systemd/system/task7.service $W/m/etc/systemd/system/multi-user.target.wants/task7.service
rm -f $W/m/etc/systemd/system/multi-user.target.wants/boot-report.service
rm -f $W/esp.img; truncate -s 100M $W/esp.img; mkfs.vfat -F 32 $W/esp.img > /dev/null
printf 'default ubuntu.conf\ntimeout 2\n' > $W/loader.conf
printf 'title Ubuntu 24.04\nlinux /vmlinuz\ninitrd /initrd.img\noptions root=/dev/vdb rw console=tty0 systemd.unit=multi-user.target\n' > $W/ubuntu.conf
mmd -i $W/esp.img ::/EFI ::/EFI/BOOT ::/loader ::/loader/entries
mcopy -i $W/esp.img /usr/lib/systemd/boot/efi/systemd-bootx64.efi ::/EFI/BOOT/BOOTX64.EFI
mcopy -i $W/esp.img $W/loader.conf ::/loader/loader.conf; mcopy -i $W/esp.img $W/ubuntu.conf ::/loader/entries/ubuntu.conf
mcopy -i $W/esp.img $W/m/boot/vmlinuz-$K ::/vmlinuz; mcopy -i $W/esp.img $W/m/boot/initrd.img-$K ::/initrd.img
umount $W/m; cp /usr/share/OVMF/OVMF_VARS_4M.fd $W/vars.fd
make -s -C "$HERE" KDIR="$KDIR" clean > /dev/null 2>&1
qemu-system-x86_64 -machine q35 -cpu max,-hypervisor -smp 2 -m 4096 -accel tcg,thread=multi \
 -drive if=pflash,format=raw,unit=0,readonly=on,file=/usr/share/OVMF/OVMF_CODE_4M.fd -drive if=pflash,format=raw,unit=1,file=$W/vars.fd \
 -drive file=$W/esp.img,if=virtio,format=raw -drive file="$IMG",if=virtio,format=raw,cache=unsafe,snapshot=on \
 -nic none -vga std -display $([ -n "$SHOW" ] && echo gtk,show-menubar=off || echo none) -serial stdio -monitor unix:$W/mon,server,nowait -no-reboot < /dev/null 2>/dev/null \
 | tr -d '\r' | sed -u -n '/== 1\./,/== END/p' | tee "$HERE/boot_output.txt"
