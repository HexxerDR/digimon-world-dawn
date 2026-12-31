#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0x10];
    s32 w10[8];
    s32 w30;
    u16 h34;
    s16 h36;
} Obj020D0B58;

extern s16 *sub_020d05f8(s16 *);

s16 *func_arm9_020D0B58(Obj020D0B58 *o, s16 *op)
{
    u32 ok;
    u32 f;
    u32 g;
    s16 saved;
    s32 v;
    s32 idx;
    s32 t;

    saved = o->h36;
    f = 1;
    t = op[1];
    idx = op[2];
    v = op[3];
    if ((o->h34 & (1 << saved)) == 0) {
        switch (t) {
        case 0:
            ok = v == o->w10[idx];
            break;
        case 1:
            ok = v != o->w10[idx];
            break;
        case 2:
            ok = o->w10[idx] <= v;
            break;
        case 3:
            ok = o->w10[idx] < v;
            break;
        case 4:
            ok = o->w10[idx] >= v;
            break;
        case 5:
            ok = o->w10[idx] > v;
            break;
        }
        if (ok == 1) {
            o->h34 |= (1 << saved);
            o->w30 = 1;
            return sub_020d05f8(op);
        }
        g = 1;
        do {
            op = sub_020d05f8(op);
            switch (op[0]) {
            case 8:
                o->h36 = o->h36 + 1;
                break;
            case 9:
            case 10:
                if (o->h36 < saved) {
                    g = 0;
                } else if (o->h36 == saved) {
                    g = 0;
                }
                break;
            case 11:
                if (o->h36 == saved) {
                    g = 0;
                } else {
                    o->h36 = o->h36 - 1;
                }
                break;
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
            }
        } while (g != 0);
        o->w30 = 1;
        return op;

    }
    do {
        op = sub_020d05f8(op);
        switch (op[0]) {
        case 8:
            o->h36 = o->h36 + 1;
            break;
        case 9:
        case 10:
            if (o->h36 < saved) {
                f = 0;
            }
            break;
        case 11:
            if (o->h36 == saved) {
                f = 0;
            } else {
                o->h36--;
            }
            break;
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
        }
    } while (f != 0);
    o->w30 = 1;
    return op;
}
