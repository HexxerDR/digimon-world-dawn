#include "types.h"

typedef struct {
    u8 pad0[0xe];
    s16 a;
    s16 b;
} Cb02067E54Rec;

Cb02067E54Rec *sub_0204fbdc(u8);
void sub_0204fbf8(u8, s16, s16);

u8 func_arm9_02067E54(u8 id, s16 x, s16 y, s16 dx, s16 dy)
{
    Cb02067E54Rec *r;
    s16 t1;
    s16 t2;
    u8 flag;

    flag = 0;
    r = sub_0204fbdc(id);
    if (r == NULL) {
        return 1;
    }
    t1 = r->a;
    t2 = r->b;
    t1 += dx;
    if (dx < 0) {
        if (t1 <= x) {
            flag |= 1;
            t1 = x;
        }
    } else if (dx > 0) {
        if (t1 >= x) {
            flag |= 1;
            t1 = x;
        }
    } else {
        flag |= 1;
    }
    t2 += dy;
    if (dy < 0) {
        if (t2 <= y) {
            flag |= 2;
            t2 = y;
        }
    } else if (dy > 0) {
        if (t2 >= y) {
            flag |= 2;
            t2 = y;
        }
    } else {
        flag |= 2;
    }
    sub_0204fbf8(id, t1, t2);
    return flag == 3;
}
