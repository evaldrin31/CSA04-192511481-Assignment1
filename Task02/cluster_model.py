# Task 2 - alternative concept: one mainframe-class machine vs a cluster with fail-over
# reads the measured values from output.txt and makes cluster_plot.png
import re, numpy as np, matplotlib
matplotlib.use('Agg'); import matplotlib.pyplot as plt
out = open('output.txt').read()
hb = [(int(a), float(b), float(c)) for a, b, c in re.findall(r'cluster, heartbeat\s+(\d+) ms\s+([\d.]+)\s+([\d.]+)', out)]
f = float(re.search(r'Karp-Flatt\): (-?[\d.]+)', out)[1])
HOURS = 8760

# --- availability: assumptions are written here, change them to test other cases
A = 0.999          # one ordinary server is up 99.9 % of the time (repair + restarts)
T_FO = 3.0         # seconds until the standby takes over (default failure detection of Corosync)
EVENTS = 14        # fail-overs a year: 12 monthly updates (rolling) + 2 faults
def single(a): return (1 - a) * HOURS * 3600
def cluster(n): return (1 - A) ** n * HOURS * 3600 + EVENTS * T_FO
rows = [('one ordinary server, 99.9 %', single(.999)), ('one mainframe-class machine, 99.99 %', single(.9999)), ('one mainframe-class machine, 99.999 %', single(.99999)),
        ('cluster of 2 ordinary servers', cluster(2)), ('cluster of 3 ordinary servers', cluster(3))]
print(f"{'design':40s} {'down per year':>16s} {'availability':>13s}")
for n, s in rows: print(f'{n:40s} {s/60:12.1f} min {100 - s / (HOURS * 36):11.5f} %')

# --- cost: list prices found on the makers' pages, base hardware only
MF, SRV = 135000, 23211
print(f'\ncost: 1 mainframe-class machine ${MF:,}; 3 servers ${3*SRV:,}; 2 mainframes to remove the single point of failure ${2*MF:,}')

# --- throughput: one machine follows Amdahl with the serial part measured by smp_amp;
#     in a cluster every write goes to all n nodes, so the share of writes acts like the serial part
def amdahl(p, s): return 1 / (s + (1 - s) / p)
n = np.arange(1, 65)
print(f'\nspeed-up with p processors, serial part {f:.4f}:', ', '.join(f'{p}: {amdahl(p, f):.1f}' for p in (2, 8, 16, 64)), f', limit {1/f:.0f}' if f > 0 else '')
for r in (.90, .99): print(f'cluster, {r:.0%} reads:', ', '.join(f'{k} nodes: {amdahl(k, 1-r):.2f}' for k in (2, 3, 6)), f', limit {1/(1-r):.0f}')

# --- memory: every node keeps its own copy of the database
D = 64
print(f'\nmemory for a {D} GB database: one machine {D} GB, ' + ', '.join(f'{k} nodes {k*D} GB' for k in (2, 3, 6)))

fig, ax = plt.subplots(1, 3, figsize=(16, 4.6))
x = [h[0] for h in hb]
ax[0].plot(x, [3 * v for v in x], '--', color='#64748b', label='3 missed heartbeats')
ax[0].plot(x, [h[2] for h in hb], 'o-', color='#dc2626', lw=2, label='worst'); ax[0].plot(x, [h[1] for h in hb], 's-', color='#16a34a', lw=2, label='average')
ax[0].set_title('Measured fail-over time (ms)', fontweight='bold'); ax[0].set_xlabel('heartbeat interval (ms)'); ax[0].legend(fontsize=9); ax[0].grid(alpha=.3)
lab = ['1 server\n99.9 %', '1 mainframe\n99.99 %', '1 mainframe\n99.999 %', '2-node\ncluster', '3-node\ncluster']
b = ax[1].bar(lab, [r[1] / 60 for r in rows], color=['#dc2626', '#ea580c', '#f59e0b', '#16a34a', '#15803d'])
ax[1].set_yscale('log'); ax[1].bar_label(b, fmt='%.1f', fontsize=9); ax[1].axhline(5.26, ls='--', color='#0f172a', lw=1.3, label='target 99.999 % (5.3 min)')
ax[1].set_ylim(.3, 2500); ax[1].set_title('Down time per year (minutes, log scale)', fontweight='bold'); ax[1].legend(fontsize=9); ax[1].grid(axis='y', alpha=.3)
ax[2].plot(n, n, ':', color='#94a3b8', label='ideal')
ax[2].plot(n, amdahl(n, .01), color='#16a34a', lw=2, label='cluster, 99 % reads'); ax[2].plot(n, amdahl(n, .10), color='#2563eb', lw=2, label='cluster, 90 % reads')
ax[2].plot(n, amdahl(n, max(f, 0)), color='#dc2626', lw=2, label=f'one machine, serial part {f:.1%}')
ax[2].set_ylim(0, 45); ax[2].set_title('Throughput compared with one processor / node', fontweight='bold'); ax[2].set_xlabel('processors in one machine, or nodes in the cluster'); ax[2].legend(fontsize=9); ax[2].grid(alpha=.3)
plt.tight_layout(); plt.savefig('cluster_plot.png', dpi=160)
