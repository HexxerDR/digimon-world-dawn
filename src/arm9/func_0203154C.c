#include "types.h"

typedef struct LineB0 {
    long f0;
    long id[5];
} LineB0;

typedef struct BigSt {
    unsigned long f00;
    unsigned long f04;
    u8 pad08[0x12];
    u8 f1a;
    u8 f1b;
    u8 f1c;
    u8 f1d;
    u8 f1e;
    u8 pad1f[3];
    s16 f22[4];
    u8 pad2a[0x12];
    long f3c;
    long f40;
    s16 f44;
    s16 f46;
    s16 f48;
    s16 f4a;
    s16 f4c;
    s16 f4e;
    s16 f50;
    s16 f52;
    u16 f54[7];
    u16 f62[7];
    u8 pad70[2];
    s16 f72;
    u8 pad74[2];
    s16 f76;
    u8 pad78[0x24];
    unsigned long f9c;
    u8 pad_a0[0x10];
    LineB0 fb0;
    u8 padc8[0x40];
    s16 f108[8];
    u8 tail[0x4c];
} BigSt;

typedef struct BigTblEnt {
    s16 e[6];
} BigTblEnt;

long sub_02030714(long);
long sub_020307FC(long);
u8 *sub_02032BA4(long);
void *sub_0204A05C(unsigned long);
void sub_0201A0E8(long, long, long);
u8 sub_02030918(long);
long sub_02055810(u8 *, s16);

extern const s8 g_arm9_020EF194[][5];
extern const BigTblEnt g_arm9_020EF204[];

/* the larger of the old and the new form's value, raised by the bonus */
static inline long RaiseLarger(const long next, const long old, const long bonus)
{
    if (old < next) {
        return next + bonus;
    }
    return old + bonus;
}

