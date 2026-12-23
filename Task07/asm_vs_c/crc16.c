/* CRC-16/CCITT of a hazard telegram: the same source for every processor */
#include <stdint.h>
#include <stddef.h>
uint16_t crc16_c(const uint8_t *p,size_t n){
    uint16_t crc=0xFFFF;
    while(n--){
        crc^=(uint16_t)(*p++<<8);
        for(int i=0;i<8;i++) crc=crc&0x8000?(uint16_t)(crc<<1^0x1021):(uint16_t)(crc<<1);
    }
    return crc;
}
