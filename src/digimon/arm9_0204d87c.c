/* Merged source file: arm9 0x0204D87C-0x0204E458, 6 functions, with the file's own variable.
 * The task that shows the data screen of one Digimon: windows, backgrounds, texts and icons.
 *   .bss 0x021699E4 */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_d.h"
#include "shared/arm9_lib_e.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_g.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/structs_e.h"
#include "shared/arm9_args.h"

/* The window records that 0204FBDC returns, as far as this file uses them. */
typedef struct WindowRecord {
    u8 pad0[2];
    s8 b2;
    u8 pad3[5];
    u16 h8;
    u8 pada[4];
    s16 he;
    s16 h10;
    u8 pad12[0x1c];
    u8 b2e;
    u8 pad2f[3];
    u8 b32[8];
} WindowRecord;

typedef struct Dw0204D8BCSelf {
    u8 pad0[0x1c];
    s32 state;
    DigimonData *f20;
    s8 f24;
    s8 f25;
    s8 f26;
    u8 f27;
    u16 f28;
    u16 f2a;
    u8 f2c;
    u8 f2d;
    u8 f2e;
    u8 f2f;
    u8 f30;
    s8 f31;
    s8 f32;
} Dw0204D8BCSelf;
typedef struct {
    u8 b0;
    u8 pad1;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    u8 pada[2];
    DigimonData *w_c;
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    u8 pad18[10];
    s16 h22;
    s16 h24;
    s16 h26;
    s16 h28;
    s16 h2a;
    u8 b2c;
} Cfg0204DE68;
typedef struct {
    u8 pad0[2];
    s16 h2;
    s16 h4;
} B0204DE68;

s32 D_021699E4;                         /* id of the task, 0 = none */

void func_arm9_0204D8BC(void);
void func_arm9_0204DE68(u8 a, u8 b, DigimonData *c);
void func_arm9_0204DFE0(u8 a, u8 b, u8 c, DigimonData *d);
void func_arm9_0204E370(void);

/* 0x0204D87C */
void func_arm9_0204D87C(void *x)
{
    Dw0204D8BCSelf *p;
    p = sub_02082320(func_arm9_0204D8BC, 0x109);
    D_021699E4 = sub_020824b8(p);
    p->state = 0;
    p->f20 = x;
}

