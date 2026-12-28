# Vino Aldrin E, 192511481
# CSA04 Assignment 1, Task 8: calculated and simulated worst response time of the tasks in the train-control unit
# times in microseconds. execution times and periods are assumptions, the method is fixed-priority response-time analysis
from math import ceil
TASKS=[('sensor interrupt',20,5000,5000),('brake task',800,5000,5000),('speed and doors',2000,20000,20000),('event recorder',4000,50000,50000),('display',20000,100000,100000)]
BLOCK=200   # longest time with interrupts disabled in the kernel
def analyse(ts,block):
    out=[]
    for i,(n,c,t,d) in enumerate(ts):
        r=c+block
        while True:
            q=c+block+sum(ceil(r/u[2])*u[1] for u in ts[:i])
            if q==r or q>10*d: break
            r=q
        out.append((n,c,t,d,q))
    return out
def simulate(ts,block,end=1000000):   # all tasks start together after one blocked section, step 10 us
    left=[0]*len(ts); start=[0]*len(ts); worst=[0]*len(ts); late=[0]*len(ts); t=0
    while t<end:
        for i,(n,c,p,d) in enumerate(ts):
            if t%p==0:
                if left[i]>0: late[i]+=1
                left[i]+=c; start[i]=t if left[i]==c else start[i]
        if t>=block:
            for i in range(len(ts)):
                if left[i]>0:
                    left[i]-=10
                    if left[i]<=0: worst[i]=max(worst[i],t+10-start[i]); left[i]=0
                    break
        t+=10
    return worst,late
def table(title,ts):
    print(f'\n{title}\n{"task":<20}{"C":>8}{"T = D":>9}{"calculated R":>15}{"simulated":>12}   result')
    w,_=simulate(ts,BLOCK)
    for (n,c,t,d,r),s in zip(analyse(ts,BLOCK),w): print(f'{n:<20}{c:>8}{t:>9}{r:>15}{s if s else "never done":>12}   {"in time" if r<=d else "TOO LATE"}')
if __name__=='__main__':
    print(f'processor load: {100*sum(c/t for _,c,t,_ in TASKS):.1f} %')
    table('right order: the shorter the deadline, the higher the priority',TASKS)
    table('the display has the highest priority by mistake',[TASKS[4]]+TASKS[:4])
    b=0
    while analyse(TASKS[:2],b+10)[1][4]<=5000: b+=10
    print(f'\nthe brake task keeps its 5 ms as long as interrupts are never disabled for more than {b} us')
    print(f'polling every 5 ms instead: 5000 + {analyse(TASKS[:2],BLOCK)[1][4]} us = {5000+analyse(TASKS[:2],BLOCK)[1][4]} us at worst, TOO LATE')
