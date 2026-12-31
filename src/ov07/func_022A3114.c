#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x62];
    u8 b62;
    s8 b63;
    u8 pad2[2];
    s16 h66;
} Obj022A3114;

typedef struct {
    u8 pad0[0x10];
    u16 *p10;
} G4880_022A3114;

typedef struct {
    u8 pad[0x54];
    s16 h54;
    u8 pad56[4];
    s16 h5a;
    s16 h5c;
    u8 pad5e[4];
    s16 h62;
    s16 h64;
} G4980_022A3114;

typedef struct {
    s32 w0;
    u8 pad4[0x1c - 4];
    s32 w1c;
    s32 w20;
} Blk022A3114;

extern G4880_022A3114 g_022A4880;
extern G4980_022A3114 g_022A4980;
extern Blk022A3114 g_022A49D0;
extern s32 g_0218EA0C;
extern u32 g_0218EA10;

void func_ov07_022A3298(void);
s32 sub_0203d720(s16);
u8 *sub_020c6d68(s32, s32, s32);
void sub_020807b4(void);
s32 sub_0202a5f4(void);
u32 sub_020807f4(void);
void sub_0207ee30(s32);
void sub_02051330(void *);
void sub_02052a0c(void *, s32, s32, u16);
void sub_020525b0(void *, s16, s16, u8);

void func_ov07_022A3114(Obj022A3114 *o)
{
    Blk022A3114 *q;
    s32 r;
    u8 *p;
    u32 v;

    if ((u16)(g_022A4880.p10[o->h66 + o->b63] + 2) <= 1) {
        return;
    }
    func_ov07_022A3298();
    r = sub_0203d720(((s16 *)g_022A4880.p10)[o->h66 + o->b63]);
    q = &g_022A49D0;
    g_022A4980.h54 = 2;
    g_022A4980.h5a = 1;
    g_022A4980.h5c = 1;
    g_022A4980.h62 = 0xa;
    g_022A4980.h64 = 2;
    p = sub_020c6d68(g_0218EA0C, 0x280, -8);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    q->w1c = (s32)p;
    p = sub_020c6d68(g_0218EA0C, 0x28, -8);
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
    sub_020525b0(q, 3, 1, o->b62);
}
