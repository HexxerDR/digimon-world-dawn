/* Overlay 15, one source file (worked example for .
 * .text 0x022A4CA0-0x022A5740, .rodata 0x022A5740-0x022A5790, .bss 0x022A57A0-0x022A57C0. */
#include "types.h"
#include "shared/arm9_game.h"
#include "shared/arm9_args.h"
#include "shared/overlays.h"

void func_ov15_022A5540(s32 unused, s32 b, void *c);
void func_ov15_022A5638(s32 a, s32 b, void *c);
void func_ov15_022A4D00(void);
void func_ov15_022A4D20(void);
void func_ov15_022A4F5C(void);
void func_ov15_022A54F8(void);
typedef struct Ov15Ctl {
    u8 pad00[0x1c];
    s32 f1c;
    u8 pad20[4];
    s16 f24;
    s16 f26;
    s16 f28;
    s16 f2a;
    u16 h2c;
    u16 h2e;
    u8 pad30[2];
    u8 b32;
    u8 pad33;
    u8 b34;
    u8 b35;
    s8 b36;
    s8 pad37;
    s32 f38;
    s8 b3c;
    s8 pad3d;
    s16 h3e;
    s16 h40;
    s16 h42;
    s16 h44;
} Ov15Ctl;
typedef struct Ov15Ent {
    u8 pad0[2];
    s8 a2;
    s8 a3;
    s8 a4;
    s8 a5;
    s8 a6;
    s8 a7;
    s8 a8;
    s8 a9;
    u8 a10;
    u8 pad0b;
    s16 h0c;
    s16 h0e;
} Ov15Ent;
typedef struct Ov15R {
    u8 pad0[0xe];
    s16 x0e;
    s16 x10;
    s16 x12;
    s16 x14;
} Ov15R;
typedef struct Ov15Pk {
    s16 w24;
    u8 pad26[2];
    s32 w28;
    s32 w2c;
    u8 b30;
    u8 pad31[3];
    s32 w34;
    s32 w38;
    s32 w3c;
    s32 w40;
    u16 h44;
    u16 h46;
    u16 h48;
    u16 h4a;
    u16 h4c;
    u8 pad4e[2];
    s32 w50;
} Ov15Pk;

/* 5 entries of 0x10 bytes (struct Ov15Ent); bytes because three functions index it in bytes. */
const s8 data_022A5740[0x50] = {
    3, 3, 0, 0, 26, 18, 2, 1, 22, 16, 3, 0, -84, 0, 18, 0,
    2, 2, 0, 0, 26, 20, 1, 1, 24, 18, 3, 0, -86, 0, -1, -1,
    3, 3, 0, 0, 26, 18, 2, 1, 22, 16, 3, 0, -84, 0, 19, 0,
    3, 3, 0, 0, 26, 18, 2, 1, 22, 16, 3, 0, -84, 0, 20, 0,
    3, 3, 0, 0, 26, 18, 1, 1, 24, 16, 3, 0, -84, 0, -1, -1,
};
u32 data_022A57A0; /* id of the window task of 022A4F5C, 0 = none */

/* 0x022A4CA0 */
void func_ov15_022A4CA0(u8 a, s16 b) {
    u8 *p = (u8 *)sub_02082320((void *)func_ov15_022A4D20, 0x126);
    *(void **)(p + 0x10) = (void *)func_ov15_022A4D00;
    *(u32 *)(p + 0x1c) = 0;
    *(u32 *)(p + 0x20) = 0;
    *(s16 *)(p + 0x26) = b;
    p[0x24] = a;
    if (a != 0xff) {
        sub_0203e950(a);
    }
    sub_0202ea00(0xc3d);
}

/* 0x022A4D00 */
void func_ov15_022A4D00(void) {
    u8 *p = (u8 *)sub_0208245c();
    sub_0204f25c(2);
    sub_0203ebc4(p[0x24]);
}

/* 0x022A4D20 */
void func_ov15_022A4D20(void) {
    u8 *p;
    s32 v;
    p = (u8 *)sub_0208245c();
    if (*(s32 *)(p + 0x20) > 0) {
        *(s32 *)(p + 0x20) = *(s32 *)(p + 0x20) - 1;
        return;
    }
    v = *(s32 *)(p + 0x1c);
    switch (v) {
    case 0:
        sub_0203e8ec(0xffff800d, *(s16 *)(p + 0x26));
        func_022036C8();
        sub_020664ac();
        sub_0207ac30();
        sub_02061c88();
        sub_02060524();
        func_02200C94();
        *(s32 *)(p + 0x1c) = *(s32 *)(p + 0x1c) + 1;
        return;
    case 1:
        sub_0202de5c();
        sub_0204c158();
        sub_0202eb88(2);
        sub_0204e848(0, 1);
        sub_0204ef08(2, -1, 0xf);
        sub_0204cd00(0, 0x100, 0, 0, 0x20);
        sub_0204cd00(0x900, 0x100, 0, 0, 0x20);
        *(s32 *)(p + 0x1c) = 500;
        return;
    case 500:
        sub_020d3598(1, 0, 0, -1);
        *(s32 *)(p + 0x1c) = *(s32 *)(p + 0x1c) + 1;
        return;
    case 501:
        if (sub_020d3618() == 1) {
            *(s32 *)(p + 0x1c) = 0x2710;
        }
        return;
    case 0x2710:
        sub_020823d8(p);
        return;
    default:
        return;
    }
}

