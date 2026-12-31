#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 pad0[0x48];
    s16 h48;
    s16 h4a;
    s16 h4c;
    s16 h4e;
    u8 pad50[2];
    s16 h52;
    u8 pad54[0x70 - 0x54];
    s16 h70;
    u8 pad72[4];
    s16 h76;
    u8 pad78[0x9c - 0x78];
    s32 w9c;
    u8 pad_a0[0x11c - 0xa0];
    u32 w11c;
} O020CEF34;

extern s32 func_arm9_02055810(O020CEF34 *, s16);

void func_arm9_020CEF34(s32 which, O020CEF34 *o, s32 delta, s32 mx, s32 *out1, s32 *out2)
{
    s16 *ps;
    s32 mn;
    s32 nw;
    s16 ref;
    s32 old;

    ref = 99;
    if (o == 0) {
        return;
    }
    switch (which) {
    case 0:
        ps = &o->h48;
        mn = 1;
        if (mx < 0 || mx >= 0x3e7) {
            mx = 0x3e7;
        }
        break;
    case 1:
        ps = &o->h4a;
        mn = 1;
        if (mx < 0 || mx >= 0x3e7) {
            mx = 0x3e7;
        }
        break;
    case 2:
        ps = &o->h4c;
        mn = 1;
        if (mx < 0 || mx >= 0x3e7) {
            mx = 0x3e7;
        }
        break;
    case 3:
        ps = &o->h52;
        mn = 1;
        if (mx < 0 || mx >= 99) {
            mx = 99;
        }
        ref = o->h52;
        break;
    case 4:
        ps = &o->h4e;
        mn = 1;
        if (mx < 0 || mx >= 0x3e7) {
            mx = 0x3e7;
        }
        break;
    case 5:
        ps = &o->h70;
        mn = 0;
        if (mx < 0 || mx >= 100) {
            mx = 100;
        }
        break;
    default:
        return;
    }
    if (delta == 0) {
        if (out1 != 0) {
            *out1 = *ps;
        }
        if (out2 != 0) {
            *out2 = *ps;
        }
        return;
    }
    if (delta > 0 && *ps >= mx) {
        if (out1 != 0) {
            *out1 = *ps;
        }
        if (out2 != 0) {
            *out2 = *ps;
        }
        return;
    }
    old = *ps;
    nw = (s16)(old + delta);
    if (delta > 0) {
        if (nw <= mn) {
            nw = mn;
        } else if (nw >= mx) {
            nw = (s16)mx;
        }
    } else {
        if (nw <= mn) {
            nw = mn;
        }
    }
    *ps = nw;
    if (out1 != 0) {
        *out1 = old;
    }
    if (out2 != 0) {
        *out2 = nw;
    }
    if (which == 3 && delta > 0 && o->h76 < 99 && o->h76 == ref) {
        o->w9c = func_arm9_02055810(o, o->h76);
    }
    if (which != 5) {
        return;
    }
    o->w11c = o->w11c & ~0xc;
    if (o->h70 < 10) {
        o->w11c = o->w11c | 8;
        return;
    }
    if (o->h70 < 0x14) {
        o->w11c = o->w11c | 4;
    }
}
