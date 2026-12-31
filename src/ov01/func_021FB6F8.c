#include "types.h"

typedef struct {
    s16 h0;
    s16 h2;
    u16 h4;
    u16 h6;
    u32 flags;
    u16 id;
    u16 hE;
    u32 slot;
    u16 h14;
    u16 h16;
    u16 h18;
    u16 h1a;
    u16 h1c;
    u16 kind;
    s16 h20;
    u16 h22;
    u8 b24[0x40];
    u8 b64[0x80];
    u8 *pe4;
    u8 *pe8;
    u32 ec;
} Ov01Ent;

typedef struct {
    u8 layer;
    u8 unk1;
    u16 pal;
    u16 unk4;
    s16 x0;
    s16 y0;
    s16 unkA;
    s16 unkC;
    s16 x1;
    s16 y1;
    u8 unk12[2];
    void *data;
    u16 w;
    u16 h;
} Ov01Bg;

typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
    u32 w10;
    u16 h14;
    u16 h16;
} Ov01Obj;

typedef struct {
    u8 flag;
    u8 pad1;
    s16 dy;
    s16 dx;
} Ov01Ofs;

extern Ov01Ent DAT_02209888[];
extern s8 DAT_0221A8AC[];
extern u8 DAT_0220B688[];
extern u8 DAT_02215788[];
extern Ov01Ofs DAT_02207540;
extern u8 *DAT_022081E4[];
extern u32 DAT_02207CDC[];
extern s32 (*DAT_02200030[])(void);

void sub_021fbb4c(u32);
u16 sub_021fb02c(u16, s32);
u16 sub_021fb424(u16);
void sub_0201a0e8(void *, void *, s32);
void sub_0204a3a4(Ov01Bg *);
void sub_02049f5c(Ov01Obj *);

void func_ov01_021FB6F8(u16 a0, s32 a1, u16 a2, u16 a3, u16 a4, u32 a5)
{
    Ov01Bg b;
    Ov01Obj o = {0};
    Ov01Ent *e;
    u8 fb;

    if (a5 >= 0x10) {
        return;
    }
    if ((DAT_02209888[a5].flags & 1) != 0) {
        sub_021fbb4c(a5);
    }
    e = &DAT_02209888[a5];
    e->flags |= 1;
    e->id = a0;
    e->slot = a5;
    e->h0 = a2;
    e->h2 = a3;
    e->h4 = a2;
    e->h6 = a3;
    e->h14 = 0;
    e->h16 = 0;
    e->h18 = 0;
    e->h1a = a4;
    e->h1c = 0;
    e->kind = DAT_0221A8AC[e->id];
    e->h20 = sub_021fb02c(e->id, a1);
    e->h22 = sub_021fb424(e->id);
    sub_0201a0e8(e->b24, DAT_0220B688 + (e->id << 6), 0x40);
    sub_0201a0e8(e->b64, DAT_02215788 + (e->id << 7), 0x80);
    fb = DAT_02207540.flag;
    b.layer = 0;
    e->pe4 = DAT_022081E4[e->id];
    e->pe8 = e->pe4 + 0xe;
    e->ec = DAT_02207CDC[e->id];
    b.pal = e->h20;
    b.unk4 = e->h22;
    b.x0 = e->h0 + (fb == 0 ? DAT_02207540.dx : 0);
    b.y0 = e->h2 + (fb != 0 ? 0 : DAT_02207540.dy);
    b.unkA = 0;
    b.unkC = 0;
    b.x1 = *(u16 *)(e->pe4 + 0xa);
    b.y1 = *(u16 *)(e->pe4 + 0xc);
    b.data = *(u8 **)(DAT_02215788 + (a0 << 7)) + 0xc;
    b.w = 0x20;
    b.h = 0x20;
    sub_0204a3a4(&b);
    o.w4 = *(u32 *)(*(u8 **)(DAT_0220B688 + (e->id << 6)) + 0x14);
    o.w8 = DAT_02200030[e->kind]() + (e->h20 << 5);
    o.h14 = *(u32 *)(*(u8 **)(DAT_0220B688 + (e->id << 6)) + 0x10);
    sub_02049f5c(&o);
}