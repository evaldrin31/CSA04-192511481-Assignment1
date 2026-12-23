#include <array>
#include <cstdio>
#include <cstdlib>
#include <stdexcept>
struct Train{ std::array<int,4> door{}; int speed_limit=80; };
int main(int argc,char *argv[]){
    Train t; int number=argc>1?atoi(argv[1]):4;
    try{ t.door.at(number)=1; printf("C++:  door %d opened, speed limit is now %d km/h\n",number,t.speed_limit); }
    catch(const std::out_of_range&){ printf("C++:  door %d refused by .at(), speed limit is still %d km/h (door[%d] without .at() is not checked)\n",number,t.speed_limit,number); }
}
