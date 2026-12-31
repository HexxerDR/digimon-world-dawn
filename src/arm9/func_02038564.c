#include "types.h"

typedef struct St02038564 {
    u8 pad0[0x1c];
    s16 state;      /* 0x1c */
    s16 timer;      /* 0x1e */
    s8 a20;         /* 0x20 */
    u8 a21;         /* 0x21 */
    s8 a22;         /* 0x22 */
    u8 a23;         /* 0x23 */
    u16 flags24;    /* 0x24 */
    s8 a26;         /* 0x26 */
    s8 a27;         /* 0x27 */
    u8 a28;         /* 0x28 */
    u8 pad29[3];
    void *a2c;      /* 0x2c */
    u8 a30[0x20];   /* 0x30 */
    s16 sub50;      /* 0x50 */
} St02038564;

typedef struct Ob02038564 {
    u8 p0[0xe];
    s16 x;          /* 0xe */
    s16 y;          /* 0x10 */
    u8 p12[0x1c];
    u8 b2e;
    u8 b2f;
    u8 b30;
    u8 b31;
    u8 b32;
    u8 b33;
} Ob02038564;

typedef struct Desc02038564 {
    s16 f0;
    s32 f4;
    s32 f8;
    s8 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s16 f20;
    s16 f22;
    s16 f24;
    u16 f26;
    u16 f28;
    s32 f2C;
} Desc02038564;

typedef struct Pt02038564 {
    s16 x;
    s16 y;
} Pt02038564;

extern Pt02038564 data_02101058[16];
extern u8 data_02038F5C[];

extern void *sub_0208245c(void);
extern void sub_0203e998(void);
extern void sub_0204e848(s32, s32);
extern s32 sub_0204e95c(s32, s32, s32);
extern s32 sub_0204f510(Desc02038564 *);
extern Ob02038564 *sub_0204fbdc(u8);
extern s32 sub_0202e4f8(s32, s16, s16, u16, s32, s32, s32, s32);
extern void sub_02038db4(u8, s32, u8 *);
extern void sub_02037cb4(s32, s32, s32, s32);
extern void *sub_0202a7c4(s32, s32, void *);
extern void sub_0202b93c(s32, s32, s32, s32, s32, void *);
extern void sub_0202ba14(u8, s32, void *);
extern void sub_0204fc2c(u8, s32, s32, s32, s32);
extern void sub_0204bfa4(s32);
extern s32 sub_0204fc64(u8);
extern void sub_020391c4(u8, u8 *);
extern void sub_0204fbf8(u8, s32, s32);
extern s32 sub_0204d82c(s32);
extern s32 sub_0204d86c(s32);
extern void sub_0201a0e8(s32, s32, s32);
extern void sub_0204c25c(void);
extern void sub_0202b404(void *);
extern void sub_0204f99c(u8);
extern void sub_0204f384(s32);
extern void sub_02038484(void);
extern void sub_02036e40(s32, s32, s32);
extern s32 sub_02037bcc(void);
extern void sub_02039158(void);
extern void sub_0203eb5c(void);

