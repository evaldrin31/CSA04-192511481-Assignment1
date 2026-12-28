/* the program stops suddenly after 100 records: which records are in the file?  ./lost write|fwrite|flush FILE */
#define _DEFAULT_SOURCE
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
int main(int argc,char *argv[]){
    if(argc!=3) return 2;
    FILE *f=fopen(argv[2],"w"); if(!f){ perror(argv[2]); return 1; }
    for(int i=0;i<100;i++){
        if(!strcmp(argv[1],"write")){ if(write(fileno(f),"gate 07 opened \n",16)!=16) return 1; }
        else if(fwrite("gate 07 opened \n",1,16,f)!=16) return 1;
        if(!strcmp(argv[1],"flush")&&fflush(f)) return 1;
    }
    _exit(0);                                   /* like a crash: the library cannot empty its buffer any more */
}
