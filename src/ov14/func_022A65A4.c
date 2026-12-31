#include "types.h"
#include "ov14_p.h"

void func_ov14_022A65A4(u8 *p)
{
    u8 *e;
    P_Box a;
    P_Box b;
    u16 off;
    s32 i;
    s32 s;
    u8 id;

    a = g_022A7384_P.a;
    b = g_022A7384_P.b;
    off = 0;
    sub_022a647c(p);
    id = p[0x39];
    func_0204FF5C_q(id, *(s8 *)(p + 0x38), g_022A7384_P.q, 0, 0);
    for (i = 0; i < 6; i++) {
        sub_020cfe24(*(s32 *)(p + 0x3c), i + 10, 999, 0);
    }
    s = *(s16 *)(p + 0x4e);
    for (i = 0; i < 6 && s + i < *(s32 *)(p + 0x44); i++) {
        s32 v;
        e = (u8 *)(*(s32 *)(p + 0x40) + ((s + i) << 4));
        func_02051A04_a(id, a.b0, a.b1, a.b2, a.b3, sub_0203defc(*(s32 *)(e + 4)), off, p[0x20], 3, 2, 0);
        off = a.b2 * a.b3 + off;
        a.b1 += a.b3;
        v = *(s32 *)(e + 8);
        {
            s32 m = 2;
            if (v == 0) m = 4;
            if (v == 1) m = 1;
            if (v == 2) m = 0;
            if (v == 3) m = 3;
            func_020CFC44_a(*(s32 *)(p + 0x3c), i + 10, m, -1);
        }
        sub_020cfe24(*(s32 *)(p + 0x3c), i + 10, 0x60, 0);
        if (*(s32 *)(e + 12) != 0) {
            func_02051A04_a(id, b.b0, b.b1, b.b2, b.b3, sub_020ccee8(), off, *(s8 *)(p + 0x20) + 1, 3, 1, 0);
            off = b.b2 * b.b3 + off;
        }
        b.b1 += b.b3;
    }
    sub_0204ff40(id);
}
