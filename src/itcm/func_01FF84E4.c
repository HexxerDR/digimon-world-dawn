#include "types.h"
#include "nitro_hwreg.h"

void func_itcm_01FF84E4(s32 ch, u32 src, u32 dst, u32 cnt)
{
    volatile u32 *d;
    volatile u32 *io = (volatile u32 *)REG_DMA0SAD_ADDR;
    d = (volatile u32 *)(REG_DMA0SAD_ADDR + ch * 12);
    *(volatile u32 *)(REG_DISPCNT_ADDR + ch * 12 + 0xB0) = src;
    d[1] = dst;
    d[2] = cnt;
    (void)*io;
    (void)*io;
    if (ch == 0) {
        d[0] = 0;
        d[1] = 0;
        d[2] = 0x81400001;
    }
    (void)*io;
    (void)*io;
}