long func_arm9_0203154C(BigSt *ctx, long sbv, s16 *out)
{
    u8 *r4p;
    BigSt *r5;
    LineB0 *line;
    const BigTblEnt *ent;
    u8 a6;
    u8 a7;
    long s0;
    long fpv;
    long tv;
    long q;
    long v;
    long i;
    long idx;

    *out = -1;
    if (sbv < 0x41 || sbv >= 0x1f5) {
        return 0;
    }

    line = &ctx->fb0;
    a7 = (u8)sub_02030714(ctx->f04);
    a6 = (u8)sub_02030714(sbv);
    s0 = sub_020307FC(a7);
    fpv = sub_020307FC(a6);

    idx = -1;
    switch (a6) {
    case 0:
        idx = 0;
        break;
    case 1:
        idx = 1;
        break;
    case 2:
        idx = 2;
        break;
    case 3:
    case 5:
        idx = 3;
        break;
    case 4:
        return 0;
    default:
        break;
    }
    if (idx == -1) {
        return 0;
    }

    line->id[idx] = sbv;
    for (idx++; idx < 5; idx++) {
        line->id[idx] = -1;
    }

    r4p = sub_02032BA4(sbv);
    r5 = (BigSt *)sub_0204A05C(0x164);
    sub_0201A0E8((long)r5, (long)ctx, 0x164);
    r5->f04 = sbv;
    r5->f1a = r4p[3];
    r5->f1b = r4p[0x3c];
    r5->f1c = r4p[0x2d];
    r5->f1d = sub_02030918(r4p[0x27]);
    r5->f1e = (u8)sub_02030714(sbv);
    r5->f22[0] = r4p[0x28];
    r5->f22[1] = r4p[0x29];
    r5->f22[2] = r4p[0x2a];
    r5->f22[3] = r4p[0x2b];
    for (i = 0; i < 4; i++) {
        if (r5->f22[i] == 0xff) {
            r5->f22[i] = -1;
        }
    }
    *out = r4p[0x28];
    r5->f54[0] = ctx->f54[0];
    r5->f54[1] = ctx->f54[1];
    r5->f54[2] = ctx->f54[2];
    r5->f54[3] = ctx->f54[3];
    r5->f54[4] = 0xffff;
    r5->f54[5] = 0xffff;
    r5->f54[6] = 0xffff;
    r5->f62[0] = 0xffff;
    r5->f62[1] = 0xffff;
    r5->f62[2] = 0xffff;
    r5->f62[3] = 0xffff;
    r5->f62[4] = 0xffff;
    r5->f62[5] = 0xffff;
    r5->f62[6] = 0xffff;
    r5->f108[0] = ((s16 *)(r4p + 0x16))[0];
    r5->f108[1] = ((s16 *)(r4p + 0x16))[1];
    r5->f108[2] = ((s16 *)(r4p + 0x16))[2];
    r5->f108[3] = ((s16 *)(r4p + 0x16))[3];
    r5->f108[4] = ((s16 *)(r4p + 0x16))[4];
    r5->f108[5] = ((s16 *)(r4p + 0x16))[5];
    r5->f108[6] = ((s16 *)(r4p + 0x16))[6];
    r5->f108[7] = ((s16 *)(r4p + 0x16))[7];
    r5->f3c = *(long *)(r4p + 4);
    r5->f40 = *(long *)(r4p + 4);
    r5->f44 = ((s16 *)(r4p + 8))[0];
    r5->f46 = ((s16 *)(r4p + 8))[0];
    r5->f48 = ((s16 *)(r4p + 8))[1];
    r5->f4a = ((s16 *)(r4p + 8))[2];
    r5->f4c = ((s16 *)(r4p + 8))[3];
    r5->f4e = ((s16 *)(r4p + 8))[4];
    r5->f50 = ((s16 *)(r4p + 8))[5];
    r5->f52 = (s8)r4p[0x14];
    r5->f72 = 0;
    r5->f76 = (s8)r4p[2];

    ent = &g_arm9_020EF204[r5->f1c];

    tv = g_arm9_020EF194[sub_020307FC(a7)][sub_020307FC(a6)];

    q = ((ent->e[0] - (s0 - fpv - 1) * 10) * ctx->f48) / 100;
    if (q < 1) {
        q = 1;
    } else if (q > 0x3e7) {
        q = 0x3e7;
    }
    r5->f48 = q;

    q = ((ent->e[1] - (s0 - fpv - 1) * 10) * ctx->f4a) / 100;
    if (q < 1) {
        q = 1;
    } else if (q > 0x3e7) {
        q = 0x3e7;
    }
    r5->f4a = q;

    q = ((ent->e[2] - (s0 - fpv - 1) * 10) * ctx->f4c) / 100;
    if (q < 1) {
        q = 1;
    } else if (q > 0x3e7) {
        q = 0x3e7;
    }
    r5->f4c = q;

    q = ((ent->e[3] - (s0 - fpv - 1) * 10) * ctx->f4e) / 100;
    if (q < 1) {
        q = 1;
    } else if (q > 0x3e7) {
        q = 0x3e7;
    }
    r5->f4e = q;

    q = ((ent->e[4] - (s0 - fpv - 1) * 10) * ctx->f40) / 100;
    if (q < 1) {
        q = 1;
    } else if (q > 0x270f) {
        q = 0x270f;
    }
    r5->f40 = (long)(s16)q;
    r5->f3c = (long)(s16)q;

    q = ((ent->e[5] - (s0 - fpv - 1) * 10) * ctx->f46) / 100;
    if (q < 1) {
        q = 1;
    } else if (q > 0x270f) {
        q = 0x270f;
    }
    r5->f46 = q;
    r5->f44 = r5->f46;

    r5->f52 = RaiseLarger(r5->f52, ctx->f52, tv);
    v = r5->f52;
    if (v < 1) {
        r5->f52 = 1;
    } else if (v > 0x63) {
        r5->f52 = 0x63;
    }

    r5->f9c = sub_02055810((u8 *)r5, r5->f76);
    sub_0201A0E8((long)ctx, (long)r5, 0x164);
    return 0;
}
