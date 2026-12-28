# Vino Aldrin E, 192511481
# CSA04 Assignment 1, Task 12: does the redesign still win when the scores and weights are judged differently?
import random
S={'retain everything':(1,2,1,1,5),'redesign E1 and E7, modify the rest':(5,5,5,5,3),'redesign all seven':(5,5,5,5,1)}
W=(5,5,4,4,3); r=random.Random(12); T=20000
def trial(how):
    w=[r.randint(1,5) for _ in W] if how!='scores' else W
    t={k:sum(a*min(5,max(1,x+(r.choice((-1,0,1)) if how!='weights' else 0))) for a,x in zip(w,v)) for k,v in S.items()}
    top=max(t.values()); return [k for k in t if t[k]==top]
print(f'share of {T} trials in which an option has the highest total')
for how,name in (('weights','random weights 1 to 5'),('scores','every score moved by -1, 0 or +1'),('both','both together')):
    n=dict.fromkeys(S,0)
    for _ in range(T):
        b=trial(how)
        for k in b: n[k]+=1/len(b)
    print(f'  {name:<34}','  '.join(f'{k}: {100*v/T:.1f}%' for k,v in n.items()))