/* 0x0204D8BC */
void func_arm9_0204D8BC(void)
{
    Dw0204D8BCSelf *self;
    u8 buf[0x18];
    WindowDesc cfg;
    u32 flags;
    s32 state;

    self = sub_0208245c();
    flags = sub_02080abc();
    state = self->state;

    switch (state) {
    case 0:
        sub_0202de40();
        sub_0202de5c();
        sub_0204c19c();
        sub_0204c1b4();
        sub_0202eb88(11);
        sub_0202a610(2);
        sub_021fc63c(0x100, -1);
        sub_02067828();
        sub_0204e82c(1, 2);
        sub_0204e848(1, 2);
        sub_0204edbc(1, -1, 14);
        sub_0204edbc(4, -1, 15);
        sub_0204edbc(5, -1, 15);
        sub_0204edbc(2, -1, 15);
        sub_0204ef08(1, -1, 14);
        sub_0204ef08(4, -1, 15);
        sub_0204ef08(2, -1, 15);
        sub_0204ef08(5, -1, 15);
        self->f24 = sub_0204e8d4(0x62, -1, 0);
        self->f25 = (s8)sub_0204e95c(0x62, -1, 0);
        self->f26 = (s8)sub_0204e95c(0x5e, -1, 3);
        self->state++;
        return;

    case 1:
        sub_0204a3fc(0x59, buf);
        self->f28 = sub_0204b184(buf, 3, 0xffff, 3, 0, 0, 0x20, 0x18, 0, 0);
        self->f2a = sub_0204b20c(buf, 3, 0xffff, 4, 0, 0, 0x20, 0x18, 0, 0);
        self->f31 = sub_0204d180(0x32, 0xe, 6, 1, 0x2710);
        self->f32 = sub_0204d1b0(0x42, 0xe, 6, 1, 0x2710);

        cfg.unk0 =0;
        cfg.unk4 =0;
        cfg.unk8 =8;
        cfg.unkC =self->f24;
        cfg.unk10 =0;
        cfg.unk14 =0;
        cfg.unk18 =0x10;
        cfg.unk1C =0x12;
        cfg.unk20 = 0;
        cfg.unk22 = 0;
        cfg.unk24 = cfg.unk18 * cfg.unk1C;
        cfg.unk26 = 0xffff;
        cfg.unk28 = 0xffff;
        cfg.unk2C = 0;
        self->f2c = sub_0204f510(&cfg);

        cfg.unk0 =0;
        cfg.unk4 =0;
        cfg.unk8 =0;
        cfg.unkC =self->f24;
        cfg.unk10 =0;
        cfg.unk14 =0x34;
        cfg.unk18 =0x20;
        cfg.unk1C =7;
        cfg.unk20 = 0;
        cfg.unk22 = 0;
        cfg.unk24 =0x50;
        cfg.unk26 = 0xffff;
        cfg.unk28 = 0xffff;
        cfg.unk2C = 0;
        self->f2d = sub_0204f510(&cfg);

        cfg.unk0 =1;
        cfg.unk4 =1;
        cfg.unk8 =2;
        cfg.unkC =self->f25;
        cfg.unk10 =0x2f;
        cfg.unk14 =0x14;
        cfg.unk18 =0x11;
        cfg.unk1C =0x12;
        cfg.unk20 = 0;
        cfg.unk22 = 0;
        cfg.unk24 = cfg.unk18 * cfg.unk1C;
        cfg.unk26 = 0xffff;
        cfg.unk28 = 0xffff;
        cfg.unk2C = 0;
        self->f2e = sub_0204f510(&cfg);

        cfg.unk0 =1;
        cfg.unk4 =0;
        cfg.unk8 =0x14;
        cfg.unkC =self->f26;
        cfg.unk10 =0;
        cfg.unk14 =0x14;
        cfg.unk18 =0x20;
        cfg.unk1C =4;
        cfg.unk20 = 0;
        cfg.unk22 = 0;
        cfg.unk24 =0x18;
        cfg.unk26 = 0xffff;
        cfg.unk28 = 0xffff;
        cfg.unk2C = 0;
        self->f2f = sub_0204f510(&cfg);

        cfg.unk0 =5;
        cfg.unk4 =0x13;
        cfg.unk8 =2;
        cfg.unkC =self->f25;
        cfg.unk10 =0;
        cfg.unk14 =0;
        cfg.unk18 =0xe;
        cfg.unk1C =0x11;
        cfg.unk20 = 0;
        cfg.unk22 = 0;
        cfg.unk24 =0x54;
        cfg.unk26 = 0xffff;
        cfg.unk28 = 0xffff;
        cfg.unk2C = 0;
        self->f30 = sub_0204f510(&cfg);

        self->state++;
        return;

    case 2:
        func_arm9_0204DE68(self->f2c, self->f2d, self->f20);
        func_arm9_0204DFE0(self->f2e, self->f2f, self->f30, self->f20);
        sub_0202e000(0, 0, 4);
        sub_0202e088(0, 0, 4);
        self->state++;
        return;

    case 3:
        if (sub_0204cf78(-1) != 0) {
            return;
        }
        if (sub_0204cf8c(-1) == 0) {
            self->state = 500;
        }
        return;

    case 500:
        sub_0204fbdc(self->f2e);
        sub_0204fbdc(self->f2f);
        sub_0204fbdc(self->f30);
        if (!(flags & 2)) {
            if (sub_020801a8(0x10, 0xa8, 0x30, 0x10) == 0) {
                return;
            }
        }
        sub_0204bfa4(3);
        self->state = 10000;
        return;

    case 10000:
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        self->state++;
        return;

    case 10001:
        if (sub_0204cf78(-1) != 0) {
            return;
        }
        if (sub_0204cf8c(-1) != 0) {
            return;
        }
        func_arm9_0204E370();
        sub_0202de40();
        sub_0202de5c();
        return;

    default:
        return;
    }
}

