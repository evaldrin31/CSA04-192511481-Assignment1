# Vino Aldrin E, 192511481
# CSA04 Assignment 1, Task 11: when would one real-time OS family be the cheaper plan? 3 lines, 130 trains, numbers of plan_model.py
TR=130
print('safety approvals of trains per year (130 trains, train software changed once a year)')
print(f'{"kernel updates of the kiosks per year":<42}{"plan":>8}{"one family":>13}{"extra":>8}')
for u in (1,2,4,12): print(f'{u:<42}{TR:>8}{TR*u:>13}{TR*(u-1):>8}')
print('\none family saves the care of a second OS. it is cheaper only if one approval takes less than')
print(f'{"work saved per year (assumed)":<34}'+''.join(f'{f"{u} updates":>13}' for u in (2,4,12)))
for h in (1800,3600,7200): print(f'{h:>6} hours ({h//1800} full-time engineer{"s" if h>1800 else ""})'.ljust(34)+''.join(f'{h/(TR*(u-1)):>11.1f} h' for u in (2,4,12)))
