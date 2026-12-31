#include "types.h"
#include "ov01_w.h"

extern u8 DAT_0221AA24[];
extern u8 DAT_022273D4[];
extern u8 DAT_0221AC18[];
extern u8 DAT_02227234[];

u16 sub_021fe7c8(s32 a);
u16 sub_021fe808(s32 a);

void func_ov01_021FD0C0(u32 param_1, s32 param_2)
{
    s32 i;
    u8 * p;
    u8 * q;
    u8 * p2;
    u8 * q2;
    u16 uVar1;

    if (param_2 == 0) {
        i = 0;
        p = DAT_0221AA24;
        q = DAT_022273D4;
        do {
            if (((*(u32 *)(p + 0x28) & 1) != 0) && (*(u16 *)(p + 0x36) > param_1)) {
                uVar1 = sub_021fe7c8((s32)((u32)**(u16 **)(p + 0x54) << 0xf) >> 0x10);
                *(u16 *)(p + 0x36) = uVar1;
                *q = 1;
            }
            i = i + 1;
            p = p + 100;
            q = q + 1;
        } while (i < 5);
        return;
    }
    i = 0;
    p2 = DAT_0221AC18;
    q2 = DAT_02227234;
    do {
        if (((*(u32 *)(p2 + 0x28) & 1) != 0) && (*(u16 *)(p2 + 0x36) > param_1)) {
            uVar1 = sub_021fe808((s32)((u32)**(u16 **)(p2 + 0x54) << 0xf) >> 0x10);
            *(u16 *)(p2 + 0x36) = uVar1;
            *q2 = 1;
        }
        i = i + 1;
        p2 = p2 + 100;
        q2 = q2 + 1;
    } while (i < 5);
}
