#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 b0;
    s8 b1;
    u8 pad2[4];
    u8 b6;
    u8 pad7[0x5c - 7];
    u8 s5c[0x28];
    u8 s84[8];
    s32 w8c;
    u8 pad90[0xc];
    s16 h9c;
    s16 h9e;
    u8 padA0[0x128 - 0xa0];
    u8 s128[8];
    s32 w130;
    u8 pad134[0xc];
    s16 h140;
    s16 h142;
    u8 pad144[0x1e2 - 0x144];
    s16 h1e2;
    u8 pad1e4[2];
    s16 h1e6;
    u8 pad1e8[0x1f2 - 0x1e8];
    s16 h1f2;
    u8 pad1f4[2];
    s16 h1f6;
    u8 pad1f8[0x20a - 0x1f8];
    s16 h20a;
    u8 pad20c[2];
    s16 h20e;
    u8 pad210[0x10];
} Obj0205A434;

typedef struct {
    s16 h0;
    u8 pad2[2];
    s16 h4;
    u8 pad6[4];
    s16 ha;
    u8 padc[4];
    u8 b10;
    u8 b11;
    u8 b12;
    u8 pad13;
    s32 w14;
    u8 pad18[0x10];
} Ent0205A434;

extern Obj0205A434 g_arm9_0216FD60[];
extern Ent0205A434 g_arm9_0216FB80[];
extern u8 sub_0205A3F8(s32);
extern void sub_0204c8ac(s32, s32, s32);
extern void sub_0204c1fc(void);
extern void sub_0205353c(u8 *);
extern void sub_0203d86c(u32, u32, u8 *, s32);
extern void sub_02052e94(u8 *, u8 *);
extern void sub_02052648(u8 *, s32, s32);
extern u8 *func_arm9_02032AE4(s32);
extern u32 sub_0205487c(void);
extern u8 *sub_02032c38(s32);
extern u8 *sub_02053e6c(s32);
extern void sub_020590cc(u8, u16);

void func_arm9_0205A434(s32 a)
{
    Obj0205A434 *o;
    Ent0205A434 *e;
    u8 buf[0x14];
    u8 *r;
    u16 v;

    o = g_arm9_0216FD60 + sub_0205A3F8(a);
    e = g_arm9_0216FB80 + o->b1;
    if (e->h0 > 0 && e->h4 <= 0) {
        sub_0204c8ac((sub_0205A3F8(a) + 5) * 0x10 + 0x900, 0x10, -11);
        sub_0204c1fc();
        o->b0 = o->b0 | 0x40;
        e->b10 = 0xff;
        e->b11 = 0xff;
    } else if (e->h0 <= 0 && e->h4 > 0) {
        sub_0204c8ac((sub_0205A3F8(a) + 5) * 0x10 + 0x900, 0x10, 0);
        sub_0204c1fc();
        o->b0 = o->b0 & ~0x40;
        e->b10 = 0xff;
        e->b11 = 0xff;
    }
    o->w8c = e->h4;
    o->h9c = o->h1e2;
    o->h9e = o->h1e6;
    sub_0205353c(o->s84);
    if (o->b1 <= 5) {
        o->w130 = e->ha;
        o->h140 = o->h1f2;
        o->h142 = o->h1f6;
        sub_0205353c(o->s128);
    }
    if ((o->b0 & 8) == 0) {
        sub_0203d86c(e->b12, 2, buf, 0);
        *(u16 *)(buf + 4) = 0xffff;
        sub_02052e94(o->s5c, buf);
        sub_02052648(o->s5c, o->h20a, o->h20e);
    }
    o->b0 = o->b0 | 0x10;
    if (o->b1 <= 5) {
        r = func_arm9_02032AE4(e->w14);
        v = r[0x1a];
    } else if ((sub_0205487c() & 0x40) == 0) {
        r = sub_02032c38(e->w14);
        v = r[3];
    } else {
        r = sub_02053e6c(e->w14);
        v = r[0x1a];
    }
    if (e->b10 == 0xff) {
        sub_020590cc(o->b6, v);
        return;
    }
    if (e->b10 != 5) {
        sub_020590cc(o->b6, e->b10 + 9);
        return;
    }
    sub_020590cc(o->b6, v);
}
