#include "types.h"
#include "arm9_bb.h"
#include "nitro_hwreg.h"

typedef struct {
    u16 h0;
    u8 b2;
    u8 b3;
    u8 pad4[0xe];
    s16 h12;
    u8 pad14[0xc];
    u16 *p20;
    u16 *p24;
} Rec0203BFC4;

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    s32 w20;
    s32 w24;
    s32 w28;
    u16 h2c;
    s16 h2e;
    s16 h30;
    s16 h32;
    s16 h34;
    u8 b36;
    u8 pad37;
    s32 w38;
    s16 h3c;
    u8 pad3e[4];
    u16 h42;
    u16 h44;
    u8 pad46[4];
    s16 h4a;
    s16 h4c;
    u8 pad4e[6];
    s32 w54;
    s32 w58;
    s32 w5c;
    s32 w60;
    void *w64;
    s32 w68;
    u16 *w6c;
} Obj0203BFC4;

extern char g_arm9_0203C254[];
extern u8 g_arm9_0213E3F8[];
extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];
extern void sub_0203c56c(void);
extern Rec0203BFC4 *sub_0204fbdc(s32, s32);
extern Obj0203BFC4 *sub_02082320(char *, s32);
extern s32 sub_020c6d68(s32, u32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern void sub_02051330(s32 *);
extern void sub_02052164(s32 *, s32);
extern void sub_0205216c(s32 *, s32);
extern void sub_0205167c(s32 *);
extern s32 sub_0203c5fc(s32);
extern void func_arm9_0203D840(u32, u8 *);
extern void sub_0203c890(u8 *, s32 *, s16);
extern s32 sub_0202a7c4(s32, s32, void (*)(void));
extern void sub_0202b93c(s32, s32, s32, s32, s32, s32);
extern Obj0203BFC4 *func_arm9_02082478(s32);
extern s32 sub_020824b8(Obj0203BFC4 *);

void func_arm9_0203BFC4(s32 p0, s32 p1, s32 p2, s32 p3, s16 p5, s16 p6, u16 p7, u16 p8)
{
    Obj0203BFC4 *o;
    Rec0203BFC4 *rec;
    s32 r;
    u32 u;
    u16 *src;
    s32 i;
    s32 j;
    s32 off;
    s32 h;
    s32 w;

    rec = sub_0204fbdc(p1, reg_GX_POWCNT);
    o = sub_02082320(g_arm9_0203C254, 0x120);
    o->w1c = 0;
    o->w28 = 0;
    o->w20 = 0;
    o->w24 = 10;
    h = p6;
    o->h2c = (rec->h0 & 1) ? (p8 | 1) : p8;
    w = p5;
    o->h2e = 0;
    o->h30 = 1;
    o->h32 = p2;
    o->h34 = p3;
    o->w68 = 0;
    o->b36 = p1;
    o->w60 = 0xffff;
    r = sub_020c6d68(g_arm9_0218EA0C[0], (s16)w * (s16)h * 2, 4);
    if (r != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u = sub_020807f4();
        if (u <= g_arm9_0218EA10[0]) {
            u = g_arm9_0218EA10[0];
        }
        g_arm9_0218EA10[0] = u;
    }
    o->w6c = (u16 *)r;
    if (o->h2c & 2) {
        src = rec->p20;
    } else {
        src = rec->p24;
    }
    i = 0;
    if (h > 0) {
        off = 0;
        do {
            j = 0;
            if (w > 0) {
                do {
                    (o->w6c + off)[j] = (src + p2)[rec->h12 * p3 + j];
                    j = j + 1;
                } while (j < w);
            }
            i = i + 1;
            p3 = p3 + 1;
            off = off + w;
        } while (i < h);
    }
    if (o->h2c & 2) {
        o->h3c = (s8)rec->b3;
    } else {
        o->h3c = (s8)rec->b2;
    }
    o->h42 = 0xffff;
    o->h44 = p7;
    o->h4a = p5;
    o->h4c = p6;
    o->w54 = 0;
    o->w58 = 0;
    if (o->h2c & 1) {
        o->w38 = 1;
    } else {
        o->w38 = 0;
    }
    sub_02051330(&o->w38);
    sub_02052164(&o->w38, 3);
    sub_0205216c(&o->w38, 0xf);
    sub_0205167c(&o->w38);
    func_arm9_0203D840(sub_0203c5fc(p0), g_arm9_0213E3F8);
    sub_0203c890(g_arm9_0213E3F8, &o->w38, o->h4a << 3);
    o->w64 = g_arm9_0213E3F8;
    if ((o->h2c & 4) == 0) {
        o->w68 = sub_0202a7c4(0, 0, sub_0203c56c);
        sub_0202b93c(0, 0, 0x100, 0xc0, 0, o->w68);
        func_arm9_02082478(o->w68)->w60 = sub_020824b8(o);
    }
    sub_020824b8(o);
}