void func_arm9_02038564(void)
{
    St02038564 *st;
    Ob02038564 *ob;
    Desc02038564 d;
    s32 i;
    s32 src;

    st = (St02038564 *)sub_0208245c();
    if (st->timer != 0) {
        st->timer--;
        return;
    }

    switch (st->state) {
    case 0:
        st->a27 = 0;
        st->sub50 = 0;
        if (!(st->flags24 & 2)) {
            sub_0203e998();
            st->timer = 0x20;
        }
        st->state = 0xc8;
        break;
    case 0xc8:
        sub_0204e848(0, 1);
        st->a26 = sub_0204e95c(0xce, -1, st->a21);
        d.f0 = 1;
        d.f4 = 2;
        d.f8 = 4;
        d.fC = st->a26;
        d.f10 = 0;
        d.f14 = 0;
        d.f18 = 0x1c;
        d.f1C = 0x11;
        d.f20 = 0;
        d.f22 = 0;
        d.f24 = 0x20;
        d.f26 = 0xffff;
        d.f28 = 0xffff;
        d.f2C = 0;
        st->a28 = sub_0204f510(&d);
        ob = sub_0204fbdc(st->a28);
        ob->b2e = sub_0202e4f8(0x164, (ob->x << 3) - 4, (ob->y << 3) + 0x34, st->a23, 0, 0, 0, 0);
        ob->b2f = sub_0202e4f8(0x164, (ob->x << 3) + 0xd4, (ob->y << 3) + 0x34, st->a23, 0, 0, 0, 1);
        ob->b30 = sub_0202e4f8(0x1ea, 0, 0, st->a23 + 1, 0, 0x40, 1, 0);
        ob->b31 = sub_0202e4f8(0x254, 0xb8, 0x10, st->a23 + 2, 0, 0x40, 1, 0);
        ob->b32 = sub_0202e4f8(0x16e, 0, 0xc0, st->a23 + 2, 0, 0x40, 1, 0);
        ob->b33 = sub_0202e4f8(0xea, 0x3e7, 0x3e7, st->a23 + 3, 0, 0x40, 1, 0);
        st->state++;
        break;
    case 0xc9:
        sub_02038db4(st->a28, st->a27, st->a30);
        st->state++;
        break;
    case 0xca:
        if (st->flags24 & 1) {
            sub_02037cb4(0, st->a20, st->a22, 0);
        }
        st->state++;
        break;
    case 0xcb:
        ob = sub_0204fbdc(st->a28);
        st->a2c = sub_0202a7c4(2, 0, data_02038F5C);
        for (i = 0; i < 16; i++) {
            sub_0202b93c(data_02101058[i].x + (ob->x << 3), data_02101058[i].y + (ob->y << 3), 0x20, 0x28, 0, st->a2c);
        }
        sub_0202ba14(ob->b2e, 8, st->a2c);
        sub_0202ba14(ob->b2f, 8, st->a2c);
        sub_0202ba14(ob->b31, 8, st->a2c);
        sub_0202ba14(ob->b32, 8, st->a2c);
        st->state = 0x1f4;
        break;
    case 0x1f4:
        switch (st->sub50) {
        case -1:
            sub_0204fc2c(st->a28, 0x20, 4, 3, 0);
            st->a27--;
            if (st->a27 < 0) {
                st->a27 = 3;
            }
            sub_0204bfa4(0xd);
            st->state = 0x258;
            break;
        case -2:
            sub_0204fc2c(st->a28, -0x20, 4, 3, 0);
            st->a27++;
            if (st->a27 > 3) {
                st->a27 = 0;
            }
            sub_0204bfa4(0xd);
            st->state = 0x2bc;
            break;
        case -3:
            sub_0204bfa4(0xe);
            st->state = 0x320;
            break;
        case -4:
            sub_0204bfa4(3);
            st->state = 0x2710;
            break;
        }
        break;
    case 0x258:
        if (sub_0204fc64(st->a28) != 0) {
            return;
        }
        sub_020391c4(st->a28, st->a30);
        sub_0204fbf8(st->a28, -0x20, 0);
        st->state++;
        break;
    case 0x259:
        sub_02038db4(st->a28, st->a27, st->a30);
        src = sub_0204d82c(st->a21 << 4);
        sub_0201a0e8(src, sub_0204d86c((st->a21 + st->a27) << 4), 0x20);
        sub_0204c25c();
        sub_0204fc2c(st->a28, 2, 4, 3, 0);
        st->state++;
        break;
    case 0x25a:
        if (sub_0204fc64(st->a28) != 0) {
            return;
        }
        st->sub50 = 0;
        st->state = 0x1f4;
        break;
    case 0x2bc:
        if (sub_0204fc64(st->a28) != 0) {
            return;
        }
        sub_020391c4(st->a28, st->a30);
        sub_0204fbf8(st->a28, 0x20, 0);
        st->state++;
        break;
    case 0x2bd:
        sub_02038db4(st->a28, st->a27, st->a30);
        src = sub_0204d82c(st->a21 << 4);
        sub_0201a0e8(src, sub_0204d86c((st->a21 + st->a27) << 4), 0x20);
        sub_0204c25c();
        sub_0204fc2c(st->a28, 2, 4, 3, 0);
        st->state++;
        break;
    case 0x2be:
        if (sub_0204fc64(st->a28) != 0) {
            return;
        }
        st->sub50 = 0;
        st->state = 0x1f4;
        break;
    case 0x320:
        sub_020391c4(st->a28, st->a30);
        sub_0202b404(st->a2c);
        sub_0204f99c(st->a28);
        sub_0204f384(st->a26);
        sub_02038484();
        st->state++;
        break;
    case 0x321:
        sub_02036e40((s8)st->a21, (s8)st->a23, 0);
        st->state++;
        break;
    case 0x322:
        if (sub_02037bcc() == 0) {
            st->state = 0x383;
        }
        break;
    case 0x383:
        st->sub50 = 0;
        st->state = 0xc8;
        break;
    case 0x2710:
        sub_02038484();
        sub_02039158();
        if (st->flags24 & 2) {
            return;
        }
        sub_0203eb5c();
        break;
    }
}

