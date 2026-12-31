#include "types.h"
#include "ov08_x.h"

s32 func_020306DC(s32);
s16 *func_0208020C(u16);
s16 *func_021FD930(s32, s32);

void func_ov08_02285DDC(s32 a, s32 b, s16 c, s16 d, s16 e, s16 f)
{
    s16 *q;
    s16 *t;
    if (a != -1) {
        q = func_0208020C(func_020306DC(a));
        if (g_02296D70.f2 == 0) {
            t = func_021FD930(0, 0x40);
            if (t != 0) {
                t[1] = c + q[1];
                t[3] = d + q[2];
            }
        } else {
            t = func_021FD930(0, 0);
            if (t != 0) {
                t[1] = c + q[1];
                t[3] = d + q[2];
            }
        }
    }
    if (b == -1) {
        return;
    }
    q = func_0208020C(func_020306DC(b));
    if (g_02296D70.f2 == 0) {
        t = func_021FD930(1, 0x40);
        if (t == 0) {
            return;
        }
        t[1] = e + q[1];
        t[3] = f + q[2];
        return;
    }
    t = func_021FD930(1, 0);
    if (t == 0) {
        return;
    }
    t[1] = e + q[1];
    t[3] = f + q[2];
}
