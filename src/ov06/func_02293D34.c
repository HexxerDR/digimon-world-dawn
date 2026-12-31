#include "types.h"

typedef struct { u8 pad0[0xe]; s16 w; s16 h; } Rc02293D34;

typedef struct {
    u8 pad0[0x20];
    s32 f20;
    u8 pad24;
    u8 f25;
    s8 f26;
    u8 pad27[2];
    u8 f29;
    s8 f2a;
    u8 pad2b;
    s32 f2c;
    s32 f30;
    s32 f34[8];
    s32 f54;
    s32 f58;
    void *f5c;
    u8 pad60[4];
    u16 f64;
    u8 f66;
    u8 pad67;
    u16 f68;
    s16 f6a;
    s16 f6c;
    u8 pad6e[2];
    s32 f70;
    s16 f74;
    s16 f76;
    s16 f78;
    u8 f7a;
    u8 f7b;
    s32 f7c;
    s16 f80;
    s16 f82;
    u8 f84;
    u8 pad85[7];
    s16 f8c;
    s16 f8e;
} S02293D34;

extern void *sub_02293838(void);
extern Rc02293D34 *sub_0204fbdc(u8);
extern void sub_02050304(u8, s8, s32, s32);
extern void sub_0228cee0(void *);
extern void sub_0204fbf8(u8, s32, s32);
extern void sub_0207c3c8(s32, u16, u16);
extern s32 sub_0208114c(void);
extern s32 sub_0208118c(void);
extern s32 sub_0208119c(void);
extern s32 sub_0202c064(u16, s16, s16);
extern s32 sub_02080abc(void);
extern void sub_0204bfa4(s32);
extern void sub_020823e8(s32);
extern s32 sub_0208117c(void);
extern s32 sub_0228cc28(void);
extern void *sub_02295fb8(s32);
extern s32 sub_020cece0(s32);
extern s32 sub_0228c9f0(s32, s16 *, s16 *);
extern void sub_0228caa0(void);
extern void sub_0229453c(void *, s32, s32, s32);
extern void sub_02294844(S02293D34 *);
extern s8 sub_0203e924(u8);
extern s32 sub_0207aaa8(u16, s32, s32, u16, u16);
extern void sub_0207c078(s32, s32, s32);
extern u8 sub_02294284(s32, s32, s32, s32);
extern u8 sub_02294318(s32, s32, s32);
extern s32 sub_0207d400(void);
extern void sub_0207ad14(s32);
extern void sub_0204fc2c(u8, s32, s32, s32, s32);
extern s32 sub_020502a0(u8, s8);
extern void sub_0207c1e8(s32, s32);
extern void sub_0207c2bc(s32, s32);
extern s32 sub_0204fc64(u8);
extern s32 sub_020ceb60(s32);
extern void sub_0228c8a8(s32, s32, s32);
extern s32 g_02298b58;
extern s8 data_02298954[][4]; /* panel position: hidden x, y, shown x, y */

