#include "types.h"
#include "ov14_z.h"

u32 sub_02080abc_w(u32);
void sub_0204bfa4_1(s32);

void func_ov14_022A6E9C(void)
{
    u8 *p = (u8 *)sub_0208245c();
    u32 flags = 0;
    s32 v;
    s32 r3;
    *(s32 *)(p + 0x28) = 0;
    if (*(s32 *)(p + 0x2c) == 0) {
        return;
    }
    v = sub_0208113c();
    if (v != 0) {
        if (sub_0208114c() != 0) {
            s32 a = sub_0208118c();
            s32 b = sub_0208119c();
            s32 c = sub_020cfb40(*(s32 *)(p + 0x34), -1, a, b);
            switch (c) {
            case 1:
                flags |= 4;
                break;
            case 2:
                flags |= 8;
                break;
            case 3:
                flags |= 1;
                break;
            case 4:
                flags |= 2;
                break;
            }
        }
    } else {
        v = sub_02080abc_w(v);
        if (v & 1) {
            flags |= 8;
        } else {
            v = sub_02080abc_w(v);
            if (v & 2) {
                flags |= 4;
            } else {
                v = sub_02080abc_w(v);
                if (v & 0x200) {
                    flags |= 1;
                } else {
                    v = sub_02080abc_w(v);
                    if (v & 0x100) {
                        flags |= 2;
                    }
                }
            }
        }
    }
    r3 = *(s32 *)(p + 0x3c);
    if (r3 == 1) {
        flags &= ~3;
    }
    if (flags & 8) {
        sub_0204bfa4_1(1);
        *(s32 *)(p + 0x28) = 1;
        return;
    }
    if (flags & 4) {
        sub_0204bfa4_1(3);
        *(s32 *)(p + 0x28) = 2;
        return;
    }
    if (flags & 1) {
        *(s32 *)(p + 0x38) = (*(s32 *)(p + 0x38) + r3 - 1) % r3;
        sub_022a7014(p);
        sub_0204bfa4_1(0xd);
        return;
    }
    if (flags & 2) {
        *(s32 *)(p + 0x38) = (*(s32 *)(p + 0x38) + r3 + 1) % r3;
        sub_022a7014(p);
        sub_0204bfa4_1(0xd);
    }
}




