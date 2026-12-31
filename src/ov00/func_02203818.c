#include "types.h"
#include "ov00_t.h"

typedef struct {
    u8 pad0[0x10]; s32 f10; s32 f14;
    u8 pad18[2]; s16 h1a;
    u8 pad1c[0xa]; s16 h26;
    u8 pad28[0x14]; s32 f3c; s32 f40; s32 f44; s32 f48; s16 h4c; s16 h4e;
} St;
extern St D_0218A4A0;
typedef struct { u8 pad0[6]; u16 h6; u8 pad8[0xa]; u16 h12; u8 pad14[0xa]; u16 h1e; } Cfg2;
extern Cfg2 *D_0218A868;
extern float sub_020287b0(float);
extern s32 __aeabi_idivmod(s32, s32);

typedef union { s32 w; struct { s16 lo; s16 hi; } h; } V;

void func_ov00_02203818(s16 x, s16 y, s32 sp)
{
    V a, b;
    s16 len;
    s32 dx, dy;
    Cfg2 *c;
    D_0218A4A0.f10 = 0;
    D_0218A4A0.f14 = 0;
    *(s16 *)((u8 *)&D_0218A4A0 + 0x12) = x;
    *(s16 *)((u8 *)&D_0218A4A0 + 0x16) = y;
    if (sp != -1) {
        c = D_0218A868;
        if (c->h6 == 0) {
            dx = x - D_0218A4A0.h1a;
            dy = y - D_0218A4A0.h26;
            a.h.hi = dx;
            b.h.hi = dy;
            len = (s16)sub_020287b0((float)(dx * dx + dy * dy));
        } else if (c->h12 == 0) {
            dx = x - *(s16 *)((u8 *)&D_0218A4A0 + 0x1e);
            dy = y - *(s16 *)((u8 *)&D_0218A4A0 + 0x2a);
            a.h.hi = dx;
            b.h.hi = dy;
            len = (s16)sub_020287b0((float)(dx * dx + dy * dy));
        } else if (c->h1e == 0) {
            dx = x - *(s16 *)((u8 *)&D_0218A4A0 + 0x22);
            dy = y - *(s16 *)((u8 *)&D_0218A4A0 + 0x2e);
            a.h.hi = dx;
            b.h.hi = dy;
            len = (s16)sub_020287b0((float)(dx * dx + dy * dy));
        }
        if (len == 0) {
            len = 1;
        }
        D_0218A4A0.f44 = sp * (a.w / len);
        D_0218A4A0.f48 = sp * (b.w / len);
        D_0218A4A0.f3c = a.w;
        D_0218A4A0.f40 = b.w;
        D_0218A4A0.h4c = 0;
        D_0218A4A0.h4e = 0;
        if (a.h.hi > 0) {
            D_0218A4A0.h4c = -1;
        } else if (a.h.hi < 0) {
            D_0218A4A0.h4c = 1;
        }
        if (b.h.hi > 0) {
            D_0218A4A0.h4e = -1;
        } else if (b.h.hi < 0) {
            D_0218A4A0.h4e = 1;
        }
    } else {
        D_0218A4A0.f3c = 0;
        D_0218A4A0.f40 = 0;
        D_0218A4A0.f44 = 0;
        D_0218A4A0.f48 = 0;
        D_0218A4A0.h4c = 0;
        D_0218A4A0.h4e = 0;
    }
}
