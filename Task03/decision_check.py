# Vino Aldrin E, 192511481
# CSA04 Assignment 1, Task 3: do the chosen structures still win when the scores and weights are judged differently?
import random
E1={'monolithic':(1,3,2,1,5),'layered':(2,3,3,2,2),'microkernel':(5,5,5,4,3),'modular':(1,3,2,3,5),'hybrid':(2,3,1,2,4)}
E5={'monolithic':(1,5,2,3,3),'layered':(2,2,3,1,3),'microkernel':(4,3,5,2,5),'modular':(5,5,3,5,3),'hybrid':(3,4,3,5,3)}
r=random.Random(3); T=20000
def total(s,w): return sum(a*b for a,b in zip(s,w))
def test(S,W,how):
    win=dict.fromkeys(S,0)
    for _ in range(T):
        w=[r.randint(1,5) for _ in W] if how!='scores' else W
        s={k:[min(5,max(1,x+r.choice((-1,0,1)))) for x in v] if how!='weights' else v for k,v in S.items()}
        t={k:total(v,w) for k,v in s.items()}; top=max(t.values()); best=[k for k in t if t[k]==top]
        for k in best: win[k]+=1/len(best)
    return {k:100*v/T for k,v in win.items()}
if __name__=='__main__':
    print(f'share of {T} trials in which a structure has the highest total')
    for name,S,W in (('E1 train-control unit',E1,(5,5,4,3,1)),('E5 control-room server',E5,(5,4,4,4,4))):
        print('\n'+name,{k:total(v,W) for k,v in S.items()})
        for how,t in (('weights','random weights 1 to 5'),('scores','every score moved by -1, 0 or +1'),('both','both together')): print(f'  {t:<34}','  '.join(f'{k} {v:.1f}%' for k,v in test(S,W,how).items() if v>=.05))
