#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x3c];
    s32 w3c;
    s32 w40;
} O020CED7C;

void func_arm9_020CED7C(O020CED7C *o, s32 mode, s32 c, s32 *out1, s32 *out2)
{
    s32 v;
    s32 n;

    if (o == 0) {
        return;
    }
    if (c < 0 || c >= 0x270f) {
        c = 0x270f;
    }
    if (mode == 0) {
        o->w3c = o->w40;
        if (out1 != 0) {
            *out1 = o->w40;
        }
        if (out2 != 0) {
            *out2 = o->w40;
        }
        return;
    }
    if (mode > 0) {
        v = o->w40;
        if (v >= c) {
            o->w3c = v;
            if (out1 != 0) {
                *out1 = o->w40;
            }
            if (out2 != 0) {
                *out2 = o->w40;
            }
            return;
        }
    }
    v = o->w40;
    n = v + mode;
    if (mode > 0) {
        if (n <= 1) {
            n = 1;
        } else if (n >= c) {
            n = c;
        }
    } else if (n <= 1) {
        n = 1;
    }
    o->w40 = n;
    o->w3c = n;
    if (out1 != 0) {
        *out1 = v;
    }
    if (out2 != 0) {
        *out2 = n;
    }
}
