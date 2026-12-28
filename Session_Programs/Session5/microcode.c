/* a small computer with a control store: every microinstruction is one word of control bits
   prints every clock cycle of the program LOAD 200, ADD 201, STORE 202, HALT */
#include <stdio.h>
#include <string.h>
enum { PC_MAR=1<<0, READ=1<<1, PC_INC=1<<2, MDR_IR=1<<3, IR_MAR=1<<4, MDR_ACC=1<<5, ADD=1<<6, ACC_MDR=1<<7, WRITE=1<<8 };
enum { NEXT, MAP, FETCH, STOP };
struct micro { int bits, seq; } store[16] = {
    [0]={PC_MAR,NEXT}, [1]={READ|PC_INC,NEXT}, [2]={MDR_IR,NEXT}, [3]={0,MAP},      /* fetch and decode */
    [4]={IR_MAR,NEXT}, [5]={READ,NEXT}, [6]={MDR_ACC,FETCH},                        /* LOAD */
    [8]={IR_MAR,NEXT}, [9]={READ,NEXT}, [10]={ADD,FETCH},                           /* ADD */
    [12]={IR_MAR|ACC_MDR,NEXT}, [13]={WRITE,FETCH},                                 /* STORE */
    [15]={0,STOP} };                                                                /* HALT */
const int map[5]={0,4,8,12,15}; const char *name[5]={"","LOAD","ADD","STORE","HALT"};
const char *sig[9]={"MAR<-PC","MDR<-M[MAR]","PC<-PC+1","IR<-MDR","MAR<-IR(addr)","ACC<-MDR","ACC<-ACC+MDR","MDR<-ACC","M[MAR]<-MDR"}, *sq[4]={"next","map","fetch","stop"};
int M[4096];
int main(void){
    int pc=100,mar=0,mdr=0,ir=0,acc=0,car=0,clock=0;
    M[100]=1<<12|200; M[101]=2<<12|201; M[102]=3<<12|202; M[103]=4<<12; M[200]=25; M[201]=17;
    printf("clock  CAR  control bits  next   micro-operations                PC  MAR    MDR     IR  ACC\n");
    for(;;){
        struct micro u=store[car]; char ops[64]="",bits[10]="";
        for(int i=0;i<9;i++){ bits[i]=u.bits>>i&1?'1':'0'; if(u.bits>>i&1){ if(*ops) strcat(ops,", "); strcat(ops,sig[i]); } }
        if(u.seq==MAP) sprintf(ops,"decode: %s starts at %d",name[ir>>12],map[ir>>12]);
        if(u.seq==STOP) strcpy(ops,"halt");
        if(u.bits&PC_MAR) mar=pc;
        if(u.bits&IR_MAR) mar=ir&4095;
        if(u.bits&ACC_MDR) mdr=acc;
        if(u.bits&READ) mdr=M[mar];
        if(u.bits&WRITE) M[mar]=mdr;
        if(u.bits&PC_INC) pc++;
        if(u.bits&MDR_IR) ir=mdr;
        if(u.bits&MDR_ACC) acc=mdr;
        if(u.bits&ADD) acc+=mdr;
        printf("%5d  %3d  %s     %-5s  %-30s %3d  %3d  %5d  %5d  %3d\n",++clock,car,bits,sq[u.seq],ops,pc,mar,mdr,ir,acc);
        if(u.seq==STOP) break;
        car=u.seq==NEXT?car+1:u.seq==MAP?map[ir>>12]:0;
        if(!car) puts("");
    }
    printf("M[202] = %d, expected 25 + 17 = 42, %d clock cycles\n",M[202],clock);
    return M[202]!=42;
}
