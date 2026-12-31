#include "types.h"

typedef struct {
    s16 e0, e1, e2, e3, e4, e5;
} Ent;

typedef struct {
    u8 pad0[0x1c];
    s16 x;          /* 0x1c */
    s16 y;          /* 0x1e */
    u8 pad20[4];
} Path;

typedef struct {
    u8 pad0[0x1c];
    s16 state;      /* 0x1c */
    s16 timer;      /* 0x1e */
    s16 idx;        /* 0x20 */
    u8 pad22[2];
    Path *f24;      /* 0x24 */
    s16 *f28;       /* 0x28 */
    s16 *f2c;       /* 0x2c */
    u16 f30;        /* 0x30 */
    u16 flags;      /* 0x32 */
    void *f34;      /* 0x34 */
    void *f38;      /* 0x38 */
} Obj;

extern void *sub_0208245c(void);
extern s32 sub_020c6d68(s32, u32, s32);
extern void sub_020807b4(void);
extern s32 sub_0202a5f4(void);
extern u32 sub_020807f4(void);
extern s32 sub_0202e4a0(s32, s16, s16, s32, s32, s32, s32, s16);
extern s32 sub_0202e4f8(s32, s16, s16, u16, s32, s32, s32, s16);
extern u16 sub_02082090(s32);
extern void sub_0202bdec(s16, s16 *, Path *);
extern s32 sub_0202bee8(Path *);
extern void sub_0207c37c(u16, s16, s16);
extern void sub_0207ac54(s32);
extern void sub_0207c3c8(s32, s32, s32);
extern void sub_0207ad14(s32);
extern s32 g_arm9_0218EA0C[];
extern u32 g_arm9_0218EA10[];
extern Ent g_arm9_0211C3D0[];

void func_arm9_020E05FC(void)
{
    Obj *o;
    s32 i;
    s32 a;
    s32 n;
    s32 v;
    s32 t;
    u32 m;
    u16 fl;
    s16 sl;
    Ent *e;
    s16 buf[6];

    o = (Obj *)sub_0208245c();
    if (o->timer > 0) {
        o->timer--;
        return;
    }
    switch (o->state) {
    case 0:

    fl = o->flags;
    if (fl & 1) {
        o->f34 = sub_0207c37c;
        o->f38 = sub_0207ac54;
    } else {
        o->f34 = sub_0207c3c8;
        o->f38 = sub_0207ad14;
    }

    a = sub_020c6d68(g_arm9_0218EA0C[0], 0x6c0, 4);
    if (a != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        m = sub_020807f4();
        if (m <= g_arm9_0218EA10[0]) {
            m = g_arm9_0218EA10[0];
        }
        g_arm9_0218EA10[0] = m;
    }
    o->f24 = (Path *)a;

    a = sub_020c6d68(g_arm9_0218EA0C[0], 0x60, 4);
    if (a != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        m = sub_020807f4();
        if (m <= g_arm9_0218EA10[0]) {
            m = g_arm9_0218EA10[0];
        }
        g_arm9_0218EA10[0] = m;
    }
    o->f28 = (s16 *)a;

    a = sub_020c6d68(g_arm9_0218EA0C[0], 0x60, 4);
    if (a != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        m = sub_020807f4();
        if (m <= g_arm9_0218EA10[0]) {
            m = g_arm9_0218EA10[0];
        }
        g_arm9_0218EA10[0] = m;
    }
    o->f2c = (s16 *)a;

    fl = o->flags;
    sl = (fl & 0x10) != 0;
    for (i = 0; i < 0x30; i++) {
        if (o->flags & 1) {
            v = sub_0202e4a0(0xde, 999, 999, o->f30, 0, 1, 0, sl);
        } else {
            v = sub_0202e4f8(0xde, 999, 999, o->f30, 0, 1, 0, sl);
        }
        o->f28[i] = (s16)v;
    }
    o->state = 0x1f4;

    case 0x1f4:
    e = g_arm9_0211C3D0 + o->idx * 0x30;
    for (i = 0; i < 0x30; i++) {
        if (o->flags & 4) {
            buf[0] = e->e4;
            buf[1] = e->e5;
            buf[4] = e->e2;
            buf[5] = e->e3;
        } else {
            buf[0] = e->e2;
            buf[1] = e->e3;
            buf[4] = e->e4;
            buf[5] = e->e5;
        }
        if (o->flags & 4) {
            if (o->flags & 0x20) {
                buf[1] = buf[5];
            }
            if (o->flags & 0x40) {
                buf[0] = buf[4];
            }
        }
        if (o->flags & 2) {
            buf[2] = buf[0];
            buf[3] = buf[1];
        } else {
            buf[2] = buf[4];
            buf[3] = buf[5];
        }
        if (e->e1 < 0) {
            o->f2c[i] = sub_02082090(-e->e1);
        } else {
            o->f2c[i] = e->e1;
        }
        sub_0202bdec(e->e0, buf, &o->f24[i]);
        e++;
        v = o->f28[i];
        ((void (*)(s32, u16, u16))o->f34)(v, buf[0], buf[1]);
    }
    o->state = 0x258;
    return;

    case 0x258:
    n = 0;
    for (i = 0; i < 0x30; i++) {
        v = o->f2c[i];
        if (v > 0) {
            o->f2c[i] = (s16)(v - 1);
        } else if (v != -1) {
            t = sub_0202bee8(&o->f24[i]);
            v = o->f28[i];
            ((void (*)(s32, s16, s16))o->f34)(v, o->f24[i].x, o->f24[i].y);
            if (t == 0) {
                o->f2c[i] = -1;
            }
        } else {
            n++;
        }
    }
    if (n == 0x30) {
        o->state = 0x2710;
    }
    return;
    case 0x2710:
        break;
    }
    return;
}


