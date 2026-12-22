# Task 1 - alternative concept: one general-purpose OS on every device vs an OS matched to each environment
# Device counts per growth stage, yearly OS updates and OS memory. Makes complexity_plot.png
import math, numpy as np, matplotlib
matplotlib.use('Agg'); import matplotlib.pyplot as plt

# assumptions: 4 platform displays, 4 kiosks and 3 staff handhelds per station, one CCTV server per 600 cameras
# the 5-line city (75 stations, 220 trains, 4000 cameras) is an estimate - the brief gives no figures for it
stages = {'1 line': (12, 40, 600, 3, 2), '3 lines': (45, 130, 2400, 4, 4), '5-line city*': (75, 220, 4000, 6, 8)}
GP_RAM_GB = 4          # Windows 11 minimum RAM
GP_UPDATES = 12        # monthly security updates for a desktop OS
g = {}
for k, (st, tr, cam, ctl, link) in stages.items():
    tcu, pid, kio, hh, cctv = tr, 4 * st, 4 * st, 3 * st, math.ceil(cam / 600)
    srv = ctl + cctv + link
    N = tcu + pid + kio + hh + srv
    g[k] = dict(tcu=tcu, N=N,
                gp_upd=GP_UPDATES * N, t_upd=tcu * 1 + (pid + kio) * 4 + hh * 12 + srv * 12,
                gp_ram=GP_RAM_GB * N, t_ram=round(tcu * 0.00025 + pid * 0.5 + kio * 1 + hh * 4 + srv * 4, 1))
    print(f"{k:13s} N={N:5d}  updates/yr GP={g[k]['gp_upd']:6d} tailored={g[k]['t_upd']:5d}  "
          f"RAM GP={g[k]['gp_ram']:5d} GB tailored={g[k]['t_ram']:7.1f} GB  TCU re-certifications GP={12*tcu} tailored={tcu}")

ks = list(g); x = np.arange(3); w = .36
fig, ax = plt.subplots(1, 3, figsize=(16, 4.4))
def bars(a, k1, k2, t, yl):
    b1 = a.bar(x - w/2, [g[k][k1] for k in ks], w, color='#dc2626', label='One general-purpose OS everywhere')
    b2 = a.bar(x + w/2, [g[k][k2] for k in ks], w, color='#16a34a', label='OS matched to each environment')
    a.bar_label(b1, fmt='%g', fontsize=7); a.bar_label(b2, fmt='%g', fontsize=7)
    a.set_xticks(x, [f"{k}\nN = {g[k]['N']} devices" for k in ks], fontsize=8)
    a.set_title(t, fontsize=11, fontweight='bold'); a.set_ylabel(yl); a.grid(axis='y', alpha=.3)
bars(ax[0], 'gp_upd', 't_upd', 'OS updates to apply per year', 'device-updates / year')
bars(ax[1], 'gp_ram', 't_ram', 'OS memory across all devices', 'RAM (GB)')
b1 = ax[2].bar(x - w/2, [12 * g[k]['tcu'] for k in ks], w, color='#dc2626')
b2 = ax[2].bar(x + w/2, [g[k]['tcu'] for k in ks], w, color='#16a34a')
ax[2].bar_label(b1, fontsize=7); ax[2].bar_label(b2, fontsize=7)
ax[2].set_xticks(x, [f"{k}\n{g[k]['tcu']} trains" for k in ks], fontsize=8)
ax[2].set_title('Train-control re-certifications per year', fontsize=11, fontweight='bold'); ax[2].grid(axis='y', alpha=.3)
ax[0].legend(fontsize=8)
plt.tight_layout(); plt.savefig('complexity_plot.png', dpi=160)
