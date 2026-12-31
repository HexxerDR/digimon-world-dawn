#include "types.h"

typedef struct {
    u8 kind;
    u8 flags;
    s16 x;
    s16 y;
    u16 id;
    s32 p8;
    s32 p0c;
    u8 pad10[2];
    u16 w12;
    u8 pad14[2];
    s16 w16;
    u16 w18;
    u16 f1a;
    u8 pad1c[0x54];
    u8 blk70[0x12];
    s16 w82;
    s16 w84;
} ArmObj;

typedef struct {
    u8 pad0[0xe];
    s16 a0e;
    s16 a10;
    s16 a12;
    s16 a14;
} ArmEnt;

extern u8 g_arm9_0217EA10[];
extern u8 g_arm9_0217ECDC[];

u8 *sub_02032ccc(u16 id);
u16 *sub_0207c338(s32 p);
u16 *sub_0207c2f4(s32 p);
ArmEnt *sub_0204fbdc(u8 kind);
void sub_0204fe74(u8 a, s16 b, s16 c, s32 d, s32 e, s32 f);
void sub_0204ff40(u8 kind);
void sub_0207c250(s32 a, s32 b);
void sub_0207c21c(s32 a, s32 b);
void sub_0207c2bc(s32 a, s32 b);
void sub_0207c284(s32 a, s32 b);
s32 sub_0206ea90(u16 id);
void sub_0207c078(s32 a, u16 b, s32 c);
void sub_0207c034(s32 a, u16 b, s32 c);
s32 sub_0203d528(s16 id);
s32 sub_0203d5d0(s16 id);
void sub_02051724(u8 a, s32 b, s32 c, s32 d, s32 e, void *f, s32 g, s32 h, s32 i);
void sub_02051BC4(u8 *p);
void sub_0201A154(u8 *p, s32 a, s32 b);
u16 *sub_0204a05c(u32 n);
s32 sub_02033724(u8 a, s16 b, s16 c, u16 d, s32 e);
s32 sub_020336b4(u8 a, s16 b, s16 c, u16 d, s32 e);
void sub_020337e8(u32 a, s32 b);
void sub_02033794(u32 a, s32 b);
void sub_0203D86C(u32 a, u32 b, u8 *c, s32 d);

void func_arm9_0206EC1C(void)
{
    u16 *r4;
    u16 *q;
    u16 idv;
    ArmEnt *r5;
    u8 *r6;
    ArmObj *s = (ArmObj *)g_arm9_0217ECDC;

    if ((g_arm9_0217EA10[0x2CD] & 1) == 0) {
        return;
    }

    r6 = sub_02032ccc(s->id);
    if (s->kind == 0xFF) {
        if (s->f1a & 1) {
            q = sub_0207c338(s->p8);
        } else {
            q = sub_0207c2f4(s->p8);
        }
        if (q != 0) {
            q[1] = (u16)((s->x + 1) << 3);
            q[3] = (u16)((s->y + 1) << 3);
        }
        if (s->f1a & 1) {
            q = sub_0207c338(s->p0c);
        } else {
            q = sub_0207c2f4(s->p0c);
        }
        if (q != 0) {
            q[1] = (u16)((s->x + 7) << 3);
            q[3] = (u16)((s->y + 0xE) << 3);
        }
    } else {
        r5 = sub_0204fbdc(s->kind);
        if (s->f1a & 1) {
            q = sub_0207c338(s->p8);
        } else {
            q = sub_0207c2f4(s->p8);
        }
        if (q != 0) {
            q[1] = (u16)((r5->a0e + (s->x + 1)) << 3);
            q[3] = (u16)((r5->a10 + (s->y + 1)) << 3);
        }
        if (s->f1a & 1) {
            q = sub_0207c338(s->p0c);
        } else {
            q = sub_0207c2f4(s->p0c);
        }
        if (q != 0) {
            q[1] = (u16)((r5->a0e + (s->x + 7)) << 3);
            q[3] = (u16)((r5->a10 + (s->y + 0xE)) << 3);
        }
    }

    if ((s->flags & 2) == 0) {
        return;
    }
    s->flags &= ~2;
    sub_0204fe74(s->kind, 0, 0, r5->a12, r5->a14, 0);

    if (r6 == 0) {
        sub_0204ff40(s->kind);
        if (s->f1a & 1) {
            sub_0207c250(s->p8, 0x10);
            sub_0207c250(s->p0c, 0x10);
        } else {
            sub_0207c21c(s->p8, 0x10);
            sub_0207c21c(s->p0c, 0x10);
        }
        return;
    }
    if (s->f1a & 1) {
        sub_0207c2bc(s->p8, 0x10);
        sub_0207c2bc(s->p0c, 0x10);
    } else {
        sub_0207c284(s->p8, 0x10);
        sub_0207c284(s->p0c, 0x10);
    }

    idv = (u16)sub_0206ea90(s->id);
    if (s->f1a & 1) {
        sub_0207c078(s->p8, idv, -1);
    } else {
        sub_0207c034(s->p8, idv, -1);
    }

    sub_02051724(s->kind, s->x + 3, s->y + 1, 9, 2,
                 (void *)sub_0203d528((s16)s->id),
                 s->w16 + 1 + 0x10000, s->w18, (u16)(s->f1a | 0x80));

    sub_02051724(s->kind, s->x + 1, s->y + 4, 0xD, 0xA,
                 (void *)sub_0203d5d0((s16)s->id),
                 s->w16 + 0x13 + 0x10000, s->w18, (u16)(s->f1a | 0x80));

    if (s->w82 != 0 && s->w84 != 0) {
        sub_02051BC4(s->blk70);
        sub_0201A154(s->blk70, 0, 0x28);
    }
    r4 = sub_0204a05c(0x1C);

    if (s->p0c == -1) {
        if (s->f1a & 1) {
            s->p0c = sub_02033724(r6[3],
                                  (s16)((r5->a0e + (s->x + 7)) << 3),
                                  (s16)((r5->a10 + (s->y + 0xE)) << 3),
                                  s->w12, 0xFFFF);
        } else {
            s->p0c = sub_020336b4(r6[3],
                                  (s16)((r5->a0e + (s->x + 7)) << 3),
                                  (s16)((r5->a10 + (s->y + 0xE)) << 3),
                                  s->w12, 0xFFFF);
        }
    } else {
        u8 rank = r6[3];

        if (s->f1a & 1) {
            sub_020337e8(rank, (u16)s->p0c);
        } else {
            sub_02033794(rank, (u16)s->p0c);
        }
    }

    r4[0] = 0x2B;
    r4[1] = 0x35;
    sub_0203D86C(r6[2], 2, (u8 *)r4 + 4, 0);
    r4[4] = 0x1B;
    r4[5] = 0xB;
    r4[6] = 0xFFFF;
    sub_02051724(s->kind, s->x + 1, s->y + 0xE, 0xD, 2, r4,
                 s->w16 + 0x95 + 0x10000, 2, (u16)(s->f1a | 0x80));
}
