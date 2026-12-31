#include "types.h"
#include "ov17_e.h"

s32 sub_02082478(s32);
s32 sub_0203d440(s16);
void sub_02051724(s32, s32, s16, s8, s32, s32, u16, u16, u16);
s32 sub_02062338(s32);
void func_ov17_022A6388(s32, s32, s32, s32, s32);
void sub_021fec18(s32, s32, s32);
void sub_021fdaa0(s32, s32, s32);
extern s32 D_022A7E00[];
extern u8 D_022A7C8C[];

void func_ov17_022A6210(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    s16 *p;
    s32 r;
    s32 v;
    s32 i;
    s32 m;
    s32 a3;
    s16 *q;
    r = sub_02082478(D_022A7E00[1]);
    p = (s16 *)(D_022A7C8C + a * 0x18);
    v = sub_0203d440((s16)(a + 0x2340));
    sub_02051724(*(s32 *)(r + 0x28), 0, 1, 0x20, 2, v, 0, 0, 0x84);
    i = 0;
    do {
        q = (s16 *)sub_02062338(i);
        q[1] = 0x3e7;
        i++;
        q[3] = 0x3e7;
    } while (i < 12);
    a3 = a * 3;
    func_ov17_022A6388(*(s32 *)(r + 0x2c), p[0], p[1], c, a3);
    func_ov17_022A6388(*(s32 *)(r + 0x30), p[4], p[5], d, a3 + 1);
    func_ov17_022A6388(*(s32 *)(r + 0x34), p[8], p[9], e, a3 + 2);
    i = 0;
    m = 1;
    do {
        if (b & m) {
            sub_021fec18(i, 2, 0);
            sub_021fdaa0(i, 0, 0);
        } else {
            sub_021fec18(i, 3, 0);
            sub_021fdaa0(i, 1, 0);
        }
        i++;
        m = (m & 0x7fff) << 1;
    } while (i < 3);
}
