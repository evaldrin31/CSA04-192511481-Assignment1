#!/bin/bash
# Task 3: service request cost, faulty driver and kernel sizes, saves everything to output.txt
cd "$(dirname "$0")" || exit 1
{
  echo "CSA04 Assignment 1 - Task 3 - Vino Aldrin E - 192511481"
  echo "$(TZ=IST-5:30 date '+%d-%m-%Y %H:%M:%S IST')   $(whoami)@$(hostname)"
  echo "$(grep PRETTY_NAME /etc/os-release | cut -d'"' -f2), $(uname -sr), $(nproc) CPUs, $(gcc --version | head -1)"
  echo '$ gcc -std=c11 -Wall -Wextra -O2 -o service_cost service_cost.c && ./service_cost'
  gcc -std=c11 -Wall -Wextra -O2 -o service_cost service_cost.c && ./service_cost
  echo; echo '$ gcc -std=c11 -Wall -Wextra -O2 -o driver_fault driver_fault.c && ./driver_fault'
  gcc -std=c11 -Wall -Wextra -O2 -o driver_fault driver_fault.c && ./driver_fault
  echo; echo '$ bash kernel_size.sh'; bash kernel_size.sh
} 2>&1 | tee output.txt
