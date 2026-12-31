#include "types.h"
#include "arm9_bb.h"

typedef struct {
    s32 w0;
    s32 w4;
    u8 pad8[0x12];
    u8 b1a;
    u8 b1b;
    u8 b1c;
    u8 b1d;
    u8 b1e;
    u8 pad1f[3];
    s16 h22[4];
    u8 pad2a[0x12];
    s32 w3c;
    s32 w40;
    s16 h44;
    s16 h46;
    s16 h48;
    s16 h4a;
    s16 h4c;
    s16 h4e;
    s16 h50;
    s16 h52;
    u16 h54[7];
    u16 h62[7];
    u8 pad70[2];
    s16 h72;
    u8 pad74[2];
    s16 h76;
    u8 pad78[0x24];
    s32 w9c;
    u8 pada0[0x10];
    u8 bb0[0x58];
    s16 h108[8];
    u8 pad118[0x4c];
} Obj02031A14;

typedef struct {
    u8 pad0[2];
    s8 b2;
    u8 b3;
    s32 w4;
    s16 h8;
    s16 ha;
    s16 hc;
    s16 he;
    s16 h10;
    s16 h12;
    s8 b14;
    u8 pad15;
    s16 h16[8];
    u8 pad26;
    u8 b27;
    u8 b28;
    u8 b29;
    u8 b2a;
    u8 b2b;
    u8 pad2c;
    u8 b2d;
    u8 pad2e[0xe];
    u8 b3c;
} Rec02031A14;

typedef struct {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
} Row02031A14;

extern Row02031A14 g_arm9_020EF1B0[];
extern s32 sub_02030714(s32);
extern void sub_0205f204(s32, s32);
extern void sub_02030f78(u8 *, s32);
extern Rec02031A14 *sub_02032ba4(s32);
extern Obj02031A14 *sub_0204a05c(u32);
extern void func_arm9_0201A0E8(void *, void *, s32);
extern u8 sub_02030918(s32);
extern s32 func_arm9_02055810(Obj02031A14 *, s16);

s32 func_arm9_02031A14(Obj02031A14 *p, s32 id, s16 *out)
{
    Rec02031A14 *r;
    Obj02031A14 *b;
    Row02031A14 *t;
    s32 j;
    s32 v;

    *out = -1;
    if (id < 0x41 || id >= 501) {
        return 0;
    }
    sub_02030714(p->w4);
    sub_02030714(id);
    sub_0205f204(p->w0, 2);
    sub_0205f204(p->w0, 1);
    sub_0205f204(p->w0, 0);
    sub_02030f78(p->bb0, id);
    r = sub_02032ba4(id);
    b = sub_0204a05c(0x164);
    func_arm9_0201A0E8(b, p, 0x164);
    b->w4 = id;
    b->b1a = r->b3;
    b->b1b = r->b3c;
    b->b1c = r->b2d;
    b->b1d = sub_02030918(r->b27);
    b->b1e = sub_02030714(id);
    b->h22[0] = r->b28;
    b->h22[1] = r->b29;
    b->h22[2] = r->b2a;
    b->h22[3] = r->b2b;
    j = 0;
    do {
        if (b->h22[j] == 0xff) {
            b->h22[j] = -1;
        }
        j = j + 1;
    } while (j < 4);
    *out = r->b28;
    j = 0;
    do {
        b->h54[j] = p->h54[j];
        j = j + 1;
    } while (j < 4);
    j = 4;
    do {
        b->h54[j] = 0xffff;
        j = j + 1;
    } while (j < 7);
    j = 0;
    do {
        b->h62[j] = 0xffff;
        j = j + 1;
    } while (j < 7);
    j = 0;
    do {
        b->h108[j] = r->h16[j];
        j = j + 1;
    } while (j < 8);
    b->w3c = r->w4;
    b->w40 = r->w4;
    b->h44 = r->h8;
    b->h46 = r->h8;
    b->h48 = r->ha;
    b->h4a = r->hc;
    b->h4c = r->he;
    b->h4e = r->h10;
    b->h50 = r->h12;
    b->h52 = r->b14;
    b->h72 = 0;
    b->h76 = r->b2;
    t = &g_arm9_020EF1B0[b->b1c];
    v = (p->h48 * t->h0) / 100;
    if (v <= 0) {
        v = 1;
    } else if (v > 999) {
        v = 999;
    }
    b->h48 = v;
    v = (p->h4a * t->h2) / 100;
    if (v <= 0) {
        v = 1;
    } else if (v > 999) {
        v = 999;
    }
    b->h4a = v;
    v = (p->h4c * t->h4) / 100;
    if (v <= 0) {
        v = 1;
    } else if (v > 999) {
        v = 999;
    }
    b->h4c = v;
    v = (p->h4e * t->h6) / 100;
    if (v <= 0) {
        v = 1;
    } else if (v > 999) {
        v = 999;
    }
    b->h4e = v;
    v = (p->w40 * t->h8) / 100;
    if (v <= 0) {
        v = 1;
    } else if (v > 9999) {
        v = 9999;
    }
    b->w3c = b->w40 = (s16)v;
    v = (p->h46 * t->ha) / 100;
    if (v <= 0) {
        v = 1;
    } else if (v > 9999) {
        v = 9999;
    }
    b->h46 = v;
    b->h44 = b->h46;
    if (p->h52 > b->h52) {
        b->h52 = p->h52;
    }
    b->w9c = func_arm9_02055810(b, b->h76);
    func_arm9_0201A0E8(p, b, 0x164);
    return 0;
}
