# makes structure_plot.png from output.txt
import re, matplotlib
matplotlib.use('Agg'); import matplotlib.pyplot as plt
o = open('output.txt').read()
r = re.findall(r'^(simple.*?|monolithic, .*?|microkernel, .*?)\s{2,}(\d+)\s', o, re.M)
made = int(re.search(r'(\d+) of 2000 checks made, the brake', o)[1])
frt = int(re.search(r'scheduler only\): (\d+)', o)[1]) / 1024; lnx = int(re.search(r'machine:\s+(\d+) KB', o)[1])
fig, ax = plt.subplots(1, 3, figsize=(16, 4.3))
b = ax[0].bar(['function\ncall', 'system\ncall', 'micro-\nkernel\n1 server', '2 servers', '3 servers'], [int(x[1]) for x in r], color=['#94a3b8', '#dc2626', '#16a34a', '#22c55e', '#4ade80'])
ax[0].set_yscale('log'); ax[0].set_ylim(.5, 4e4); ax[0].bar_label(b, fmt='%d', fontsize=9); ax[0].set_title('Time of one driver request (ns, log scale)', fontweight='bold')
b = ax[1].bar(['FreeRTOS\nbrake only', 'Linux kernel\nof this machine'], [frt, lnx], color=['#16a34a', '#dc2626'], width=.55)
ax[1].set_yscale('log'); ax[1].set_ylim(1, 1e5); ax[1].bar_label(b, labels=[f'{frt:.1f} KB', f'{lnx:,} KB'], fontsize=10); ax[1].set_title('Kernel code size (KB, log scale)', fontweight='bold')
b = ax[2].bar(['monolithic\n1 driver fault', 'microkernel\n10 driver faults'], [made, 2000], color=['#dc2626', '#16a34a'], width=.55)
ax[2].axhline(2000, ls='--', color='#0f172a', lw=1.3); ax[2].set_ylim(0, 2400); ax[2].bar_label(b, fontsize=10); ax[2].set_title('Brake checks made, out of 2,000', fontweight='bold')
for a in ax: a.grid(axis='y', alpha=.3); a.set_axisbelow(True)
plt.tight_layout(); plt.savefig('structure_plot.png', dpi=160)
