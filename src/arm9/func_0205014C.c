#include "types.h"
#include "arm9_aa.h"

extern u8 *sub_0204fbdc(s32);
extern void sub_0207ad14(s32);
extern void sub_0207ac54(s32);
extern s32 sub_0207aaa8(u16, s16, s16, u16, u16);
extern void sub_0207d298(s32, u16);
extern void sub_0207d358(s32, u16);
extern void sub_0207c078(s32, s16, s32);
extern s32 sub_0207a944(u16, s16, s16, u16, u16);
extern void sub_0207d260(s32, u16);
extern void sub_0207d320(s32, u16);
extern void sub_0207c034(s32, s16, s32);

s32 func_arm9_0205014C(u16 a, s16 b, s16 c, s32 d, s32 e, s32 f, u16 g, s16 h, s32 id, s32 slot)
{
    u8 *p;
    s32 i;
    s32 s;
    u8 *q;

    p = sub_0204fbdc(id);
    if (p == 0) {
        return -1;
    }
    if (slot == -1) {
        for (i = 0; i < 0x14; i++) {
            if (p[i + 0x2e] == 0xff) {
                break;
            }
        }
        slot = (s8)i;
    }
    q = p + 0x2e;
    if (q[slot] != 0xff) {
        if (*(u16 *)p & 1) {
            sub_0207ad14(q[slot]);
        } else {
            sub_0207ac54(q[slot]);
        }
    }
    if (f < 0) {
        f = 0;
    }
    if (*(u16 *)p & 1) {
        s = sub_0207aaa8(a, b, c, d, e);
        sub_0207d298(s, g);
        sub_0207d358(s, f);
        sub_0207c078(s, h, -1);
    } else {
        s = sub_0207a944(a, b, c, d, e);
        sub_0207d260(s, g);
        sub_0207d320(s, f);
        sub_0207c034(s, h, -1);
    }
    q[slot] = s;
    return slot;
}
