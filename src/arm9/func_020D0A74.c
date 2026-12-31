#include "types.h"

typedef struct {
    s16 h0;
    s16 h2;
} E020D0A74;

typedef struct {
    u8 pad0[0x30];
    s32 w30;
    u16 h34;
    s16 h36;
} O020D0A74;

extern E020D0A74 *sub_020d05f8(E020D0A74 *);

E020D0A74 *func_arm9_020D0A74(O020D0A74 *o, E020D0A74 *q)
{
    s32 r;
    s32 a;
    s32 z1;
    s32 z2;

    a = o->h36;
    r = 1;
    if ((o->h34 & (r << a)) == 0) {
        o->h34 = o->h34 | (r << a);
        o->w30 = r;
        return sub_020d05f8(q);
    }
    z1 = 0;
    z2 = z1;
    do {
        q = sub_020d05f8(q);
        switch ((u32)q->h0) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        case 8:
            o->h36 = o->h36 + 1;
            break;
        case 9:
        case 10:
            if (o->h36 < a) {
                r = z2;
            }
            break;
        case 11:
            if (o->h36 == a) {
                r = z1;
            } else {
                o->h36--;
            }
            break;
        }
    } while (r != 0);
    o->w30 = 1;
    return q;
}
