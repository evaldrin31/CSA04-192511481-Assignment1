#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
int main(int argc,char *argv[]){
    char buf[4096]; ssize_t n; long total=0; int calls=0;
    if(argc!=3){ printf("usage: %s source target\n",argv[0]); return 1; }
    int in=open(argv[1],O_RDONLY);
    if(in<0){ perror(argv[1]); return 1; }
    int out=open(argv[2],O_WRONLY|O_CREAT|O_TRUNC,0644);
    if(out<0){ perror(argv[2]); close(in); return 1; }
    while((n=read(in,buf,sizeof buf))>0){
        if(write(out,buf,n)!=n){ perror("write"); return 1; }
        total+=n; calls++;
    }
    if(n<0) perror("read");
    close(in); close(out);
    printf("%ld bytes copied with %d read and %d write calls\n",total,calls+1,calls);
    return 0;
}
