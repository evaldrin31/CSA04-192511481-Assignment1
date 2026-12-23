# Task 12: how long may a driverless train wait for the radio before it stops by itself? simulation with assumed radio values
# a message every 200 ms, 1 % are lost, and on average every 20 minutes the link is down for a time (mean 0.6 s). 18 hours of service per day
import random, math
random.seed(12); DAYS, HOURS, STEP, LOSS = 200, 18, .2, .01; SPEED = 80 / 3.6
gaps = []                                      # silent times that are longer than two messages
for d in range(DAYS):
    n = int(HOURS * 3600 / STEP); last = 0; down = random.expovariate(1 / 1200); end = down + random.expovariate(1 / .6); k = 0
    while k < n:
        k += 1; t = k * STEP
        while t > end: down = end + random.expovariate(1 / 1200); end = down + random.expovariate(1 / .6)
        if down <= t <= end or random.random() < LOSS: continue
        if t - last > 2 * STEP + 1e-9: gaps.append(t - last)
        last = t
print(f'{DAYS} days of one train, {int(DAYS*HOURS*3600/STEP):,} messages, speed 80 km/h = {SPEED:.1f} m/s')
print(f"{'train stops itself after':>26s}{'needless stops per day':>26s}{'stops per day, 130 trains':>28s}{'way without radio':>20s}")
for T in (.5, 1, 2, 3, 5):
    s = sum(g > T for g in gaps) / DAYS; print(f'{T:22.1f} s  {s:24.2f}  {130*s:26.0f}  {SPEED*T:16.0f} m')
print(f'longest silence in the simulation: {max(gaps):.1f} s. a brake command must arrive within 0.005 s, so the brake decision has to stay on the train')
