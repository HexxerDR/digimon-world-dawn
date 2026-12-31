#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad[0x76];
    s16 h76;
} X020EB24C;

typedef struct {
    X020EB24C *x;
    u8 b4;
    u8 b5;
} P020EB24C;

extern s32 sub_020ccee8_r(X020EB24C *);
extern s32 sub_020ccf04(s32, s32);

s32 func_arm9_020EB24C(P020EB24C *a, P020EB24C *b)
{
    s32 r;

    if (a->x == 0 && b->x == 0) {
        return 0;
    }
    if (a->x == 0) {
        return 1;
    }
    if (b->x == 0) {
        return -1;
    }
    r = sub_020ccf04(sub_020ccee8_r(a->x), sub_020ccee8_r(b->x));
    if (r != 0) {
        return r;
    }
    if (a->b5 < b->b5) {
        return -1;
    }
    if (a->b5 > b->b5) {
        return 1;
    }
    if (a->x->h76 > b->x->h76) {
        return -1;
    }
    if (a->x->h76 < b->x->h76) {
        return 1;
    }
    return 0;
}