/* 0x022A4EB4 */
void func_ov15_022A4EB4(u8 a, u16 idx, s32 x, s32 y) {
    u8 *p;
    const s8 *e;
    if (data_022A57A0 != 0) {
        return;
    }
    e = data_022A5740 + (idx << 4);
    p = (u8 *)sub_02082320((void *)func_ov15_022A4F5C, 0x107);
    *(void **)(p + 0x10) = (void *)func_ov15_022A54F8;
    data_022A57A0 = sub_020824b8(p);
    if (x == -1) {
        x = e[0];
    }
    if (y == -1) {
        y = e[1];
    }
    *(u32 *)(p + 0x1c) = 0;
    *(u16 *)(p + 0x28) = x;
    *(u16 *)(p + 0x2a) = y;
    *(u16 *)(p + 0x2c) = idx;
    p[0x32] = a;
    if (a != 0xff) {
        sub_0203e950(a);
    }
}

/* 0x022A4F5C */
void func_ov15_022A4F5C(void)
{
    Ov15Ctl *o;
    Ov15Ent *e;
    s32 i;
    Ov15R *r8;
    Ov15Pk pk;
    Rect16 q4;
    u16 *r4;

    o = (Ov15Ctl *)sub_0208245c();
    e = (Ov15Ent *)(data_022A5740 + ((u16)o->h2c << 4));

    switch (o->f1c) {
    case 0:
        sub_0204e848(1, 0);
        sub_0204ef08(2, -1, 0xf);
        o->b34 = sub_0204e95c(e->h0c, -1, 0xe);
        pk.w24 = 3;
        pk.w28 = o->f28;
        pk.w2c = o->f2a - 0x18;
        pk.b30 = o->b34;
        pk.w34 = e->a2;
        pk.w38 = e->a3;
        pk.w3c = e->a4;
        pk.w40 = e->a5;
        pk.h44 = 0;
        pk.h46 = 0;
        pk.h48 = 0xffff;
        pk.h4a = e->a4 * e->a5;
        pk.h4c = 0xffff;
        pk.w50 = 0;
        o->b35 = sub_0204f510(&pk);
        sub_0204fc2c(o->b35, o->f28, o->f2a, 0, 3);
        o->f1c++;
        return;

    case 1:
        if (sub_0204fc64(o->b35) != 0) return;
        sub_0203ebc4(o->b32);
        o->f1c = 0x12c;
        return;

    case 0x1f4:
        r8 = sub_0204fbdc(o->b35);
        q4.x = e->a2;
        q4.y = e->a3;
        q4.w = e->a4;
        q4.h = e->a5;
        sub_0204ff5c(o->b35, o->b34, q4, 0, 0);
        if (e->h0e != -1) {
            sub_0203d354(e->h0e);
            r4 = sub_0203d40c(o->f24);
            sub_0203d3dc();
        } else {
            if (o->f24 < 0x2710) {
                r4 = sub_0203bfac(o->f24);
            } else {
                sub_0203d43c();
                r4 = sub_0203d440((s16)(o->f24 - 0x2710));
                sub_0203d524();
            }
        }
        o->b36 = sub_0203db14(r4);
        sub_02051a04(o->b35, e->a6, e->a7, e->a8, e->a9, r4, 0, 0xe, e->a10, 2, 0);
        if (o->h2e & 5) {
            if (o->h2e & 1) {
                o->h3e = sub_0202e4f8(0x15d, (s16)((r8->x0e + r8->x12 / 2) << 3), (s16)((r8->x10 + r8->x14 - 1) << 3), 0, 0, 0, 0, 1);
                o->h40 = -1;
                o->f38 = sub_0202a7c4(0, o->f26, func_ov15_022A5638);
                sub_0202b93c(r8->x0e << 3, r8->x10 << 3, e->a4 << 3, e->a5 << 3, 0, o->f38);
            }
        } else {
            o->h42 = (s16)((r8->x0e + e->a6) << 3);
            o->h44 = (s16)((o->f26 + (r8->x10 + e->a7)) << 3);
            o->h3e = sub_0202e4f8(0x15f, o->h42, o->h44, 0, 0, 0, 0, 0);
            o->h40 = sub_0202e4f8(0x15f, o->h42 + (r8->x12 << 3) - 14, o->h44, 0, 0, 0, 0, 2);
            o->f38 = sub_0202a7c4(0, o->f26, func_ov15_022A5540);
            for (i = 0; i < o->b36; i++) {
                sub_0202b93c(r8->x0e << 3, (r8->x10 + e->a7 + i * 2) << 3, e->a4 << 3, 0x10, 0, o->f38);
            }
        }
        o->b3c = -1;
        o->f1c = 0x258;
        return;

    case 0x258:
        if (o->b3c == -1) return;
        sub_0203e8ec(0xffff801f, o->b3c);
        sub_0202b404(o->f38);
        if (o->h3e != -1) sub_0207ad14(o->h3e);
        if (o->h40 != -1) sub_0207ad14(o->h40);
        o->f1c = 0x2bc;
        return;

    case 0x12c:
        return;

    case 0x2bc:
        sub_0203ebc4(o->b32);
        o->f1c = 0x12c;
        return;

    case 0x2710:
        sub_0204fc2c(o->b35, o->f28, o->f2a - 0x18, 0, 3);
        o->f1c++;
        return;

    case 0x2711:
        if (sub_0204fc64(o->b35) != 0) return;
        sub_020823d8(o);
        return;

    default:
        return;
    }
}

