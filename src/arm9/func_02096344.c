#include "types.h"

extern u32 sub_02093B38(void);
s32 sub_02093bb0(s32);
extern s32 sub_02083c74(void);
void sub_0209b0c8(void);
s32 sub_0209b048(void);
s32 sub_02096144(void);
s32 sub_02096218(void);
s32 sub_020962e0(u8 *);
s32 sub_02096250(u8 *);
s32 sub_020961ac(u8 *);
s32 sub_02096190(u8 *);

s32 func_arm9_02096344(void)
{
    s32 pad;
    u32 r5;
    u8 *p;
    r5 = sub_02093B38();
    p = (u8 *)sub_02093bb0(0x10);
    if (sub_02083c74() == 9) {
        switch (r5) {
        case 10:
            r5 = sub_020962e0(p);
            break;
        case 12:
            r5 = sub_02096250(p);
            break;
        case 13:
            r5 = sub_02096218();
            break;
        case 14:
            r5 = sub_020961ac(p);
            break;
        case 15:
            r5 = sub_02096190(p);
            break;
        case 11:
            r5 = sub_02096144();
            break;
        default:
            break;
        }
    } else {
        switch (r5) {
        case 0xf:
            r5 = sub_02096190(p);
            break;
        case 0xb:
            r5 = sub_02096144();
            break;
        case 0xe:
            sub_0209b048();
            sub_0209b0c8();
        default:
            *(u8 *)(p + (p[0xd13] << 2) + 0x444) = 2;
            r5 = 0xb;
            break;
        }
    }
    return r5;
}
