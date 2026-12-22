#!/bin/bash
# memory taken by the kernel code: FreeRTOS built for a brake controller (ARM Cortex-M4F) vs the Linux kernel of this machine
# needs: gcc-arm-none-eabi libnewlib-arm-none-eabi, and the FreeRTOS kernel source
K=${FREERTOS:-/tmp/freertos}; [ -d "$K" ] || git clone -q --depth 1 https://github.com/FreeRTOS/FreeRTOS-Kernel.git "$K"
o=$(mktemp -d); C="arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -ffunction-sections -I../Task04/rtos -I$K/include -I$K/portable/GCC/ARM_CM4F"
for f in tasks.c list.c portable/GCC/ARM_CM4F/port.c; do $C -DBRAKE_ONLY -c "$K/$f" -o "$o/$(basename $f .c).o"; done
r=$(arm-none-eabi-size -t "$o"/*.o | awk 'END {print $1}'); rm -rf "$o"
l=$(dmesg | grep -o '[0-9]*K kernel code' | head -1 | tr -dc 0-9)
echo "FreeRTOS kernel for the brake (scheduler only): $r bytes of code"
echo "Linux kernel of this machine:                   $l KB of code, $((l * 1024 / r)) times more"
