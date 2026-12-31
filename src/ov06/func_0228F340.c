#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    s32 f1c;
    u8 *f20;
    u8 pad24[4];
    s32 f28;
    s32 f2c;
    s32 f30;
    u8 f34;
    u8 pad35[3];
    s32 f38;
    s32 f3c;
    s32 f40;
    s16 f44;
    u8 pad46[2];
    s32 f48;
    s32 f4c;
    s16 f50;
    s16 f52;
    u8 f54;
} Obj0228F340;

extern void *sub_0228f140(void);
extern s32 sub_0228cc28(void);
extern s32 sub_0208113c(void);
extern s32 sub_020cc8e4(s32);
extern s32 sub_0208114c(void);
extern s32 sub_0208118c(void);
extern s32 sub_0208119c(void);
extern s32 sub_0202c064(u16, s16, s16);
extern s32 sub_02080abc(void);
extern s32 sub_0228cc50(s32);
extern s16 sub_02283de0(s32, s32);
extern void sub_0207c1e8(s32, s32);
extern void sub_0202ea98(s32);
extern s32 sub_02030c10(s32);
extern void sub_0204bfa4(u8);
extern void sub_020823e8(s32);
extern s32 g_02298b3c;
extern s32 sub_0203d76c(s32);
extern void sub_0203db84(s16, s32);
extern s32 sub_0203e578(s32);
extern s32 sub_02032aa4(s32);
extern void sub_0203ebf8(u8, s32, s16);
extern s32 sub_0203e924(u8);
extern s32 sub_0203e908(s32);
extern void sub_022845c8(u16, s32, s32, s16);
extern s32 sub_022845ac(void);
extern s32 sub_0202eafc(s16);
extern void sub_020cca80(s32, s32, s32);
extern s32 sub_020ccba0(s32);
extern void sub_0228ccfc(void);
extern void *sub_02062370(s32);
extern void *sub_02032ae4(s32);
extern void sub_02034d00(void);
extern void sub_0228caa0(s32);
extern void sub_0228ce1c(void);
extern void sub_0228cebc(void);
extern s32 sub_02030698(s32);
extern void sub_020cc960(s32, s32, s32);
extern void sub_02285fe4(s32);
extern void sub_0204f25c(s32);
extern s32 sub_020cccd4(s32);
extern void sub_02285fc4(s32);
extern void sub_02058898(s32, s32, s32, void *);
extern s32 sub_020588f8(s32);
extern void sub_02058854(void);
extern void sub_020588d4(s32, s32);
extern void sub_020586dc(void);
extern s32 sub_02058700(void);
extern void sub_0204ef08(s32, s32, s32);
extern void sub_0205ecc8(u16, s32);
extern void sub_0228ce64(void *, void *);
extern void sub_0228cda8(void *, void *, s32);
extern void sub_0228c8a8(s32, s32, s32);
extern void sub_0202e6c8(s32);
extern void sub_0202e678(s32, s32);
extern void sub_0202e5d4(s32, s32);
extern void sub_0202e5f0(s32, s32);
extern void *sub_020cd7fc(s32);
extern s32 sub_0202e610(s32, s32, s32);
extern void sub_0207c2bc(s32, s32);
extern u8 g_021393dc[];
extern u8 g_02135a50[];

