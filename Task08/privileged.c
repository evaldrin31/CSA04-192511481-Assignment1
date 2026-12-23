/* what happens when a normal program tries privileged instructions or touches foreign memory? each attempt runs in its own process */
#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
static void t_add(void){ int a=1; __asm__ volatile("addl $1,%0":"+r"(a)); }
static void t_cli(void){ __asm__ volatile("cli"); }                                   /* disable all interrupts */
static void t_hlt(void){ __asm__ volatile("hlt"); }                                   /* halt the processor */
static void t_out(void){ __asm__ volatile("outb %%al,%%dx"::"a"(0xFE),"d"(0x64)); }   /* reset line of the keyboard controller: restart */
static void t_cr3(void){ unsigned long x; __asm__ volatile("mov %%cr3,%0":"=r"(x)); } /* address of the page table */
static void t_kernel(void){ volatile char c=*(volatile char*)0xffffffff81000000UL; (void)c; }
static void t_other(void){ volatile char c=*(volatile char*)0x100000000000UL; (void)c; }  /* an address that is not in the page table of this process */
int main(void){
    struct { const char *what,*instr; void (*f)(void); } T[]={
        {"normal calculation","add",t_add},{"disable all interrupts","cli",t_cli},{"halt the processor","hlt",t_hlt},{"restart the machine through a port","out",t_out},
        {"read the page table register","mov %cr3",t_cr3},{"read the memory of the kernel","load",t_kernel},{"read an address of no page","load",t_other}};
    printf("%-38s%-12s%s\n","attempt in user mode","instruction","what the hardware and the OS did");
    for(unsigned i=0;i<sizeof T/sizeof*T;i++){
        fflush(stdout); int s; pid_t p=fork();
        if(p==0){ T[i].f(); _exit(0); }
        waitpid(p,&s,0);
        if(WIFSIGNALED(s)) printf("%-38s%-12strap, process ended by signal %d (%s)\n",T[i].what,T[i].instr,WTERMSIG(s),strsignal(WTERMSIG(s)));
        else printf("%-38s%-12sexecuted\n",T[i].what,T[i].instr);
    }
    printf("this program and the machine are still running\n");
    return 0;
}
