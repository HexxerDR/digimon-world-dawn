#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x1a];
    u8 b1a;
    u8 pad1b[0x5b];
    s16 h76;
} Ent;

typedef struct {
    Ent *e;
    u8 pad4;
    u8 b5;
} Slot;

s32 func_arm9_020EB1BC(Slot *a, Slot *b)
{
    Ent *x = a->e;
    Ent *y;
    if (x == 0 && b->e == 0) {
        return 0;
    }
    if (x == 0) {
        return 1;
    }
    y = b->e;
    if (y == 0) {
        return -1;
    }
    if (x->b1a < y->b1a) {
        return -1;
    }
    if (x->b1a > y->b1a) {
        return 1;
    }
    if (x->h76 > y->h76) {
        return -1;
    }
    if (x->h76 < y->h76) {
        return 1;
    }
    if (a->b5 < b->b5) {
        return -1;
    }
    if (a->b5 > b->b5) {
        return 1;
    }
    return 0;
}
