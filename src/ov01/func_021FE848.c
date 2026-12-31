#include "types.h"
#include "ov01_w.h"

extern u8 DAT_0221AA24[];
extern u8 *DAT_0218A98C;
extern u8 *DAT_0218A90C;

void func_ov01_021FE848(u32 param_1, s16 *param_2, s16 *param_3)
{
    u8 *r3;
    s32 i;
    u8 *ip;

    i = 0;
    ip = DAT_0221AA24;
    do {
        r3 = ip;
        if ((*(u32 *)(ip + 0x28) & 1) != 0) {
            if (*(u16 *)(ip + 0x24) == param_1) {
                break;
            }
        }
        i = i + 1;
        ip = ip + 100;
    } while (i < 5);
    if (i != 5) {
        if (DAT_0218A98C != (u8 *)0) {
            *param_2 = *(s16 *)(r3 + 0x1c) + *(u16 *)(DAT_0218A98C + param_1 * 4);
            *param_3 = *(s16 *)(r3 + 0x1e) + *(u16 *)(DAT_0218A98C + param_1 * 4 + 2);
            return;
        }
        if (DAT_0218A90C != (u8 *)0) {
            *param_2 = *(s16 *)(r3 + 0x1c) + *(u16 *)(DAT_0218A90C + param_1 * 4);
            *param_3 = *(s16 *)(r3 + 0x1e) + *(u16 *)(DAT_0218A90C + param_1 * 4 + 2);
            return;
        }
        *param_2 = 0;
        *param_3 = 0;
        return;
    }
    if (DAT_0218A98C != (u8 *)0) {
        *param_2 = *(u16 *)(DAT_0218A98C + param_1 * 4);
        *param_3 = *(u16 *)(DAT_0218A98C + param_1 * 4 + 2);
        return;
    }
    if (DAT_0218A90C != (u8 *)0) {
        *param_2 = *(u16 *)(DAT_0218A90C + param_1 * 4);
        *param_3 = *(u16 *)(DAT_0218A90C + param_1 * 4 + 2);
    } else {
        *param_2 = 0;
        *param_3 = 0;
    }
}
