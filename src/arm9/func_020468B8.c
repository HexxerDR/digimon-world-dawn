#include "types.h"
#include "arm9_aa.h"

extern u8 *sub_0208245c(void);
extern void sub_0202c1a8(s32, s32, s32, s32, s32, s32);
extern s32 sub_0202cbc4(void);
extern void sub_0203e8ec(s32, s16);
extern void sub_0203ebc4(u8);
extern void func_arm9_020823D8(u8 *);

void func_arm9_020468B8(void)
{
    u8 *o;
    s32 r;

    o = sub_0208245c();
    switch (*(s32 *)(o + 0x1c)) {
    case 0:
        sub_0202c1a8(*(s16 *)(o + 0x68), *(s16 *)(o + 0x6a), -1, 0xc, 4, *(u16 *)(o + 0x6c) == 0 ? 0 : 2);
        *(s32 *)(o + 0x1c) = 0x12c;
        return;
    case 0x12c:
        r = sub_0202cbc4();
        switch (r) {
        case -1:
            return;
        case 0:
            sub_0203e8ec(-0x7fe1, 0);
            *(s32 *)(o + 0x1c) = 0x2710;
            return;
        case 1:
        case 0x270f:
            break;
        default:
            return;
        }
        sub_0203e8ec(-0x7fe1, 1);
        *(s32 *)(o + 0x1c) = 0x2710;
        return;
    case 0x2710:
        sub_0203ebc4(*(s16 *)(o + 0x6e) & 0xff);
        func_arm9_020823D8(o);
        return;
    }
}
