#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    s16 st;       /* 0x1c */
    s16 cnt;      /* 0x1e */
    u16 h20;
    s16 h22;
    s16 h24;
    s8 c26;
    s8 c27;
    s8 b28;
    u8 b29;
    s16 h2a;
    s16 h2c;
    s16 h2e;
    s16 h30;
    u8 pad32[2];
    s32 w34;
    s16 s38[22];  /* 0x38 */
    s32 w64[21];  /* 0x64 */
    s32 wb8;
    s32 wbc;
    s32 wc0;
    s32 wc4;
    s16 hc8;
    u8 padca[2];
    s32 wcc;
    s32 wd0;
    s32 wd4;
} ObjAD84;

typedef struct { u32 w[12]; } BlobAD84;
extern BlobAD84 D_02206760;

extern ObjAD84 *sub_0208245c(void);
extern s32 sub_0202de1c(void);
extern void sub_0203d43c(void);
extern s32 sub_0204e95c(s32, s32, s32);
extern void sub_0204ef08(s32, s32, s32);
extern s32 sub_021fbd64(s16 *, s32 *, s32);
extern s32 sub_0204f510(void *);
extern void sub_0205014c(u16, s16, s32, u16, s32, s32, s32, s32, u8, s8);
extern void sub_021fc908(u8, s32, s32, s32, void *, s32, void *);
extern s32 sub_0202a7c4(s32, s32, void (*)(void));
extern void sub_021fc2bc(void);
extern void sub_021fc388(void);
extern void sub_021fc4b8(void);
extern u8 sub_020502a0(u8, s32);
extern void sub_0202ba14(s16, s32, s32);
extern s32 sub_021fac88(void);
extern void sub_0204fbdc(u8);
extern void sub_0202b93c(s32, s32, s32, s32, s32, s32);
extern void sub_021fde30(s32, s32);
extern void sub_02050304(u8, s32, s32, s32);
extern void sub_0202b404(s32);
extern void sub_021fcf20(s32);
extern s32 sub_021fe5f8(s32, s32);
extern s8 *sub_021fa95c(s32);
extern s32 sub_0203d4a0(s16, s16);
extern void sub_0203db84(s16, s32);
extern s32 sub_0203d440(s32);
extern s32 sub_0202d068(u16, s32, s32, s32, s32, s32, s32);
extern void sub_021fa9a8(s32, s32);
extern void sub_0202ea00(s32);
extern void sub_0202ea98(s32);
extern void sub_0204bfa4(s32);
extern void sub_021fab4c(void);
extern void sub_021fce8c(void);

