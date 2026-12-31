#include "types.h"
#include "arm9_d.h"
#include "nitro_hwreg.h"

typedef struct {
    u8 pad0[0x1c];
    s32 state;
    u8 pad20[0x48];
    u8 b68;
} O02047198;

extern u16 *sub_0204fbdc(s32);
extern void sub_0204fbf8(s32, s32, s32);
extern void sub_0204fc2c(u8, s32, s32, s32, s32);
extern u32 sub_0204fc64(u8);
extern void sub_02002860(u32, s32, s32, s32, s32);
extern void sub_0203ebc4(u8);
extern void sub_020823d8(void *);

void func_arm9_02047198(O02047198 *o, u8 *ip)
{
    u16 *h;

    h = sub_0204fbdc(*(s8 *)ip);
    switch (o->state) {
    case 500:
        sub_0204fbf8(*(s8 *)ip, 0, 0);
        o->state = 0x2710;
        return;
    case 600:
        sub_0204fbf8(*(s8 *)ip, 0, -24);
        o->state = o->state + 1;
        return;
    case 601:
        sub_0204fc2c(*ip, 0, 0, 0, 4);
        o->state = o->state + 1;
        return;
    case 602:
        if (sub_0204fc64(*ip) == 0) {
            o->state = 0x2710;
        }
        return;
    case 700:
        sub_0204fbf8(*(s8 *)ip, 0, 0);
        if ((*h & 1) != 0) {
            sub_02002860(REG_DB_BLDCNT_ADDR, 1, 0x3e, 10, 0x14);
        } else {
            sub_02002860(REG_BLDCNT_ADDR, 1, 0x3e, 10, 0x14);
        }
        o->state = 0x2710;
        return;
    case 800:
        sub_0204fbf8(*(s8 *)ip, 0, 0);
        o->state = 0x2710;
        return;
    case 0x2710:
        sub_0203ebc4(o->b68);
        sub_020823d8(o);
        return;
    }
}
