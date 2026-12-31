#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 pad0[0x1c];
    u8 b1c;
    u8 pad1d[0x23];
    s32 w40;
    u8 pad44[2];
    s16 h46;
    s16 h48;
    s16 h4a;
    s16 h4c;
    s16 h4e;
} O020558E8;

extern u8 g_0211E298[];
extern u16 sub_02082090(u16);

void func_arm9_020558E8(O020558E8 *o, s16 *out)
{
    u8 *e;
    s32 v;

    e = g_0211E298 + (s16)o->b1c * 0xc;
    v = (e[1] + sub_02082090(e[0])) / 10;
    v = (s16)v;
    if (v < 0) {
        v = 0;
    }
    out[0] = o->w40 + v;
    if (out[0] > 0x270f) {
        out[0] = 0x270f;
    }
    e = g_0211E298 + o->b1c * 0xc;
    v = (e[3] + sub_02082090(e[2])) / 10;
    v = (s16)v;
    if (v < 0) {
        v = 0;
    }
    out[1] = o->h46 + v;
    if (out[1] > 0x270f) {
        out[1] = 0x270f;
    }
    e = g_0211E298 + o->b1c * 0xc;
    v = (e[5] + sub_02082090(e[4])) / 10;
    v = (s16)v;
    if (v < 0) {
        v = 0;
    }
    out[2] = o->h48 + v;
    if (out[2] > 0x3e7) {
        out[2] = 0x3e7;
    }
    e = g_0211E298 + o->b1c * 0xc;
    v = (e[7] + sub_02082090(e[6])) / 10;
    v = (s16)v;
    if (v < 0) {
        v = 0;
    }
    out[3] = o->h4a + v;
    if (out[3] > 0x3e7) {
        out[3] = 0x3e7;
    }
    e = g_0211E298 + o->b1c * 0xc;
    v = (e[9] + sub_02082090(e[8])) / 10;
    v = (s16)v;
    if (v < 0) {
        v = 0;
    }
    out[4] = o->h4c + v;
    if (out[4] > 0x3e7) {
        out[4] = 0x3e7;
    }
    e = g_0211E298 + o->b1c * 0xc;
    v = (e[0xb] + sub_02082090(e[0xa])) / 10;
    v = (s16)v;
    if (v < 0) {
        v = 0;
    }
    out[5] = o->h4e + v;
    if (out[5] > 0x3e7) {
        out[5] = 0x3e7;
    }
}
