/* the same mistake in three languages: a sensor reports door 4, but only the doors 0 to 3 exist */
#include <stdio.h>
#include <stdlib.h>
struct train{ int door[4]; int speed_limit; };
int main(int argc,char *argv[]){
    struct train t={{0,0,0,0},80};      /* C does not check the index: door[4] is the memory of speed_limit */
    int number=argc>1?atoi(argv[1]):4;
    t.door[number]=1;
    printf("C:    door %d opened, speed limit is now %d km/h\n",number,t.speed_limit);
    return 0;
}
