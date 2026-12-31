#include "types.h"
#include "ov01_w.h"

extern s32 DAT_0221A98C[];
extern s32 DAT_0221A9A0[];

u8 *sub_0208245c(void);
void sub_021fc7d0(u16, s16, s16, u16, u32, u16, u8, u8, u32);
void sub_021fd8f4(u32, u32, u32);
void sub_020823d8(s32);

void func_ov01_021FCEA0(s32 param_1)
{
    u8 *p;

    p = sub_0208245c();
    switch (*(u16 *)(p + 0x24)) {
    case 0xFFFF:
        *(u16 *)(p + 0x24) = 0;
        return;
    case 0:
        *(s16 *)(p + 0x26) = *(s16 *)(p + 0x26) + 1;
        if (*(s32 *)(p + 0x20) > *(s16 *)(p + 0x26)) {
            return;
        }
        *(s16 *)(p + 0x26) = 0;
        *(u16 *)(p + 0x24) = *(u16 *)(p + 0x24) + 1;
        return;
    case 1:
        if (param_1 == 0) {
            sub_021fc7d0(*(u16 *)(p + 0x28), *(s16 *)(p + 0x2a), *(s16 *)(p + 0x2c), *(u16 *)(p + 0x2e),
                         *(u32 *)(p + 0x1c), *(u16 *)(p + 0x30), *(u8 *)(p + 0x32), *(u8 *)(p + 0x33), 0);
            sub_021fd8f4(*(u32 *)(p + 0x1c), 0x10, 0);
        } else {
            sub_021fc7d0(*(u16 *)(p + 0x28), *(s16 *)(p + 0x2a), *(s16 *)(p + 0x2c), *(u16 *)(p + 0x2e),
                         *(u32 *)(p + 0x1c), *(u16 *)(p + 0x30), *(u8 *)(p + 0x32), *(u8 *)(p + 0x33), 0x40);
            if (*(u8 *)(p + 0x34) != 0) {
                sub_021fd8f4(*(u32 *)(p + 0x1c), 0x10, 0x40);
            }
        }
        *(u16 *)(p + 0x24) = *(u16 *)(p + 0x24) + 1;
        return;
    case 2:
        if (param_1 == 0) {
            sub_020823d8(DAT_0221A98C[*(u32 *)(p + 0x1c)]);
            DAT_0221A98C[*(u32 *)(p + 0x1c)] = 0;
        } else {
            sub_020823d8(DAT_0221A9A0[*(u32 *)(p + 0x1c)]);
            DAT_0221A9A0[*(u32 *)(p + 0x1c)] = 0;
        }
        return;
    }
}
