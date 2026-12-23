#!/bin/bash
# runs inside the booted Ubuntu and prints the evidence for Task 7 on the serial line
exec > /dev/ttyS0 2>&1
state=$(systemctl is-system-running --wait)
echo "== 1. $(. /etc/os-release; echo $PRETTY_NAME), kernel $(uname -r), system state: $state"
echo "== 2. systemd-analyze"; systemd-analyze | grep -v never
echo "== 3. systemd-analyze critical-chain"; SYSTEMD_COLORS=0 systemd-analyze critical-chain --no-pager | tail -n +4 | head -11 | cut -c1-100
echo "== 4. systemd-analyze blame (slowest services)"; systemd-analyze blame --no-pager | head -5
echo "== 5. dmesg"; dmesg | grep -E "Linux version|Command line|efi: EFI|DMI:|Brought up|Freeing unused kernel image \(initmem|Run /init|systemd\[1\]: systemd .* running|EXT4-fs .*: mounted" | cut -c1-104
echo "== 6. first process"; ps -o pid,ppid,cmd -p 1,2
echo "== 7. a loadable kernel module changes the running kernel"
cd /opt/task7
echo "\$ cat /proc/brake_sensor"; cat /proc/brake_sensor
echo "\$ insmod brake_sensor.ko limit=70"; insmod brake_sensor.ko limit=70 && lsmod | head -1 && lsmod | grep brake
for i in 1 2 3 4; do cat /proc/brake_sensor; done
echo "\$ rmmod brake_sensor"; rmmod brake_sensor; cat /proc/brake_sensor
dmesg | grep "brake_sensor:" | tail -2 | cut -c1-100
echo "the kernel was not restarted: up for $(cut -d. -f1 /proc/uptime) s, $(lsmod | tail -n +2 | wc -l) modules loaded"
echo "== END"; sync; systemctl poweroff
