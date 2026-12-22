#!/bin/bash
# Task 4: card-data protection test and removable kernel services, saved to output.txt
# (the start-up comparison is in boot_test.sh, the update count in count_updates.py)
cd "$(dirname "$0")" || exit 1
{
  echo "CSA04 Assignment 1 - Task 4 - Vino Aldrin E - 192511481"
  echo "$(TZ=IST-5:30 date '+%d-%m-%Y %H:%M:%S IST')   $(whoami)@$(hostname)"
  echo "$(grep PRETTY_NAME /etc/os-release | cut -d'"' -f2), $(uname -sr), $(nproc) CPUs, $(gcc --version | head -1)"
  echo '$ gcc -std=c11 -Wall -Wextra -O2 -o kiosk_isolation kiosk_isolation.c && sudo ./kiosk_isolation'
  gcc -std=c11 -Wall -Wextra -O2 -o kiosk_isolation kiosk_isolation.c && ./kiosk_isolation
  echo; echo '$ bash rtos/removable_services.sh        # train-control kernel, bytes'; bash rtos/removable_services.sh
} 2>&1 | tee output.txt
