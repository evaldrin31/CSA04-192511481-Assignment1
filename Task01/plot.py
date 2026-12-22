# makes latency_plot.png from output.txt (every run in the file is used) and the raw delays of the last run
import re, numpy as np, matplotlib
matplotlib.use('Agg'); import matplotlib.pyplot as plt
pat = re.compile(r'(SCHED_\w+) hogs=(\d+)\s+samples=(\d+)\s+avg=\s*([\d.]+) us\s+p99=\s*([\d.]+) us\s+max=\s*([\d.]+) us\s+missed 5 ms deadline=(\d+)')
d = {}
for m in pat.finditer(open('output.txt').read()):
    d.setdefault((m[1], int(m[2])), []).append(dict(n=int(m[3]), avg=float(m[4]), p99=float(m[5]), max=float(m[6]), miss=int(m[7])))
loads = sorted({h for _, h in d})
modes = [('SCHED_OTHER', '#dc2626', 'General-purpose (SCHED_OTHER)'), ('SCHED_FIFO', '#16a34a', 'Real-time priority (SCHED_FIFO)')]
for s, _, _ in modes:
    print(s, 'late checks:', sum(r['miss'] for h in loads for r in d[s, h]), 'of', sum(r['n'] for h in loads for r in d[s, h]))
fig, ax = plt.subplots(1, 3, figsize=(16, 4.7)); x = np.arange(len(loads)); w = .38
for k, (s, c, l) in enumerate(modes):
    b0 = ax[0].bar(x + (k - .5) * w, [max(r['max'] for r in d[s, h]) / 1000 for h in loads], w, color=c, label=l)
    b1 = ax[1].bar(x + (k - .5) * w, [sum(r['miss'] for r in d[s, h]) for h in loads], w, color=c, label=l)
    ax[0].bar_label(b0, fmt='%.1f', fontsize=8); ax[1].bar_label(b1, fontsize=8)
ticks = [('idle' if h == 0 else f'{h} tasks') + f"\n{len(d['SCHED_FIFO', h])} run" + ('s' if len(d['SCHED_FIFO', h]) > 1 else '') for h in loads]
for a, t in zip(ax[:2], ['Worst delay seen in any run (ms)', 'Checks later than 5 ms (all runs added)']):
    a.set_xticks(x, ticks); a.set_title(t, fontsize=11, fontweight='bold'); a.grid(axis='y', alpha=.3); a.set_axisbelow(True); a.margins(y=.15)
ax[0].axhline(5, color='#0f172a', ls='--', lw=1.5, label='5 ms brake deadline'); ax[0].legend(fontsize=8, loc='upper left'); ax[0].set_ylim(0, 15)
ax[1].legend(fontsize=8, loc='upper left'); ax[1].set_ylim(0, 32)
for f, c, l in [('normal_8.txt', '#dc2626', 'SCHED_OTHER, 8 tasks'), ('rt_8.txt', '#16a34a', 'SCHED_FIFO, 8 tasks')]:
    v = np.sort(np.loadtxt(f)) / 1e6; ax[2].plot(v, np.linspace(0, 100, len(v)), color=c, lw=2.2, label=l)
ax[2].set_xscale('log'); ax[2].axvline(5, color='#0f172a', ls='--', lw=1.5, label='5 ms brake deadline')
ax[2].set_xlabel('wake-up delay (ms, log scale)'); ax[2].set_ylabel('% of 20,000 brake checks'); ax[2].set_title('Typical delay with 8 tasks (last run)', fontsize=11, fontweight='bold')
ax[2].legend(fontsize=8, loc='center', bbox_to_anchor=(.42, .55)); ax[2].grid(alpha=.3)
plt.tight_layout(); plt.savefig('latency_plot.png', dpi=160)
