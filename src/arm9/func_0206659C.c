#include "types.h"
#include "arm9_bb.h"

typedef struct {
    s32 w0;
    void *w4;
    u8 *w8;
    s32 wc[14];
} Blob206659C;

typedef struct {
    s16 x;
    s16 y;
    u16 id;
    u8 pad6[2];
    s32 w8;
    u32 flags;
    s16 h10;
    u16 h12;
    u16 h14;
    u16 h16;
    u8 pad18[4];
    Blob206659C blob;
} P206659C;

typedef struct {
    u8 pad0[0x24];
    u32 w24;
    u8 pad28[0x7a - 0x28];
    s16 h7a;
    u8 pad7c[0x84 - 0x7c];
    u16 h84;
    u16 h86;
    u8 pad88[0xec - 0x88];
    Blob206659C blob;
} E206659C;

typedef struct {
    u8 pad0[4];
    s32 w4;
} N206659C;

extern P206659C g_0213AC24[];
extern u8 g_021710DC[];
extern s32 sub_02032eac(s16);
extern N206659C *sub_02032ae4(s32);
extern s32 sub_02030698(s32);
extern void sub_0206143c(u16, s16, s16, u16, u32);
extern E206659C *func_arm9_02062370(s32);
extern void func_02205E94(s32);

void func_arm9_0206659C(void)
{
    s32 i;
    P206659C *base;
    P206659C *p;
    E206659C *e;
    P206659C *cur;
    s32 id;
    u16 v;

    base = g_0213AC24;
    for (i = 0, cur = base; i < 0x30; i++, cur++) {
        p = cur;
        if (i >= 1 && i <= 3) {
            if (base[1].id == 0xffff) {
                continue;
            }
            id = sub_02032eac(i - 1);
            if (id == 0) {
                continue;
            }
            if (cur->id == 0xffff) {
                p = &base[1];
                p->flags &= ~0x70;
                p->w8 = i;
                if (i == 3) {
                    p->flags |= 0x40;
                } else if (i == 2) {
                    p->flags |= 0x30;
                } else {
                    p->flags |= 0x20;
                }
            }
            v = sub_02030698(sub_02032ae4(id)->w4);
            p->id = v;
            sub_0206143c(v, p->x, p->y, i, i);
        } else {
            if (cur->id == 0xffff) {
                continue;
            }
            if (func_arm9_02062370(cur->w8) != 0) {
                continue;
            }
            sub_0206143c(cur->id, cur->x, cur->y, cur->h16, cur->w8);
        }
        e = func_arm9_02062370(p->w8);
        e->w24 = p->flags;
        e->h7a = p->h10;
        e->h84 = p->h12;
        e->h86 = p->h14;
        if ((p->flags & 0xf0) == 0x50) {
            func_02205E94(p->w8);
        }
        e->blob = p->blob;
        if (p->blob.w0 == 0) {
            e->blob.w0 = 0;
            e->blob.w4 = e;
        } else if (p->blob.w0 == 2) {
            e->blob.w4 = e;
            e->blob.w8 = g_021710DC;
        } else if (p->blob.w0 == 1) {
            e->blob.w4 = e;
            e->blob.w8 = g_021710DC;
        } else if (p->blob.w0 == 3) {
            e->blob.w4 = e;
        } else if (p->blob.w0 == 4) {
            e->blob.w4 = e;
        } else if (p->blob.w0 == 5) {
            e->blob.w4 = e;
            e->blob.w8 = g_021710DC;
        }
        if (p->blob.w0 == 6) {
            e->blob.w4 = e;
        }
    }
}