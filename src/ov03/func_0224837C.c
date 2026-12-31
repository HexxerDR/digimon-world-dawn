#include "types.h"

extern void sub_02006e00(void *);
extern void sub_02248dd8(s32);
extern s32 sub_022482d8(s32);
extern void sub_02248db8(s32);
extern u8 *data_02253B88;

static inline u32 OS_GetVBlankCount(void)
{
    return *(volatile u32 *)0x027FFC3C;
}

static inline void SetSeed(s32 sum)
{
    *(s32 *)(data_02253B88 + 0x58) = sum;
    *(s32 *)(data_02253B88 + 0x58) = *(s32 *)(data_02253B88 + 0x58) * 0x10dcd + 0x3039;
    *(u16 *)(data_02253B88 + 0x5c) = 0;
    *(u16 *)(data_02253B88 + 0x5e) = 0x65;
}

s32 func_ov03_0224837C(void)
{
    u16 buf[3];

    sub_02006e00(buf);
    SetSeed(buf[0] + OS_GetVBlankCount() + buf[1] + buf[2]);
    sub_02248dd8(3);
    {
        s32 r;

        r = sub_022482d8(1);
        if (r == 0x18) {
            sub_02248db8(0x18);
            sub_02248dd8(9);
            return 0;
        }
        if (r == 2) {
            return 1;
        }
        sub_02248db8(r);
        sub_02248dd8(9);
    }
    return 0;
}



