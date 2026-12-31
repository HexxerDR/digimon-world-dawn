#include "types.h"
#include "ov07_oc.h"

typedef struct {
    s32 f00;
    u16 f04;
    u16 f06;
    u16 f08;
    u16 f0a;
    u16 f0c;
    u16 f0e;
    u16 f10;
    s16 f12;
    s16 f14;
    u16 f16;
    s32 f18;
    s32 f1c;
    s32 f20;
    s32 f24;
} Obj022926F8;

typedef struct {
    u8 pad0[0x20];
    s32 w20;
    s32 w24;
    u8 pad1[0x4c - 0x28];
    u16 h4c;
    u8 pad2[0x5c - 0x4e];
    s16 h5c;
} Self022926F8;

extern u8 g_022A4798[];
extern u8 g_022A4810[];
extern u8 g_022A47B0[];
extern u8 g_022A47C8[];
extern u8 g_022A47F8[];
extern u8 g_02135A00[];
extern u8 g_021387C8[];
extern u8 g_0213ABC8[];

void sub_0207f194(void *, s32, s32, s32);
void func_0207F158(void *, s32, s32, s32);
s32 sub_0204d1b0(s16, s16, s16, s32, s32);
s32 sub_0204d180(s16, s16, s16, s32, s32);
void sub_0204b99c(u8, u16);
s16 sub_0204b90c(u8, s32);
void func_020529AC(void);
s32 sub_0204a05c(s32);
void sub_02051330(Obj022926F8 *);
void sub_02052e08(void *, s32);
void sub_02052474(s16, s16, Obj022926F8 *);
void func_02051BC4(void *);
s32 sub_0203de28(s32);
void sub_0203db84(s16, s32);
s32 sub_0203441c(s32);
void sub_0203d86c(s32, s32, s32, s32);
s32 sub_0203df2c(s32);
s32 sub_0203c5e8(s32);
void func_020529C4(void);
void sub_0204b62c(s32, s16, s16);
void sub_0204b64c(s32, s16, s16);

void func_ov07_022926F8(Self022926F8 *s)
{
    Obj022926F8 o;
    s32 t;
    s32 r;

    sub_0207f194(g_022A4798, 0x59, 0, 0);
    func_0207F158(g_022A4810, 0x59, 0, 0);
    s->w20 = sub_0204d1b0(2, 0xe, 6, 1, 0x2710);
    s->w24 = sub_0204d180(2, 0xe, 6, 1, 0x2710);
    sub_0207f194(g_022A47B0, 0x86, 1, 2);
    func_0207F158(g_022A47C8, 0x88, 1, 2);
    func_0207F158(g_022A47F8, 0x8a, 2, 2);
    sub_0204b99c(2, s->h4c);
    s->h4c = sub_0204b90c(2, 1);
    func_020529AC();
    o.f04 = 2;
    o.f0a = sub_0204b90c(2, 0xa);
    o.f0c = 2;
    o.f12 = 5;
    o.f14 = 2;
    o.f1c = sub_0204a05c(0x140);
    o.f20 = sub_0204a05c(0x14);
    o.f00 = 1;
    sub_02051330(&o);
    sub_02052e08(&o, (s32)g_02135A00);
    sub_02052474(0x17, 7, &o);
    if (o.f12 != 0 && o.f14 != 0) {
        func_02051BC4(&o);
        __clear(&o, sizeof(o));
    }
    t = sub_0203de28(g_021387C8[0xa28]);
    sub_0203db84(0, t);
    t = sub_0203441c(*(u16 *)(g_0213ABC8 + 0x58));
    sub_0203db84(1, t);
    r = sub_0204a05c(0xe);
    sub_0203d86c(*(s32 *)(g_021387C8 + 0xa2c), 6, r, 0);
    sub_0203db84(2, r);
    t = sub_0203c5e8(sub_0203df2c(0x4b));
    o.f04 = 2;
    o.f0a = sub_0204b90c(2, 0x130);
    o.f0c = 2;
    o.f12 = 0x13;
    o.f14 = 8;
    o.f1c = sub_0204a05c(0x1300);
    o.f20 = sub_0204a05c(0x130);
    o.f00 = 1;
    sub_02051330(&o);
    sub_02052e08(&o, t);
    sub_02052474(0xa, 0xa, &o);
    if (o.f12 != 0 && o.f14 != 0) {
        func_02051BC4(&o);
        __clear(&o, sizeof(o));
    }
    func_020529C4();
    s->h5c = sub_0204b90c(2, 0x12);
    sub_0204b62c(0, 0, 0);
    sub_0204b62c(1, 0, 0);
    sub_0204b62c(2, 0, 0);
    sub_0204b62c(3, 0, 0);
    sub_0204b64c(0, 0, 0);
    sub_0204b64c(1, 0, 0);
    sub_0204b64c(2, 0, 0);
    sub_0204b64c(3, 0, 0);
}
