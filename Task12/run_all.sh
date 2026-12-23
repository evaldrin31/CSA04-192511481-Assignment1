#!/bin/bash
# Task 12: experiments for the redesign, the output is saved in output.txt. partition needs root for the real-time classes
exec > >(tee output.txt) 2>&1
echo "$(. /etc/os-release; echo $PRETTY_NAME), Linux $(uname -r), $(gcc --version | head -1), $(date '+%d-%m-%Y %H:%M')"
for p in partition voter; do gcc -std=c11 -Wall -Wextra -O2 -o $p $p.c || exit 1; done
echo; echo "== 1. one computer for train control and passenger information"; ./partition
echo; echo "== 2. radio link of the driverless train"; python3 radio_link.py
echo; echo "== 3. passenger numbers in the cloud"; python3 passenger_id.py
echo; echo "== 4. one, two or three computers on the train"; ./voter
echo; echo "== 5. radio messages with a counter and a signature"; python3 radio_auth.py
rm -f partition voter
