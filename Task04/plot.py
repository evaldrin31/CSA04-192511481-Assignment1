# makes kiosk_plot.png from boot_output.txt and updates_output.txt
import re, matplotlib
matplotlib.use('Agg'); import matplotlib.pyplot as plt
b, u = open('boot_output.txt').read(), open('updates_output.txt').read()
v = lambda k: [float(x) for x in re.search(re.escape(k) + r'\s+([\d.]+)\s+([\d.]+)', b).groups()]
d = [('Start-up (s)', v('power-on until the screen is ready (s)')), ('Storage (MB)', v('storage for kernel and system (MB)')), ('Memory in use (MB)', v('memory in use after start (MB)')),
     ('Packages updated\nfor security', [len(re.findall(': yes', u)), float(re.search(r'(\d+) of', u)[1])])]
fig, ax = plt.subplots(1, 4, figsize=(12, 4.6))
for a, (t, y) in zip(ax, d):
    q = a.bar(['kiosk', 'desktop'], y, color=['#16a34a', '#dc2626'], width=.6)
    a.bar_label(q, labels=[f'{x:,.1f}' if x < 100 and x % 1 else f'{x:,.0f}' for x in y], fontsize=12, fontweight='bold'); a.set_title(t, fontweight='bold', fontsize=12); a.set_ylim(0, max(y) * 1.15); a.grid(axis='y', alpha=.3); a.set_axisbelow(True)
plt.tight_layout(); plt.savefig('kiosk_plot.png', dpi=150)
