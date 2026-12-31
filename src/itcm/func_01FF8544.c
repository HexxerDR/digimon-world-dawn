#include "types.h"
#include "nitro_hwreg.h"

u32 sub_02006b84(void);
void sub_02006b98(u32);

void func_itcm_01FF8544(s32 ch, u32 src, u32 dst, u32 cnt)
{
    volatile u32 *io = (volatile u32 *)REG_DMA0SAD_ADDR;
    volatile u32 *d;
    u32 e;
    e = sub_02006b84();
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
    sub_02006b98(e);
}