/* 0x022A54F8 */
void func_ov15_022A54F8(void) {
    u8 *p = (u8 *)sub_0208245c();
    sub_0204f99c(p[0x35]);
    sub_0204f25c(2);
    sub_0204f384(p[0x34]);
    if (p[0x32] != 0xff) {
        sub_0203ebc4(p[0x32]);
    }
    data_022A57A0 = 0;
}

/* 0x022A5540 */
void func_ov15_022A5540(s32 unused, s32 b, void *c) {
    u8 *obj;
    u8 *q;
    const s8 *e;
    u32 t;
    obj = (u8 *)sub_02082478(data_022A57A0);
    q = (u8 *)sub_0204fbdc(obj[0x35]);
    e = data_022A5740 + (*(u16 *)(obj + 0x2c) << 4);
    t = sub_02080abc();
    if ((t & 2) != 0 && (*(u16 *)(obj + 0x2c) & 8) == 0) {
        obj[0x3c] = *(s8 *)(obj + 0x36) - 1;
    } else {
        obj[0x3c] = sub_0202b8b0(c);
    }
    *(s16 *)(obj + 0x42) = *(s16 *)(obj + 0x42) + ((((*(s16 *)(q + 0xe)) + e[6]) * 8 - *(s16 *)(obj + 0x42)) / 2);
    *(s16 *)(obj + 0x44) = *(s16 *)(obj + 0x44) + ((((*(s16 *)(q + 0x10)) + e[7] + b * 2) * 8 - *(s16 *)(obj + 0x44)) / 2);
    sub_0207c3c8(*(s16 *)(obj + 0x3e), *(u16 *)(obj + 0x42), *(u16 *)(obj + 0x44));
    if (*(s16 *)(obj + 0x40) == -1) {
        return;
    }
    sub_0207c3c8(*(s16 *)(obj + 0x40), (u16)(*(s16 *)(obj + 0x42) + (*(s16 *)(q + 0x12) << 3) - 0xe), *(u16 *)(obj + 0x44));
}

/* 0x022A5638 */
void func_ov15_022A5638(s32 a, s32 b, void *c) {
    u8 *p;
    u32 f;
    p = (u8 *)sub_02082478(data_022A57A0);
    f = sub_02080abc();
    if ((f & 2) != 0 && (*(u16 *)(p + 0x2c) & 8) == 0) {
        sub_0204bfa4(3);
        p[0x3c] = 0;
        return;
    }
    p[0x3c] = sub_0202b8b0(c);
}

/* 0x022A5690 */
void func_ov15_022A5690(u8 param_1, u16 param_2) {
    u8 *p;
    if (data_022A57A0 == 0) {
        return;
    }
    p = (u8 *)sub_02082478(data_022A57A0);
    *(u32 *)(p + 0x1c) = 0x2710;
    *(u16 *)(p + 0x30) = param_2;
    p[0x32] = param_1;
    if (param_1 == 0xff) {
        return;
    }
    sub_0203e950(param_1);
}

/* 0x022A56DC */
void func_ov15_022A56DC(u8 a, s32 b, s32 c, s32 d) {
    u8 *p;
    if (data_022A57A0 == 0) {
        return;
    }
    p = (u8 *)sub_02082478(data_022A57A0);
    *(u32 *)(p + 0x1c) = 500;
    *(u16 *)(p + 0x24) = b;
    *(u16 *)(p + 0x26) = c;
    *(u16 *)(p + 0x2e) = d;
    p[0x32] = a;
    if (a != 0xff) {
        sub_0203e950(a);
    }
    if (b == 5) {
        sub_02049a70();
    }
}
