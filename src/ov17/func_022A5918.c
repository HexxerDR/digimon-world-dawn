#include "types.h"
#include "ov17_e.h"

s32 sub_02082478(s32);
s32 sub_02080abc_v(void);
s32 sub_020502a0(s32, s32);
s32 sub_0202bf7c_s(s32);
s32 sub_0208117c_v(void);
void sub_0204bfa4(s32);
s32 sub_0203d440(s16);
void sub_02051724_x(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_ov17_022A6618(s16, s32);
void sub_02050304(s32, s32, s32, s32);
extern s32 D_022A7E00[];

void func_ov17_022A5918(s32 a, s32 b)
{
    s32 r;
    s32 cur;
    s32 u;
    s32 t;

    r = sub_02082478(D_022A7E00[0]);
    if (*(s32 *)(r + 0x1c) != 0x258 || *(s16 *)(r + 0x40) != -1) {
        return;
    }
    cur = (s16)*(s32 *)(r + 0x3c);
    u = sub_02080abc_v();
    if ((u & 1) == 0) {
        if (sub_0202bf7c_s(sub_020502a0(*(s32 *)(r + 0x34), 6)) == 0) {
            if (sub_0208117c_v() == 0 || a < 0 || a >= 4) {
                goto other;
            }
        }
    }
    sub_0204bfa4(1);
    cur = b;
    *(s16 *)(r + 0x40) = b;
    goto done;
other:
    if ((u & 2) != 0 || sub_0202bf7c_s(sub_020502a0(*(s32 *)(r + 0x34), 7)) != 0) {
        sub_0204bfa4(3);
        *(s16 *)(r + 0x40) = 0x270f;
    } else if (a >= 0 && a < 4) {
        cur = a;
    }
done:
    if (cur != *(s32 *)(r + 0x3c) || *(u16 *)(r + 0x24) != 0) {
        *(s32 *)(r + 0x3c) = cur;
        t = sub_0203d440((s16)(*(s32 *)(r + 0x3c) + 0x33c + 0x2000));
        sub_02051724_x(*(s32 *)(r + 0x30), 1, 1, 0xc, 0xc, t, 0, 2, 0x80);
        func_ov17_022A6618(*(s32 *)(r + 0x3c), 0);
        *(u16 *)(r + 0x24) = 0;
    }
    if (*(s16 *)(r + 0x40) != -1) {
        *(s32 *)(r + 0x48) = *(s32 *)(r + 0x3c) * 0x10 + 0x38;
    } else {
        *(s32 *)(r + 0x48) = *(s32 *)(r + 0x48) + (*(s32 *)(r + 0x3c) * 0x10 + 0x38 - *(s32 *)(r + 0x48)) / 2;
    }
    sub_02050304(*(s32 *)(r + 0x34), 1, *(s32 *)(r + 0x44), *(s32 *)(r + 0x48));
    sub_02050304(*(s32 *)(r + 0x34), 0, *(s32 *)(r + 0x44) + 0x58, *(s32 *)(r + 0x48));
}