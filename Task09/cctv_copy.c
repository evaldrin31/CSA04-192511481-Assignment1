/* CCTV recorder, 2 GB from the camera buffer to the disk: interrupts and CPU time of the three I/O methods (2 us per interrupt) */
#include <stdio.h>
int main(void){
    double size[2]={2e9,2147483648.0}; const char *n[2]={"2 GB = 2,000,000,000 bytes","2 GiB = 2,147,483,648 bytes"};
    for(int i=0;i<2;i++){
        printf("%s\n  %-46s%16s%16s%14s\n",n[i],"method","interrupts","CPU time","buffers");
        double w=size[i]/4; printf("  %-46s%16.0f%14.1f s%14s\n","interrupt-driven, one interrupt per 4-byte word",w,w*2e-6,"4 bytes");
        int b[3]={4096,65536,1048576};
        for(int k=0;k<3;k++){ double x=size[i]/b[k]; long c=(long)x+(x>(long)x); char s[60],m[30]; snprintf(s,60,"DMA, one interrupt per block of %d KB",b[k]/1024); snprintf(m,30,"2 x %d KB",b[k]/1024); printf("  %-46s%16ld%14.4f s%14s\n",s,c,c*2e-6,m); }
    }
    return 0;
}
