#!/bin/sh
# measuring helper inside the full desktop OS: prints the state of the finished boot on the serial line
until systemctl -q is-active gdm.service; do sleep 0.5; done
echo "DESKTOP READY: login manager started $(cut -d' ' -f1 /proc/uptime) s after the kernel started"
sleep 15
echo "services running: $(systemctl list-units --type=service --state=running --no-legend | wc -l)"
echo "processes: $(ps -e -o ppid=,pid= | awk '$1!=2 && $2!=2' | wc -l) user programs"
free -m | head -2
echo REPORT DONE
sync
