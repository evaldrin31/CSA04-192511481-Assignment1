# Task 4 - how many installed packages have already needed a security update since Ubuntu 24.04 came out (April 2024)
# compares the installed package list of the full desktop image with Ubuntu's own noble-security index
import gzip, subprocess, sys, urllib.request
root = sys.argv[1] if len(sys.argv) > 1 else '/tmp/full'
sec = {}
for comp in ('main', 'restricted', 'universe'):
    url = f'http://archive.ubuntu.com/ubuntu/dists/noble-security/{comp}/binary-amd64/Packages.gz'
    name = src = None
    for l in gzip.decompress(urllib.request.urlopen(url).read()).decode().split('\n'):
        if l.startswith('Package: '): name = src = l[9:]
        elif l.startswith('Source: '): src = l[8:].split()[0]
        elif not l and name: sec[name] = src; name = None
inst = subprocess.run(['dpkg-query', f'--admindir={root}/var/lib/dpkg', '-W', '-f', '${Package}\n'], capture_output=True, text=True).stdout.split()
hit = [p for p in inst if p in sec]
print(f'full desktop OS:  {len(hit)} of {len(inst)} packages have had a security update ({len({sec[p] for p in hit})} different source projects)')
small = {'Linux kernel': 'linux', 'BusyBox': 'busybox', 'musl C library': 'musl'}
print('reduced kiosk OS: ' + ', '.join(f"{n}: {'yes' if s in sec.values() else 'no'}" for n, s in small.items()) + ' (3 components + our own ticket program)')
