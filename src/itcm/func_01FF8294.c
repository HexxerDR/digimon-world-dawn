#include "types.h"
#include "nitro_hwreg.h"

u32 func_itcm_01FF8294(u32 src, u8 *dst, s32 len)
{
    u32 base;
    s32 cnt;
    u32 cmd;
    u32 word;

    base = (*(volatile u32 *)0x027FFE60 & ~0x7000000u) | 0xA1000000u;
    cnt = -(s32)(src & 0x1FF);
    while (reg_MI_MCCNT1 & 0x80000000u) {
    }
    *(volatile u8 *)0x040001A1 = 0x80;
    src += cnt;
    if (cnt >= len) {
        return src;
    }
    do {
        *(volatile u8 *)REG_MCCMD0_ADDR = 0xB7;
        *(volatile u8 *)0x040001A9 = (u8)(src >> 24);
        *(volatile u8 *)0x040001AA = (u8)(src >> 16);
        *(volatile u8 *)0x040001AB = (u8)(src >> 8);
        *(volatile u8 *)REG_MCCMD1_ADDR = (u8)src;
        *(volatile u8 *)0x040001AD = 0;
        *(volatile u8 *)0x040001AE = 0;
        *(volatile u8 *)0x040001AF = 0;
        reg_MI_MCCNT1 = base;
        for (;;) {
            cmd = reg_MI_MCCNT1;
            if (cmd & 0x800000) {
                word = reg_MI_MCD1;
                if (cnt >= 0 && cnt < len) {
                    *(u32 *)(dst + cnt) = word;
                }
                cnt += 4;
            }
            if (!(cmd & 0x80000000u)) {
                break;
            }
        }
        src += 0x200;
    } while (cnt < len);
    return src;
}