/* 0x0204DE68 */
void func_arm9_0204DE68(u8 a, u8 b, DigimonData *c)
{
    Cfg0204DE68 cfg;
    WindowRecord *p;
    WindowRecord *q;
    B0204DE68 *r;
    u16 id;

    p = sub_0204fbdc(a);
    q = sub_0204fbdc(b);
    q->b2e = sub_0202e4a0(0x1e5, q->he << 3, q->h10 << 3, 0, 0, 0, 0, 0);
    sub_02051724(b, 9, 2, 0x14, 4, sub_0203bfac(6), 0, 2, 0x80);
    cfg.b0 = a;
    cfg.h2 = 1;
    cfg.h4 = 5;
    cfg.h6 = 1;
    cfg.h8 = 1;
    cfg.w_c = c;
    cfg.h10 = 1;
    cfg.h12 = 2;
    cfg.h14 = 3;
    cfg.h16 = 5;
    cfg.h22 = 1;
    cfg.h24 = p->b2;
    cfg.h26 = p->h8;
    cfg.h28 = 2;
    cfg.h2a = 0;
    cfg.b2c = 1;
    sub_02069768(0, &cfg);
    id = sub_020306dc(c->species);
    r = sub_0208020c(id);
    sub_021fc7d0(id, r->h2 + 0xc0, r->h4 + r->h4 / 2 + 0xa0, 0, 0, 0, 0, 0, 0);
    sub_021fec18(0, 3, 0);
    sub_021fd8f4(0, 0x10, 0);
}

/* 0x0204DFE0 */
void func_arm9_0204DFE0(u8 a, u8 b, u8 c, DigimonData *d)
{
    WindowRecord *t1;
    WindowRecord *t2;
    s32 i;
    s32 sum;

    t1 = sub_0204fbdc(a);
    t2 = sub_0204fbdc(b);
    sub_0204fbdc(c);
    sub_0203dbac(0, d->unk78[0], 6);
    sub_0203dbac(1, d->unk78[1], 6);
    sub_0203dbac(2, d->unk78[2], 6);
    sub_0203dbac(3, d->unk78[3], 6);
    sub_0203dbac(4, d->unk78[4], 6);
    sub_0203dbac(5, d->unk78[5], 6);
    sub_0203dbac(6, d->unk78[6], 6);
    sub_0203dbac(7, d->unk78[7], 6);
    sub_02051724(a, 3, 1, 0xd, 0x10, sub_0203bfac(7), 0, 2, 0x88);
    t1->b2e = sub_0202e4f8(0x1fa, t1->he * 8 + 0x90, t1->h10 * 8 + 0x10, 0, 0, 0x80, 2, 0);
    i = 0;
    do {
        t1->b32[i] = sub_0202e4f8(0x93, t1->he + 0x10, t1->h10 * 8 + 0x18 + i * 0x10, 2, 0, 0, 0, i);
        i++;
    } while (i < 8);
    sub_02051724(b, 0x13, 2, 0xc, 2, sub_0203bfac(10), 0, 2, 0x84);
    t2->b2e = sub_0202e4f8(0x16d, t2->he + 0x10, t2->h10 * 8 + 8, 1, 0, 0, 0, 2);
    sum = 0;
    i = 0;
    do {
        sum += d->unk78[i];
        i++;
    } while (i < 9);
    sub_0203dbac(0, sum, 6);
    sub_02051724(c, 3, 3, 9, 2, sub_0203bfac(8), 0, 2, 0x88);
    if (d->level < d->unk52) {
        sub_0203dbac(0, d->unk9C, 6);
        sub_02051724(c, 3, 9, 9, 2, sub_0203bfac(8), 0x12, 2, 0x88);
    } else {
        sub_02051724(c, 6, 9, 6, 2, sub_0202e574(0x10), 0x12, 2, 0x88);
    }
    sub_0203dbac(0, d->unk52, 2);
    sub_02051724(c, 3, 0xf, 9, 2, sub_0203bfac(9), 0x24, 2, 0x88);
}

/* 0x0204E354 */
s32 func_arm9_0204E354(void)
{
    return D_021699E4 != 0;
}

/* 0x0204E370 */
void func_arm9_0204E370(void)
{
    Dw0204D8BCSelf *p = sub_02082478(D_021699E4);

    sub_021fd070(0);
    sub_021fd194();
    sub_02069fc8(0);
    sub_02069dc8(0);
    sub_02067c30();
    sub_0204d430(p->f31);
    sub_0204d444(p->f32);
    sub_0204b934(3, p->f28);
    sub_0204b99c(3, p->f2a);
    sub_0204f99c(p->f2c);
    sub_0204f99c(p->f2d);
    sub_0204f99c(p->f2e);
    sub_0204f99c(p->f2f);
    sub_0204f99c(p->f30);
    sub_0204f4a4(p->f24);
    sub_0204f4a4(p->f25);
    sub_0204f4a4(p->f26);
    sub_0204f208(1);
    sub_0204f208(2);
    sub_0204f208(5);
    sub_0204f25c(1);
    sub_0204f25c(2);
    sub_0204f25c(5);
    sub_020823d8(p);
    D_021699E4 = 0;
}