void func_ov06_0228F340(void)
{
    Obj0228F340 *o;
    s32 r5;
    s32 r6;
    s32 r7;
    s32 r8;
    s32 rr;
    s32 res;
    u8 *q;
    s32 kind;

    o = (Obj0228F340 *)sub_0228f140();
    r5 = 0;
    r6 = 0;
    r7 = sub_0228cc28();

    switch (o->f1c) {
    case 0:
        if (sub_0208113c() != 0) {
            if (sub_020cc8e4(1) == 1 && sub_0208114c() != 0) {
                r8 = sub_0208118c();
                rr = sub_0208119c();
                res = sub_0202c064((u16)o->f28, (s16)r8, (s16)rr);
                if (res == 1) {
                    r6 = 1;
                } else if (r7 >= 0) {
                    if (r7 == o->f2c) {
                        r5 = 1;
                    }
                }
            }
        } else {
            if (sub_02080abc() & 2) {
                r6 = 1;
            } else if (sub_02080abc() & 1) {
                if (r7 >= 0) {
                    r5 = 1;
                }
            }
        }
        if (r5 == 1) {
            o->f34 = 0xff;
            o->f38 = sub_0228cc50(r7);
            if (o->f38 != -1) {
                o->f3c = *(s32 *)o->f20;
                o->f40 = *(s32 *)(o->f20 + r7 * 4 + 0x50);
                o->f44 = sub_02283de0(o->f40, o->f3c);
                if (o->f28 >= 0) {
                    sub_0207c1e8(o->f28, 0x10);
                }
                sub_0202ea98(0xc4e);
                if (sub_02030c10(o->f40) & 8) {
                    o->f1c = 0xa;
                } else {
                    o->f1c = 0x1e;
                }
                break;
            }
        }
        if (r6 == 1) {
            sub_0204bfa4(3);
            sub_020823e8(g_02298b3c);
        }
        break;

    case 0xa:
        sub_0203db84(r5, sub_0203d76c(o->f40));
        o->f34 = sub_0203e578(0x1f8);
        sub_0203ebf8(o->f34, r5, (s16)sub_02032aa4(o->f40));
        sub_0203ebf8(o->f34, 1, (s16)o->f38);
        o->f1c = 0x14;
        break;

    case 0x14:
        if (sub_0203e924(o->f34) == 1) {
            break;
        }
        if (sub_0203e908(0xffff801d) == 1) {
            o->f1c = 0x2328;
        } else {
            o->f1c = 0x1e;
        }
        break;

    case 0x1e:
        sub_022845c8((u16)o->f38, o->f40, o->f3c, o->f44);
        o->f1c = 0x28;
        break;

    case 0x28:
        if (sub_022845ac() == 1) {
            break;
        }
        if (sub_0202eafc(0xc4e) == 0) {
            o->f1c = 0x2328;
            break;
        }
        if ((sub_02030c10(o->f40) & 0x10) == 0) {
            o->f1c = 0x2328;
            break;
        }
        sub_020cca80(r5, r5, 4);
        o->f1c = 0x32;
        break;

    case 0x32:
        if (sub_020ccba0(r5) == 1) {
            break;
        }
        sub_0228ccfc();
        q = sub_02062370(o->f38);
        o->f50 = *(s16 *)(q + 2);
        o->f52 = *(s16 *)(q + 6);
        o->f48 = *(s32 *)((u8 *)sub_02032ae4(o->f40) + 4);
        sub_02032ae4(o->f40);
        sub_02034d00();
        o->f4c = *(s32 *)((u8 *)sub_02032ae4(o->f40) + 4);
        sub_0228caa0(o->f4c);
        sub_0228ce1c();
        sub_0228cebc();
        o->f1c = 0x64;
        break;

    case 0x64:
        o->f54 = sub_0203e578(0xe9);
        sub_0203ebf8(o->f54, r5, (s16)sub_02030698(o->f48));
        sub_0203ebf8(o->f54, 1, (s16)sub_02030698(o->f4c));
        sub_0203ebf8(o->f54, 2, o->f50);
        sub_0203ebf8(o->f54, 3, o->f52);
        sub_020cc960(r5, r5, 4);
        o->f1c = 0x6e;
        break;

    case 0x6e:
        if (sub_0203e924(o->f54) == 1) {
            break;
        }
        sub_02285fe4(o->f40);
        sub_0204f25c(1);
        sub_0204f25c(2);
        o->f1c = 0x78;
        break;

    case 0x78:
        q = sub_02032ae4(o->f40);
        sub_020588f8(*(s32 *)q);
        sub_02058898(1, 1, 8, q + 8);
        sub_02058854();
        sub_020588d4(8, 3);
        sub_020586dc();
        o->f1c = 0x82;
        break;

    case 0x82:
        if (sub_02058700() == 0) {
            break;
        }
        sub_0204ef08(2, -1, 8);
        sub_0204ef08(1, -1, 9);
        sub_02285fe4(o->f40);
        sub_0205ecc8(0x83, 1);
        sub_0228ce64(o->f20 + 0x30, g_021393dc);
        sub_0228cda8(o->f20 + 0x50, g_02135a50, 1);
        sub_0228c8a8(-1, -1, -1);
        o->f1c = 0x238c;
        break;

    case 0x2328:
        sub_0228ccfc();
        /* fall through */
    case 0x238c:
        switch (o->f44) {
        case 0x3a:
        case 0x3b:
            sub_0202e6c8(0x10);
            break;
        case 0x3d:
        case 0x3e:
        case 0x3f:
            sub_0202e678(o->f3c, 0x20);
            break;
        case 0x40:
        case 0x41:
        case 0x42:
        case 0x43:
        case 0x44:
        case 0x45:
        case 0x46:
        case 0x47:
        case 0x48:
        case 0x49:
            sub_0202e678(o->f3c, 0x40);
            break;
        case 0x22:
            sub_0202e5d4(o->f40, 0x80);
            break;
        case 0x23:
        case 0x24:
        case 0x25:
        case 0x26:
            sub_0202e5d4(o->f40, 0x100);
            break;
        case 0x27:
            sub_0202e5d4(o->f40, 0x200);
            break;
        case 0x4e:
            q = sub_020cd7fc(o->f40);
            if (sub_0202e610(*(s32 *)q, o->f40, 0x20) != 0) {
                *(s32 *)(q + 0x70) = o->f40;
            }
            sub_0202e5f0(o->f40, 0xffff);
            sub_0202e5d4(o->f40, 2);
            break;
        default:
            break;
        }
        if (o->f44 != 0x4e) {
            sub_0202e5d4(o->f40, 1);
        }
        o->f1c = 0x23f0;
        break;

    case 0x23f0:
        sub_0202ea98(0xc4e);
        if (o->f28 >= 0) {
            sub_0207c2bc(o->f28, 0x10);
        }
        o->f1c = 0;
        break;

    default:
        break;
    }

    if (sub_020cccd4(7) == 0 && o->f30 != r7 && sub_0202eafc(0xc4e) == 0) {
        if (r7 == -1) {
            sub_02285fc4(0);
        } else {
            sub_02285fc4(*(s32 *)(o->f20 + r7 * 4 + 0x50));
        }
        o->f30 = r7;
    }
    o->f2c = r7;
}
