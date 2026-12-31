#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x5f];
    u8 b5f;
    u8 pad1[0x80 - 0x60];
    s16 h80;
    s16 h82;
} Obj022A34EC;

typedef struct {
    u8 pad[0xa4];
    s16 ha4;
    u8 pada6[4];
    s16 haa;
    s16 hac;
    u8 padae[4];
    s16 hb2;
    s16 hb4;
} G4980_022A34EC;

typedef struct {
    s32 w0;
    u8 pad4[0x12 - 4];
    s16 h12;
    s16 h14;
    u8 pad16[0x1c - 0x16];
    s32 w1c;
    s32 w20;
} Blk022A34EC;

extern G4980_022A34EC g_022A4980;
extern Blk022A34EC g_022A4A20;
extern u8 g_020EF258[];
extern s32 g_0218EA0C;
extern u32 g_0218EA10;

void func_022A3678(void);
s32 sub_0203d714(void *, s32);
u8 *sub_020c6d68(s32, s32, s32);
void sub_020807b4(void);
s32 sub_0202a5f4(void);
u32 sub_020807f4(void);
void sub_0207ee30(s32);
void sub_02051330(void *);
void sub_0203dbac(s16, s32, s32);
void sub_02052e08(void *, s32);
void sub_020525b0(void *, s16, s16, u8);

void func_ov07_022A34EC(Obj022A34EC *o)
{
    Blk022A34EC *q;
    s32 r;
    u8 *p;
    u32 v;

    func_022A3678();
    r = sub_0203d714(g_020EF258, 0);
    g_022A4980.ha4 = 2;
    g_022A4980.haa = 1;
    g_022A4980.hac = 2;
    g_022A4980.hb2 = 0xd;
    g_022A4980.hb4 = 0x10;
    q = &g_022A4A20;
    p = sub_020c6d68(g_0218EA0C, g_022A4980.hb2 * g_022A4980.hb4 * 32, -8);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    q->w1c = (s32)p;
    p = sub_020c6d68(g_0218EA0C, q->h12 * q->h14 * 2, -8);
    if (p != 0) sub_020807b4();
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) v = g_0218EA10;
        g_0218EA10 = v;
    }
    q->w20 = (s32)p;
    sub_0207ee30(q->w1c);
    sub_0207ee30(q->w20);
    q->w0 = 9;
    sub_02051330(q);
    sub_0203dbac(0, o->h80, 3);
    sub_0203dbac(1, 0x18d, 3);
    sub_0203dbac(2, o->h82, 3);
    sub_0203dbac(3, 0x18d, 3);
    sub_02052e08(q, r);
    sub_020525b0(q, 0, 1, o->b5f);
}
