#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "protocol.h"
int main(void)
{
    assert(crc16((const uint8_t *)"123456789",9)==0x4b37);
    int16_t values[]={100,-200,300,-400};
    uint8_t f[FRAME_SIZE], out[FRAME_SIZE];
    makeFrame(f,CMD_STEP,9,values);
    assert(f[0]==0xaa && f[1]==0x55 && read16(f+6)==-200);
    uint8_t bad[FRAME_SIZE]; memcpy(bad,f,sizeof f); bad[5]^=1;
    for(unsigned i=0;i<FRAME_SIZE;i++) assert(!parseByte(bad[i],out));
    for(unsigned i=0;i<FRAME_SIZE-1;i++) assert(!parseByte(f[i],out));
    assert(parseByte(f[FRAME_SIZE-1],out) && !memcmp(f,out,sizeof f));
    puts("PASS: firmware CRC and parser recovery");
}
