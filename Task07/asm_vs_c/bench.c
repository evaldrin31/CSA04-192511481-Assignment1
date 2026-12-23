/* checks that both versions give the same result and measures the time per 16-byte telegram */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <time.h>
uint16_t crc16_c(const uint8_t*,size_t); uint16_t crc16_asm(const uint8_t*,size_t);
static double now(void){ struct timespec t; clock_gettime(CLOCK_MONOTONIC,&t); return t.tv_sec*1e9+t.tv_nsec; }
static double run(uint16_t (*f)(const uint8_t*,size_t),uint8_t *m){
    double best=1e18; volatile unsigned sum=0;
    for(int r=0;r<7;r++){ double t=now(); for(int i=0;i<1000000;i++){ m[0]=i; m[1]=i>>8; sum+=f(m,16); } t=now()-t; if(t<best) best=t; }
    return best/1e6;
}
int main(void){
    uint8_t m[256]; unsigned x=1; long same=0;
    for(int i=0;i<256;i++) m[i]=i*37+11;
    for(int i=0;i<100000;i++){ x=x*1103515245u+12345u; for(int k=0;k<8;k++) m[(x>>k)&255]^=x>>16; size_t n=(x>>8)&255; same+=crc16_c(m,n)==crc16_asm(m,n); }
    printf("check value for \"123456789\": C %04X, assembly %04X (CRC-16/CCITT-FALSE: 29B1), same result for %ld of 100000 random telegrams\n",crc16_c((const uint8_t*)"123456789",9),crc16_asm((const uint8_t*)"123456789",9),same);
    double c=run(crc16_c,m),a=run(crc16_asm,m);
    printf("time for one 16-byte telegram: C %.1f ns, assembly %.1f ns\n",c,a);
    return same!=100000;
}
