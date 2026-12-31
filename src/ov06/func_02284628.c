#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    s32 f1c;
    s16 f20;
    u8 pad22[6];
    s32 f28;
    s16 f2c;
    u16 f2e;
    u8 f30;
    u8 pad31[0xb];
    s32 f3c;
    s32 f40;
    u16 *f44;
    s8 f48;
    u8 pad49;
    u16 f4a;
    s16 f4c;
} Obj02284628;

typedef struct {
    u8 pad0[0x1d];
    u8 f1d;
    u8 pad1e[0xfe];
    u32 f11c;
} Mon02284628;

typedef struct {
    u16 *p0;            /* five messages per item */
    u32 f4;
    u16 *f8;
    u32 fc;
} Ent02284628;

extern void *sub_0208245c(void);
extern Mon02284628 *sub_02032ae4(s32);
extern void sub_0203d354(s32);
extern s32 sub_0203d40c(s32);
extern void sub_02284d08(void *);
extern void *sub_02062370(s32);
extern void sub_02284de0(void *);
extern s32 sub_0203bfc4(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 sub_0203d21c(s32);
extern s32 sub_0203d714(u8 *, s32);
extern void sub_0202c1ec(s32, s32, s32, s32, s32);
extern s32 sub_0202cbc4(void);
extern void sub_0202cb34(void);
extern void sub_0202ea00(s32);
extern void sub_020823e8(s32);
extern void sub_0202e5d4(s32, s32);
extern void sub_0202e5f0(s32, s32);
extern void sub_02285fe4(s32);
extern void sub_0203d3dc(void);
extern s32 sub_02082090(s32);
extern s32 sub_0202d05c(void);
extern void sub_0202d01c(s32, s32, s32);
extern void sub_0203383c(s32, s32);
extern void sub_0203387c(s32, s32);
extern void sub_0205ecc8(u16, s32);
extern u16 data_0214B004;
extern u8 data_02101110[];
extern void *g_02298a20;
extern Ent02284628 g_0229663c[];

void func_ov06_02284628(void)
{
    Obj02284628 *o = (Obj02284628 *)sub_0208245c();
    Mon02284628 *m;
    Ent02284628 *ent;
    u16 val;
    s32 a;
    s32 b;
    s32 r6;
    s32 v;
    void *p;

    m = sub_02032ae4(o->f28);
    ent = &g_0229663c[m->f1d];
    if (o->f20 > 0) {
        o->f20 = o->f20 - 1;
        return;
    }

    switch (o->f1c) {
    case 0:
        o->f30 = 0xff;
        o->f48 = -1;
        if ((u16)(s16)(o->f2c - 0x4d) <= 1) {
            o->f1c = 0x258;
            return;
        }
        {
            u16 *msgs = ent->p0;
            sub_0203d354(m->f1d + 1);
            o->f44 = &msgs[o->f2c * 5];
        }
        o->f40 = 0;
        switch (o->f2c) {
        case 0x23:
        case 0x24:
        case 0x25:
        case 0x26:
        case 0x27:
            o->f4a |= 1;
            o->f4c = (s16)(sub_02082090(0x2328) / 4500);
            break;
        default:
            break;
        }
        o->f1c++;
        break;

    case 1:
        data_0214B004 |= 8;
        sub_02284d08(o);
        p = sub_02062370(o->f2e);
        *(u16 *)((u8 *)p + 0x78) = 0;
        *(u16 *)((u8 *)p + 0x7a) = 0x10;
        if (o->f4a & 1) {
            o->f1c = 0x1f4;
        } else {
            o->f1c = 0xc8;
        }
        break;

    case 0xc8:
        v = o->f40;
        o->f40 = v + 1;
        val = o->f44[v];
        if (v + 1 > 5 || val == 0xffff) {
            if (o->f2c == 0x22) {
                sub_0205ecc8(ent->f8[4], 1);
            }
            o->f1c = 0x2710;
            return;
        }
        o->f3c = sub_0203bfc4(sub_0203d40c(val), o->f30, 5, 2, 0x10, 4, 2, 2);
        o->f1c = 0x12c;
        break;

    case 0x12c:
        if (sub_0203d21c(o->f3c) != 1) {
            o->f1c = 0xc8;
        }
        break;

    case 0x1f4:
        v = sub_0203d40c(o->f44[0]);
        o->f3c = sub_0203bfc4(v, o->f30, 5, 2, 0x10, 4, 2, 2);
        o->f1c++;
        break;

    case 0x1f5:
        if (sub_0203d21c(o->f3c) == 1) {
            return;
        }
        sub_02284de0(o);
        o->f20 = 0x10;
        o->f1c++;
        break;

    case 0x1f6:
        if (o->f4c != 0) {
            a = sub_0203d40c(o->f44[2]);
            b = sub_0203d40c(o->f44[1]);
        } else {
            a = sub_0203d40c(o->f44[1]);
            b = sub_0203d40c(o->f44[2]);
        }
        sub_0202d01c(3, a, b);
        o->f1c++;
        break;

    case 0x1f7:
        if (sub_0202d05c() == -1) {
            return;
        }
        sub_02284d08(o);
        o->f1c++;
        break;

    case 0x1f8:
        r6 = sub_0202d05c();
        if (o->f2c == 0x27) {
            if (r6 == o->f4c) {
                sub_0203383c(o->f28, 5);
            } else {
                sub_0203387c(o->f28, 5);
            }
        } else if (r6 == o->f4c) {
            sub_0205ecc8(ent->f8[o->f2c - 0x23], 1);
        }
        if (r6 == o->f4c) {
            v = sub_0203d40c(o->f44[3]);
        } else {
            v = sub_0203d40c(o->f44[4]);
        }
        o->f3c = sub_0203bfc4(v, o->f30, 5, 2, 0x10, 4, 2, 2);
        o->f1c++;
        break;

    case 0x1f9:
        if (sub_0203d21c(o->f3c) != 1) {
            o->f1c = 0x2710;
        }
        break;

    case 0x258:
        if (o->f2c == 0x4e) {
            v = sub_0203d714(data_02101110, 3);
        } else {
            v = sub_0203d714(data_02101110, 2);
        }
        sub_0202c1ec(v, 0, 0xd, 9, 2);
        o->f1c++;
        break;

    case 0x259:
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        if (o->f2c != 0x4e) {
            o->f1c = 0x2710;
            return;
        }
        o->f1c++;
        break;

    case 0x25a:
        sub_0202ea00(0xc4e);
        o->f1c++;
        break;

    case 0x25b:
        o->f1c++;
        break;

    case 0x25c:
        o->f20 = 2;
        o->f1c++;
        break;

    case 0x25d:
        o->f1c++;
        break;

    case 0x25e:
        data_0214B004 &= ~8;
        sub_020823e8((s32)g_02298a20);
        g_02298a20 = 0;
        break;

    case 0x2710:
        if (!(m->f11c & 0x400)) {
            sub_0203383c(o->f28, 4);
            sub_0202e5d4(o->f28, 0x400);
            sub_0202e5f0(o->f28, 0xc000);
            sub_02285fe4(o->f28);
        }
        sub_02284de0(o);
        sub_0203d3dc();
        data_0214B004 &= ~8;
        sub_020823e8((s32)g_02298a20);
        g_02298a20 = 0;
        break;

    default:
        break;
    }
}
