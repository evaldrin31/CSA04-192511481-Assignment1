/* writes the vDSO, a small library that the kernel maps into every process, into a file */
#include <stdio.h>
#include <string.h>
int main(void){
    char l[256]; unsigned long a=0,b=0; FILE *f=fopen("/proc/self/maps","r");
    while(fgets(l,sizeof l,f)) if(strstr(l,"[vdso]")) sscanf(l,"%lx-%lx",&a,&b);
    fclose(f); f=fopen("vdso.so","wb"); if(a) fwrite((void*)a,1,b-a,f); fclose(f); return 0;
}
