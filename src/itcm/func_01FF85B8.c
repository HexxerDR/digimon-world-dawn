#include "types.h"
#include "nitro_hwreg.h"

u32 sub_02006b84(void);
void sub_02006b98(u32);

void func_itcm_01FF85B8(s32 ch, u32 src, u32 dst, u32 cnt)
{
    volatile u32 *d;
    u32 off;
    u32 e;
    e = sub_02006b84();
    off = ch * 12;
    d = (volatile u32 *)(REG_DMA0SAD_ADDR + off);
    *(volatile u32 *)(REG_DISPCNT_ADDR + off + 0xB0) = src;
    d[1] = dst;
    d[2] = cnt;
    sub_02006b98(e);
}
