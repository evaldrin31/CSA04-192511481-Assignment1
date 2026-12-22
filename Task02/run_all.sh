#!/bin/bash
# Task 2: compiles and runs both programs and the model, saves everything to output.txt
cd "$(dirname "$0")" || exit 1
{
  echo "CSA04 Assignment 1 - Task 2 - Vino Aldrin E - 192511481"
  echo "$(TZ=IST-5:30 date '+%d-%m-%Y %H:%M:%S IST')   $(whoami)@$(hostname)"
  echo "$(grep PRETTY_NAME /etc/os-release | cut -d'"' -f2), $(uname -sr), $(nproc) CPUs, $(gcc --version | head -1)"
  echo '$ gcc -std=c11 -Wall -Wextra -O2 -o failover failover.c && ./failover 5'
  gcc -std=c11 -Wall -Wextra -O2 -o failover failover.c && ./failover 5
  echo; echo '$ gcc -std=c11 -Wall -Wextra -O2 -pthread -o smp_amp smp_amp.c && ./smp_amp'
  gcc -std=c11 -Wall -Wextra -O2 -pthread -o smp_amp smp_amp.c && ./smp_amp
} 2>&1 | tee output.txt
echo; echo '$ python3 cluster_model.py'; python3 cluster_model.py | tee model_output.txt
