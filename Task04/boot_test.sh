#!/bin/bash
# Task 4: boots the reduced kiosk OS and the full desktop OS on the same emulated PC (2 CPUs, no hardware
# virtualisation) and compares start-up time, storage and memory. Images: kiosk_image/build.sh, full_desktop/build.sh
cd "$(dirname "$0")" || exit 1
L=${LAB:-.}; Q="qemu-system-x86_64 -machine q35 -cpu max -smp 2 -accel tcg,thread=multi -kernel $L/vmlinuz -vga std -no-reboot"
boot() {                                            # name, log, extra options...
  local n=$1 log=$2; shift 2; rm -f "$log"; local t0=$(date +%s%N)
  $Q -name "$n" -serial "file:$log" "$@" >/dev/null 2>&1 & P=$!
  until grep -q READY "$log" 2>/dev/null; do sleep 0.1; kill -0 $P 2>/dev/null || { echo "$n stopped"; return; }; done
  T=$(awk -v a=$t0 -v b=$(date +%s%N) 'BEGIN {printf "%.1f", (b-a)/1e9}')
  until grep -q "REPORT DONE" "$log"; do sleep 0.5; done
}
val() { grep -a -m1 "$2" "$1" | tr -d '\r'; }
echo "booting the reduced kiosk OS ..."
boot "Metro ticket kiosk" /tmp/kiosk.log -m 2048 -initrd $L/kiosk.img -append "console=tty0 console=ttyS0 vga=0x344 quiet"
k=$T; ks=$(( ($(stat -c %s $L/vmlinuz) + $(stat -c %s $L/kiosk.img)) / 1000 )); km=$(val /tmp/kiosk.log Mem: | awk '{print $3}'); kp=$(val /tmp/kiosk.log processes: | awk '{print $2}')
[ -n "$KEEP" ] || kill $P; echo "  ready after $k s"
echo "booting the full desktop OS ..."
boot "Full desktop OS" /tmp/full.log -m 4096 -initrd $L/full.initrd -append "root=/dev/vda rw console=tty0 console=ttyS0 vga=0x344 quiet splash" \
  -drive file=$L/full.img,if=virtio,format=raw,cache=unsafe -nic user,model=virtio,restrict=on
f=$T; fs=$(du -xsm "${FULLROOT:-/tmp/full}" 2>/dev/null | cut -f1); fm=$(val /tmp/full.log Mem: | awk '{print $3}'); fp=$(val /tmp/full.log processes: | awk '{print $2}'); sv=$(val /tmp/full.log "services running" | awk '{print $3}')
kill $P; echo "  ready after $f s"; echo
printf '%-44s %14s %14s\n' "" "reduced kiosk" "full desktop"
printf '%-44s %14s %14s\n' "power-on until the screen is ready (s)" "$k" "$f" "storage for kernel and system (MB)" "$(awk -v k=$ks 'BEGIN {printf "%.1f", k/1000}')" "$fs" \
  "memory in use after start (MB)" "$km" "$fm" "user programs running" "$kp" "$fp" "background services running" "0" "$sv"
