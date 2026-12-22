# makes latency_plot.png from output.txt (every run in the file is used) and the raw delays of the last run
import re, numpy as np, matplotlib
matplotlib.use('Agg'); import matplotlib.pyplot as plt
pat = re.compile(r'(SCHED_\w+)\s+tasks=(\d+)\s+checks=(\d+)\s+avg=\s*([\d.]+) us\s+p99=\s*([\d.]+) us\s+worst=\s*([\d.]+) us\s+later than 5 ms: (\d+)')
d = {}
for m in pat.finditer(open('output.txt').read()):
    d.setdefault((m[1], int(m[2])), []).append(dict(n=int(m[3]), avg=float(m[4]), p99=float(m[5]), worst=float(m[6]), late=int(m[7])))
loads = sorted({h for _, h in d})
modes = [('SCHED_OTHER', '#dc2626', 'General-purpose (SCHED_OTHER)'), ('SCHED_FIFO', '#16a34a', 'Real-time priority (SCHED_FIFO)')]
for s, _, _ in modes:
    print(s, 'late checks:', sum(r['late'] for h in loads for r in d[s, h]), 'of', sum(r['n'] for h in loads for r in d[s, h]))
fig, ax = plt.subplots(1, 3, figsize=(16, 4.7)); x = np.arange(len(loads)); w = .38
for k, (s, c, l) in enumerate(modes):
    b0 = ax[0].bar(x + (k - .5) * w, [max(r['worst'] for r in d[s, h]) / 1000 for h in loads], w, color=c, label=l)
    b1 = ax[1].bar(x + (k - .5) * w, [sum(r['late'] for r in d[s, h]) for h in loads], w, color=c, label=l)
    ax[0].bar_label(b0, fmt='%.1f', fontsize=9, padding=2, zorder=5, bbox=dict(fc='white', ec='none', pad=.8)); ax[1].bar_label(b1, fontsize=9)
ax[0].axhline(5, color='#0f172a', ls='--', lw=1.5, label='5 ms brake deadline')
runs = len(d['SCHED_FIFO', loads[0]])
for a, t in zip(ax[:2], ['Worst delay seen in any run (ms)', f'Checks later than 5 ms ({runs} runs added)']):
    a.set_xticks(x, ['idle' if h == 0 else f'{h} background tasks' for h in loads]); a.set_title(t, fontsize=11, fontweight='bold')
    a.grid(axis='y', alpha=.3); a.set_axisbelow(True); a.set_ylim(0, a.get_ylim()[1] * 1.3); a.legend(fontsize=8, loc='upper left')
for f, c, l in [('normal_8.txt', '#dc2626', 'SCHED_OTHER, 8 tasks'), ('rt_8.txt', '#16a34a', 'SCHED_FIFO, 8 tasks')]:
    v = np.sort(np.loadtxt(f)) / 1e6; ax[2].plot(v, np.linspace(0, 100, len(v)), color=c, lw=2.2, label=l)
ax[2].set_xscale('log'); ax[2].axvline(5, color='#0f172a', ls='--', lw=1.5, label='5 ms brake deadline')
ax[2].set_xlabel('delay (ms, log scale)'); ax[2].set_ylabel('% of brake checks'); ax[2].set_title('Typical delay with 8 tasks (last run)', fontsize=11, fontweight='bold')
ax[2].legend(fontsize=8, loc='lower right'); ax[2].grid(alpha=.3)
plt.tight_layout(); plt.savefig('latency_plot.png', dpi=160)
