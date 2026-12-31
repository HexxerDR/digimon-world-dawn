#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x60];
    u8 b60;
    u8 pad1[2];
    s8 b63;
    u8 pad2[2];
    s16 h66;
} Obj022A2F40;

typedef struct {
    u8 pad0[0x10];
    u16 *p10;
} G4880_022A2F40;

typedef struct {
    u8 pad[0x7c];
    s16 h7c;
    u8 pad7e[4];
    s16 h82;
    s16 h84;
    u8 pad86[4];
    s16 h8a;
    s16 h8c;
} G4980_022A2F40;

typedef struct {
    s32 w0;
    u8 pad4[0x1c - 4];
    s32 w1c;
    s32 w20;
} Blk022A2F40;

extern G4880_022A2F40 g_022A4880;
extern G4980_022A2F40 g_022A4980;
extern Blk022A2F40 g_022A49F8;
extern s32 g_0218EA0C;
extern u32 g_0218EA10;

void func_ov07_022A30C4(void);
s32 sub_0203d734(s32);
u8 *sub_020c6d68(s32, s32, s32);
void sub_020807b4(void);
s32 sub_0202a5f4(void);
u32 sub_020807f4(void);
void sub_0207ee30(s32);
void sub_02051330(void *);
void sub_02052a0c(void *, s32, s32, u16);
void sub_020525b0(void *, s16, s16, u8);

void func_ov07_022A2F40(Obj022A2F40 *o)
{
    Blk022A2F40 *q;
    s32 r;
    u8 *p;
    u32 v;

    if ((u16)(g_022A4880.p10[o->h66 + o->b63] + 2) <= 1) {
        return;
    }
    func_ov07_022A30C4();
    r = sub_0203d734(((s16 *)g_022A4880.p10)[o->h66 + o->b63]);
    q = &g_022A49F8;
    g_022A4980.h7c = 2;
    g_022A4980.h82 = 1;
    g_022A4980.h84 = 1;
    g_022A4980.h8a = 0x1c;
    g_022A4980.h8c = 2;
    p = sub_020c6d68(g_0218EA0C, 0x700, -8);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    q->w1c = (s32)p;
    p = sub_020c6d68(g_0218EA0C, 0x70, -8);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    q->w20 = (s32)p;
    sub_0207ee30(q->w1c);
    sub_0207ee30(q->w20);
    q->w0 = 1;
    sub_02051330(q);
    sub_02052a0c(q, r, 0, 0x270f);
    sub_020525b0(q, 2, 1, o->b60);
}