void func_ov06_02293D34(void)
{
    S02293D34 *o;
    Rc02293D34 *rc;
    s32 cancel;
    s16 px;
    s16 py;
    s32 tx;

    o = sub_02293838();
    cancel = 0;
    rc = sub_0204fbdc(o->f29);
    px = (rc->w + 10) * 8;
    rc = sub_0204fbdc(o->f29);
    py = (rc->h + 7) * 8;
    sub_02050304(o->f29, o->f2a, px, py);

    switch (o->f20) {
    case 0:
        {
            s16 p[2] = { 0, 0 };

            sub_0228cee0(p);
            if (p[1] < 0x30 && o->f26 != 1) {
                sub_0204fbf8(o->f25, 0, 0x13);
                if (o->f30 >= 0) sub_0207c3c8(o->f30, 0x10, 0x20);
                o->f26 = 1;
            } else if (p[1] > 0x90 && o->f26 != 0) {
                sub_0204fbf8(o->f25, 0, 1);
                if (o->f30 >= 0) sub_0207c3c8(o->f30, 0x10, 0xc0);
                o->f26 = 0;
            }
        }
        if (sub_0208114c() != 0) {
            tx = sub_0208118c();
            if (sub_0202c064(o->f30, tx, sub_0208119c())) {
                cancel = 1;
            }
        } else {
            if (sub_02080abc() & 2) {
                cancel = 1;
            }
        }
        if (cancel) {
            sub_0204bfa4(3);
            sub_020823e8(g_02298b58);
            return;
        }
        if (!(sub_02080abc() & 1)) {
            if (sub_0208117c() == 0) return;
        }
        o->f54 = sub_0228cc28();
        if (o->f54 < 0) return;
        if (*(s16 *)((u8 *)sub_02295fb8(o->f34[o->f54]) + 0x72) == 5) {
            sub_0204bfa4(4);
            return;
        }
        o->f58 = sub_020cece0(o->f2c);
        o->f20 = 1;
        return;
    case 1:
        sub_0228c9f0(0, &o->f8c, &o->f8e);
        sub_0228caa0();
        sub_0204fbf8(o->f25, 0, 0x3e7);
        sub_0207c3c8(o->f30, 0x3e7, 0x3e7);
        sub_0229453c(&o->f5c, o->f58, o->f2c, o->f54);
        sub_02294844(o);
        sub_0204fbf8(o->f29, data_02298954[o->f66][0],
                     data_02298954[o->f66][1]);
        if (!(o->f64 & 2)) {
            o->f20 = 3;
            return;
        }
        o->f7a = sub_02294284(o->f76, o->f78, o->f74, 0x28);
        o->f20 = 2;
        return;
    case 2:
        if (o->f7b != 0) {
            if (o->f7b == 1) sub_0204bfa4(0x15);
            o->f7b--;
        }
        if (sub_0203e924(o->f7a) == 1) return;
        o->f20 = 3;
        /* fall through */
    case 3:
        if (o->f64 & 1) {
            o->f70 = sub_0207aaa8(o->f68, o->f6a, o->f6c, 3, 0);
            sub_0207c078(o->f70, 0, 1);
            sub_0204bfa4(*(s16 *)((u8 *)o->f5c + 2));
        }
        if (o->f64 & 4) {
            o->f84 = sub_02294318(o->f7c, o->f80, o->f82);
        }
        sub_0204fc2c(o->f29, data_02298954[o->f66][2],
                     data_02298954[o->f66][3], 2, 2);
        sub_0207c1e8(sub_020502a0(o->f29, o->f2a), 0x10);
        o->f20 = 4;
        return;
    case 4:
        if ((o->f64 & 1) && o->f70 >= 0) {
            if (sub_0207d400() == 0) return;
            sub_0207ad14(o->f70);
            o->f70 = -1;
        }
        if (o->f64 & 4) {
            if (sub_0203e924(o->f84) == 1) return;
        }
        o->f20 = 5;
        return;
    case 5:
        sub_0207c2bc(sub_020502a0(o->f29, o->f2a), 0x10);
        o->f20 = 6;
        return;
    case 6:
        if (sub_0204fc64(o->f29) == 1) return;
        if (!(sub_02080abc() & 3)) {
            if (sub_0208114c() == 0) return;
        }
        sub_0204bfa4(1);
        sub_0204fc2c(o->f29, data_02298954[o->f66][0],
                     data_02298954[o->f66][1], 2, 2);
        o->f20 = 7;
        return;
    case 7:
        if (sub_0204fc64(o->f29) != 1) o->f20 = 8;
        return;
    case 8:
        sub_0228c8a8(sub_020ceb60(o->f2c), o->f8c, o->f8e);
        if (o->f26 == 0) {
            sub_0204fbf8(o->f25, 0, 1);
            sub_0207c3c8(o->f30, 0x10, 0xc0);
        } else {
            sub_0204fbf8(o->f25, 0, 0x13);
            sub_0207c3c8(o->f30, 0x10, 0x20);
        }
        o->f20 = 0;
        return;
    default:
        return;
    }
}
