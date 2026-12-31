#include "types.h"
#include "arm9_d.h"

extern u8 *sub_0208245c(void);
extern u32 func_arm9_02082478(s32);
extern void sub_0205093c(s16 *, u16, u16);
extern void sub_0204fbf8(u8, s16, s16);
extern u32 sub_0203d40c(s32);
extern s32 sub_0203bfc4(s32, u8, s32, s32, s32, s32, s32, s32);
extern void sub_02043294(u8 *);
extern void sub_0204351c(u8 *);
extern void sub_0204367c(u8 *);
extern s32 sub_0203d21c(s32);
extern void sub_0203ebc4(u8);
extern void func_arm9_020823D8(u8 *);
extern s32 g_arm9_021699F0;
extern u8 g_arm9_0214AFF8[];

void func_arm9_02042F88(void)
{
    s16 xy[4];
    u8 *o;
    u32 r;
    s32 t;
    s32 v;

    o = sub_0208245c();
    r = func_arm9_02082478(g_arm9_021699F0);
    if (r == 0) {
        *(s32 *)(o + 0x1c) = 10000;
    }
    t = *(s32 *)(o + 0x1c);
    switch (t) {
    case 0:
        sub_0205093c(xy, *(u16 *)(o + 0x30), *(u16 *)(o + 0x64));
        sub_0204fbf8(*(u8 *)(r + 0x25), xy[0], xy[1]);
        t = (*(u16 *)(o + 0x24) & 1) ? 6 : 2;
        sub_0203d390(*(u16 *)(o + 0x26) / 100 + 0x22);
        v = sub_0203bfc4(sub_0203d40c(*(u16 *)(o + 0x26) % 100), *(u8 *)(o + 0x32), 5, 2, 0x10, 4, 2, t);
        *(s32 *)(o + 0x34) = v;
        *(s32 *)(g_arm9_0214AFF8 + 0x10) = v;
        sub_02043294(o);
        sub_0204351c(o);
        sub_0204367c(o);
        *(s32 *)(o + 0x1c) = 300;
        return;
    case 300:
        if (sub_0203d21c(*(s32 *)(o + 0x34)) == 1) {
            return;
        }
        break;
    case 10000:
        break;
    default:
        return;
    }
    sub_0203ebc4(*(u16 *)(o + 0x38) & 0xff);
    *(s32 *)(g_arm9_0214AFF8 + 0x10) = 0;
    func_arm9_020823D8(o);
}
