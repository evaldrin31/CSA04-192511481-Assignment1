#!/bin/bash
# Task 4: how much smaller the train-control kernel gets when unneeded services are removed
# FreeRTOS is compiled twice for an ARM Cortex-M4F, with every service on and with -DBRAKE_ONLY (see FreeRTOSConfig.h)
cd "$(dirname "$0")" || exit 1
K=${FREERTOS:-/tmp/freertos}; [ -d "$K" ] || git clone -q --depth 1 https://github.com/FreeRTOS/FreeRTOS-Kernel.git "$K"
C="arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -Os -ffunction-sections -I. -I$K/include -I$K/portable/GCC/ARM_CM4F"
a=$(mktemp -d); b=$(mktemp -d)
for f in tasks list queue timers event_groups stream_buffer portable/GCC/ARM_CM4F/port portable/MemMang/heap_4; do $C -c "$K/$f.c" -o "$a/$(basename $f).o"; done
for f in tasks list portable/GCC/ARM_CM4F/port; do $C -DBRAKE_ONLY -c "$K/$f.c" -o "$b/$(basename $f).o"; done
code() { [ -f "$1" ] && arm-none-eabi-size "$1" | awk 'NR==2 {print $1}' || echo 0; }
fn() { arm-none-eabi-nm -S -t d "$1/tasks.o" | awk -v n="$2" '$4==n {print $2+0}'; }
printf '%-46s %10s %12s\n' "kernel service" "all on" "brake only"
row() { printf '%-46s %10s %12s\n' "$1" "$(code $a/$2.o)" "$(code $b/$2.o)"; }
row "tasks and scheduler (tasks.c)" tasks; row "ready lists (list.c)" list; row "processor port (port.c)" port
row "queues, semaphores, mutexes (queue.c)" queue; row "software timers (timers.c)" timers; row "event groups (event_groups.c)" event_groups
row "stream and message buffers (stream_buffer.c)" stream_buffer; row "dynamic memory (heap_4.c)" heap_4
s=$(arm-none-eabi-size -t $a/*.o | awk 'END {print $1, $2+$3}'); t=$(arm-none-eabi-size -t $b/*.o | awk 'END {print $1, $2+$3}')
printf '%-46s %10s %12s\n' "total code (bytes)" ${s% *} ${t% *} "kernel data and heap (bytes)" ${s#* } ${t#* }
printf '%-46s %10s %12s\n' "context-switch code (vTaskSwitchContext)" "$(fn $a vTaskSwitchContext)" "$(fn $b vTaskSwitchContext)"
printf '%-46s %10s %12s\n' "clock-tick code (xTaskIncrementTick)" "$(fn $a xTaskIncrementTick)" "$(fn $b xTaskIncrementTick)"
rm -rf "$a" "$b"
