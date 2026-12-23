# Task 11 - the recommended plan against the alternative "one real-time OS family for all embedded devices"
# device numbers as in Task 1 (4 displays, 4 kiosks, 3 handhelds per station, one CCTV server per 600 cameras). the 5-line city is an estimate
# kernel sizes: measured in Task 4 (FreeRTOS for ARM Cortex-M4 and the reduced kiosk Linux)
import math, matplotlib
matplotlib.use('Agg'); import matplotlib.pyplot as plt
STAGES = {'1 line': (12, 40, 600, 3, 2), '3 lines': (45, 130, 2400, 4, 4), '5 lines*': (75, 220, 4000, 6, 8)}
UPD = {'train': 1, 'embedded': 4}          # updates per year: certified train software once, networked embedded devices four times
CANARY = .05                               # staged roll-out: 5 % of the devices of one type get the update first
out = {}
print('1. work per year for the embedded devices (one job = one update installed on one device)')
print(f"{'':10s}{'trains':>8s}{'displays+kiosks':>17s}   {'plan: train jobs':>17s}{'embedded jobs':>15s}   {'one family: train jobs':>23s}{'embedded jobs':>15s}")
for k, (st, tr, cam, ctl, link) in STAGES.items():
    e = 8 * st; n = tr + e + 3 * st + ctl + math.ceil(cam / 600) + link
    out[k] = dict(tr=tr, e=e, n=n, p=tr * UPD['train'], one=tr * UPD['embedded'], emb=e * UPD['embedded'])
    print(f"{k:10s}{tr:8d}{e:17d}   {out[k]['p']:17d}{out[k]['emb']:15d}   {out[k]['one']:23d}{out[k]['emb']:15d}")
print('   with one family every update of the common kernel reaches the trains too, and each one needs a new safety approval')
print('\n2. devices that fail when one faulty update is installed')
print(f"{'':10s}{'all devices':>12s}{'plan, at once':>16s}{'one family, at once':>22s}{'plan, 5 % first':>18s}{'one family, 5 % first':>24s}")
for k, d in out.items():
    a, b = max(d['tr'], d['e']), d['tr'] + d['e']; d['f'] = (a, b, math.ceil(a * CANARY), math.ceil(b * CANARY))
    print(f"{k:10s}{d['n']:12d}{a:9d} ({100*a/d['n']:3.0f} %){b:15d} ({100*b/d['n']:3.0f} %){d['f'][2]:18d}{d['f'][3]:24d}")
print('   in the plan a faulty kiosk update never reaches a train')
SIZE = [('train unit, scheduler only', 5063, 824), ('train unit, all services', 17444, 10628), ('reduced kiosk Linux', 16.3 * 2**20, 47 * 2**20), ('full desktop OS', 3199 * 2**20, 400 * 2**20)]
print('\n3. memory of the smallest device'); print(f"{'':30s}{'code or storage':>18s}{'working memory':>18s}")
h = lambda b: f'{b:.0f} bytes' if b < 1e5 else f'{b/2**20:.1f} MB'
for n, c, r in SIZE: print(f'{n:30s}{h(c):>18s}{h(r):>18s}')
print('\n4. growth of the server side'); print(f"{'':10s}{'cameras':>9s}{'CCTV servers':>14s}{'control-room nodes':>20s}{'links to other lines':>22s}")
for k, (st, tr, cam, ctl, link) in STAGES.items(): print(f'{k:10s}{cam:9d}{math.ceil(cam/600):14d}{ctl:20d}{link:22d}')
print('* estimate, the assignment gives no figures for five lines')
fig, ax = plt.subplots(1, 3, figsize=(16, 4.2)); K = list(out); x = range(3); w = .36
def pair(a, u, v, t, yl):
    b1 = a.bar([i - w/2 for i in x], u, w, color='#16a34a', label='recommended plan'); b2 = a.bar([i + w/2 for i in x], v, w, color='#dc2626', label='one RTOS family')
    a.bar_label(b1, fontsize=9); a.bar_label(b2, fontsize=9); a.set_xticks(list(x), K); a.set_title(t, fontsize=11, fontweight='bold'); a.set_ylabel(yl); a.grid(axis='y', alpha=.3); a.legend(fontsize=8)
pair(ax[0], [out[k]['p'] for k in K], [out[k]['one'] for k in K], 'Train updates with safety approval per year', 'updates')
pair(ax[1], [out[k]['f'][0] for k in K], [out[k]['f'][1] for k in K], 'Devices hit by one faulty update (installed at once)', 'devices')
ax[2].barh([s[0] for s in SIZE][::-1], [s[1] for s in SIZE][::-1], color=['#dc2626', '#ea580c', '#2563eb', '#16a34a']); ax[2].set_xscale('log'); ax[2].set_title('Code or storage of the OS (bytes, log scale)', fontsize=11, fontweight='bold')
for i, s in enumerate(SIZE[::-1]): ax[2].text(s[1] * 1.3, i, h(s[1]), va='center', fontsize=9)
ax[2].set_xlim(1e3, 1e12); plt.tight_layout(); plt.savefig('plan_plot.png', dpi=150)
