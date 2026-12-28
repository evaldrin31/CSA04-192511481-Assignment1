# Vino Aldrin E, 192511481
# CSA04 Assignment 1, Task 7: does the choice of the language depend on my scores? also: the share that nice should give
import random
S={'assembly':(1,5,1,1,3),'C':(3,5,5,4,5),'C++':(3,4,3,4,2),'Rust':(5,5,2,4,2)}   # memory safety, control of hardware, certified tools, portability, experience on railways
W={'train-control OS':(4,4,5,2,4),'new service in the control room':(5,1,1,3,1)}
r=random.Random(7); T=20000
for name,w0 in W.items():
    print(f'\n{name}, weights {w0}\n  totals:',{k:sum(a*b for a,b in zip(v,w0)) for k,v in S.items()})
    for how in ('weights +-1','scores +-1','both'):
        win=dict.fromkeys(S,0)
        for _ in range(T):
            w=[max(1,min(5,x+r.choice((-1,0,1)))) for x in w0] if how!='scores +-1' else w0
            t={k:sum(a*(max(1,min(5,x+r.choice((-1,0,1)))) if how!='weights +-1' else x) for a,x in zip(w,v)) for k,v in S.items()}
            b=[k for k in t if t[k]==max(t.values())]
            for k in b: win[k]+=100/len(b)/T
        print(f'  {how:<12}','  '.join(f'{k} {v:.1f}%' for k,v in win.items()))
a,b=1024,110   # weights of nice 0 and nice 10 in the Linux scheduler (sched_prio_to_weight)
print(f'\nnice 0 against nice 10: {a}/({a}+{b}) = {100*a/(a+b):.1f} % for program A, measured 90.0 %')