void func_ov00_021FAD84(void)
{
    ObjAD84 *o;
    s32 r;
    s32 a;
    s32 b;
    s32 c;
    s32 i;
    s32 y;
    BlobAD84 loc;

    o = sub_0208245c();
    if (sub_0202de1c() == -1) {
        return;
    }
    if (o->cnt != 0) {
        o->cnt = o->cnt - 1;
        return;
    }
    switch (o->st) {
    case 0:
        o->h2c = 0;
        o->h2e = 0;
        o->h20 = 0;
        sub_0203d43c();
        o->b28 = sub_0204e95c(0x73, -1, o->c26);
        sub_0204ef08(1, -1, o->c26 + 3);
        sub_0204ef08(2, -1, o->c26 + 3);
        sub_0204ef08(0, -1, o->c26 + 4);
        o->w34 = sub_021fbd64(o->s38, o->w64, o->h30);
        o->st = o->st + 1;
        break;
    case 1:
        loc = D_02206760;
        *(u16 *)&loc = 1;
        *(s8 *)((u8 *)&loc + 0xc) = o->b28;
        o->b29 = sub_0204f510(&loc);
        sub_0205014c(0x25c, 999, 999, o->c27, 0, 0xa, 1, 0, o->b29, 1);
        sub_0205014c(0x25c, 999, 999, o->c27, 0, 0xa, 1, 0, o->b29, 2);
        sub_0205014c(0x16f, 999, 999, (u16)(o->c27 + 3), 0, 0xa, 1, 0, o->b29, 3);
        sub_0205014c(0x16e, 999, 999, (u16)(o->c27 + 3), 0, 0xa, 1, 0, o->b29, 4);
        sub_0205014c(0x175, 999, 999, (u16)(o->c27 + 3), 0, 0xa, 1, 0, o->b29, 5);
        sub_0205014c(0x25e, 999, 999, (u16)(o->c27 + 4), 0, 0xa, 1, 0, o->b29, 6);
        sub_0205014c(0x25e, 999, 999, (u16)(o->c27 + 4), 0, 0xa, 1, 0, o->b29, 7);
        sub_0205014c(0x25e, 999, 999, (u16)(o->c27 + 4), 0, 0xa, 1, 0, o->b29, 8);
        sub_0205014c(0x25e, 999, 999, (u16)(o->c27 + 4), 0, 0xa, 1, 0, o->b29, 9);
        sub_0205014c(0x25e, 999, 999, (u16)(o->c27 + 4), 0, 0xa, 1, 0, o->b29, 0xa);
        sub_0205014c(0x25e, 999, 999, (u16)(o->c27 + 4), 0, 0xa, 1, 0, o->b29, 0xb);
        sub_0205014c(0x160, 999, 999, (u16)(o->c27 + 3), 0, 9, 1, 0, o->b29, 0xc);
        sub_0205014c(0x160, 999, 999, (u16)(o->c27 + 3), 0, 9, 1, 2, o->b29, 0xd);
        sub_0205014c(0x25d, 999, 999, (u16)(o->c27 + 5), 0, 0xa, 1, 0, o->b29, 0);
        sub_0205014c(0x15c, 999, 999, (u16)(o->c27 + 6), 0, 0xa, 1, 0, o->b29, 0xe);
        o->st = o->st + 1;
        break;
    case 2:
        sub_021fc908(o->b29, o->h2a, o->h2c, o->h2e, o->s38, o->h30, o->w64);
        o->st = 0x1f4;
        break;
    case 0x1f4:
        break;
    case 0x258:
        o->h22 = -1;
        o->h24 = -1;
        switch (o->h2a) {
        case 0:
            o->wcc = sub_0202a7c4(0, 0, sub_021fc2bc);
            sub_0202ba14(sub_020502a0(o->b29, 4), 8, o->wcc);
            sub_0202ba14(sub_020502a0(o->b29, 5), 8, o->wcc);
            break;
        case 1:
            o->wcc = sub_0202a7c4(1, 2, sub_021fc388);
            sub_0202ba14(sub_020502a0(o->b29, 3), 8, o->wcc);
            sub_0202ba14(sub_020502a0(o->b29, 4), 8, o->wcc);
            sub_0202ba14(sub_020502a0(o->b29, 1), 0, o->wcc);
            if (sub_021fac88() != -1) {
                sub_0202ba14(sub_020502a0(o->b29, 2), 0, o->wcc);
            }
            o->h2e = 0;
            break;
        case 2:
            if (o->w34 > 3) {
                o->h20 |= 1;
            } else {
                o->h20 &= ~1;
            }
            sub_0204fbdc(o->b29);
            r = o->h2c * 0x60 / (o->w34 - 3) + 0x30;
            o->wb8 = r;
            o->wbc = r;
            o->wcc = sub_0202a7c4(9, 3, sub_021fc4b8);
            sub_0202ba14(sub_020502a0(o->b29, 3), 8, o->wcc);
            sub_0202ba14(sub_020502a0(o->b29, 4), 8, o->wcc);
            sub_0202ba14(sub_020502a0(o->b29, 5), 8, o->wcc);
            for (i = 0, y = 0x38; i < 3 && o->s38[o->h2c + i] != -1; i++) {
                sub_0202b93c(8, y, 0xe0, 0x20, 0, o->wcc);
                y += 0x20;
            }
            o->hc8 = 1;
            sub_021fde30(1, o->s38[o->h2c + o->h2e]);
            o->wc0 = 0x10;
            o->wc4 = (o->h2e << 5) + 0x38;
            sub_02050304(o->b29, 0xc, o->wc0, o->wc4);
            sub_02050304(o->b29, 0xd, o->wc0 + 0xd0, o->wc4);
            break;
        }
        o->st = o->st + 1;
        break;
    case 0x259:
        if (o->h24 == -1) {
            break;
        }
        sub_0202b404(o->wcc);
        o->wd4 = 0;
        if (o->h24 == 0x270f) {
            if (o->h2a == 2) {
                sub_021fcf20(1);
                sub_021fde30(0, sub_021fac88());
                o->st = 0x258;
                break;
            }
            o->h22 = o->h24;
            o->st = 0x2bc;
            break;
        }
        switch (o->h2a) {
        case 1:
            switch (o->h24) {
            case 0:
                sub_021fcf20(2);
                o->st = 0x258;
                break;
            case 1:
                sub_021fc908(o->b29, 3, 0, 0, 0, 0, 0);
                o->st = 0x384;
                break;
            }
            sub_02050304(o->b29, 1, 999, 999);
            sub_02050304(o->b29, 2, 999, 999);
            break;
        case 2:
            sub_021fc908(o->b29, 3, 0, 0, 0, 0, 0);
            o->st = 0x320;
            break;
        }
        break;
    case 0x2bc:
        break;
    case 0x320:
        r = sub_021fac88();
        if (r == -1) {
            o->st = 0x32a;
            break;
        }
        if (r == o->s38[o->h24]) {
            o->wd0 = sub_021fe5f8(0x23b2, 0x225);
            o->st = 0x3e8;
            break;
        }
        o->wd0 = sub_021fe5f8(0x23b3, 5);
        o->st = o->st + 1;
        break;
    case 0x321:
        o->wd0 = sub_021fe5f8(0x23b4, 5);
        o->st = o->st + 1;
        break;
    case 0x322:
        r = sub_021fa95c(sub_021fac88())[5];
        if (r == 0 || r == 5) {
            o->wd0 = sub_021fe5f8(0x23c5, 0x225);
            o->st = 0x3e8;
            break;
        }
        sub_0203db84(0, sub_0203d4a0(0x15, sub_021fac88()));
        a = sub_0203d440(0x23aa);
        b = sub_0203d440(0x23ab);
        c = sub_0203d440(0x23ac);
        o->wd0 = sub_0202d068(7, a, b, c, 0xa, 0xf, 7);
        o->st = o->st + 1;
        break;
    case 0x323:
        r = sub_0202de1c();
        if (r != 0) {
            if (r == 1) {
                o->st = 0x3e8;
            }
            break;
        }
        o->wd4 = 1;
        o->st = 0x4b0;
        break;
    case 0x32a:
        a = sub_0203d440(0x23a7);
        b = sub_0203d440(0x23a8);
        c = sub_0203d440(0x23a9);
        o->wd0 = sub_0202d068(7, a, b, c, 0xa, 0xf, 7);
        o->st = o->st + 1;
        break;
    case 0x32b:
        r = sub_0202de1c();
        if (r != 0) {
            if (r == 1) {
                o->st = 0x3e8;
            }
            break;
        }
        o->st = 0x44c;
        break;
    case 0x384:
        r = sub_021fa95c(sub_021fac88())[5];
        if (r == 0 || r == 5) {
            o->wd0 = sub_021fe5f8(0x23c5, 0x225);
            sub_0204bfa4(4);
            o->st = 0x3e8;
            break;
        }
        o->wd0 = sub_021fe5f8(0x23b5, 5);
        o->st = o->st + 1;
        break;
    case 0x385:
        sub_0203db84(0, sub_0203d4a0(0x15, sub_021fac88()));
        a = sub_0203d440(0x23ae);
        b = sub_0203d440(0x23ab);
        c = sub_0203d440(0x23ac);
        o->wd0 = sub_0202d068(7, a, b, c, 0xa, 0xf, 7);
        o->st = o->st + 1;
        break;
    case 0x386:
        r = sub_0202de1c();
        if (r != 0) {
            if (r == 1) {
                o->st = 0x3e8;
            }
            break;
        }
        o->wd4 = 0;
        o->st = 0x4b0;
        break;
    case 0x3e8:
        sub_021fc908(o->b29, o->h2a, o->h2c, o->h2e, o->s38, o->h30, o->w64);
        o->st = 0x258;
        break;
    case 0x44c:
        sub_021fa9a8(o->s38[o->h24], o->w64[o->h24]);
        sub_0202ea00(0xc50);
        sub_0204bfa4(9);
        sub_0203db84(0, sub_0203d4a0(0x15, sub_021fac88()));
        o->wd0 = sub_021fe5f8(o->wd4 != 0 ? 0x23b1 : 0x23af, 0x25);
        o->st = 0x3e8;
        break;
    case 0x4b0:
        a = sub_0203d440(0x23ad);
        b = sub_0203d440(0x23ab);
        c = sub_0203d440(0x23ac);
        o->wd0 = sub_0202d068(7, a, b, c, 0xa, 0xf, 7);
        o->st = o->st + 1;
        break;
    case 0x4b1:
        r = sub_0202de1c();
        if (r != 0) {
            if (r == 1) {
                o->st = 0x3e8;
            }
            break;
        }
        sub_021fab4c();
        sub_0202ea98(0xc50);
        sub_0204bfa4(0x82);
        o->wd0 = sub_021fe5f8(0x23b0, 0x25);
        if (o->wd4 != 0) {
            o->st = 0x44c;
        } else {
            o->st = 0x3e8;
        }
        break;
    case 0x2710:
        sub_021fce8c();
        break;
    }
}
