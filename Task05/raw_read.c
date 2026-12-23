/* read() without the C library: the program loads the registers itself and executes the trap (x86-64 Linux) */
#include <stdio.h>
#include <fcntl.h>
static long raw3(long number,long a,const void *b,long c){
    long result;
    __asm__ volatile("syscall":"=a"(result):"a"(number),"D"(a),"S"(b),"d"(c):"rcx","r11","memory");
    return result;
}
int main(void){
    char buf[64]; int fd=open("sample.log",O_RDONLY);
    long n=raw3(0,fd,buf,sizeof buf);      /* number 0 = read:  rax=0, rdi=fd, rsi=buf, rdx=64 */
    long w=raw3(1,1,buf,n);                /* number 1 = write: rax=1, rdi=1,  rsi=buf, rdx=n  */
    long bad=raw3(0,99,buf,sizeof buf);    /* descriptor 99 is not open */
    printf("read returned %ld, write returned %ld, read on a closed descriptor returned %ld (-EBADF)\n",n,w,bad);
    return 0;
}
