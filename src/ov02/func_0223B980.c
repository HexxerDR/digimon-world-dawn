#include "types.h"

/* Battle action script builder: turns the resolved action at battle+0x3EC6 into a u16 command
   list at battle+0x43FE (read by the interpreter 0x0223DDC4). */

typedef struct Hit0223B980 {
    s8 slot;        /* 0x00: -1 = none */
    u8 kind;        /* 0x01 */
    s16 v2;         /* 0x02 */
    s16 v4;         /* 0x04 */
    u8 b6;          /* 0x06 */
    u8 b7;
    u8 b8[2];
    u8 bA;          /* 0x0A */
    u8 bB;          /* 0x0B */
    u8 bC[2];
    s16 vE;         /* 0x0E */
    s16 v10;        /* 0x10 */
    u8 b12[2];
} Hit0223B980;      /* size 0x14 */

typedef struct Act0223B980 {
    s8 actor;       /* 0x00 */
    u8 unk1;
    u16 move;       /* 0x02 */
    u8 mask[5];     /* 0x04 */
    u8 unk9;
    s16 a[5];       /* 0x0A */
    s16 b[5];       /* 0x14 */
    s16 c[5];       /* 0x1E */
    s8 d[5][6];     /* 0x28 */
    Hit0223B980 hits[5][12]; /* 0x46 */
} Act0223B980;

typedef struct Fighter0223B980 {
    s8 slot;        /* 0x00 */
    u8 posMask;     /* 0x01 */
    u8 unk2[2];
    long uid;        /* 0x04 */
    long species;    /* 0x08 */
    u8 unkC[8];
    long hp;         /* 0x14 */
    long unk18;
    long mp;         /* 0x1C */
    u8 unk20[0x40];
    u8 b60;         /* 0x60 */
    u8 b61;         /* 0x61 */
    s16 h62;        /* 0x62 */
    u8 unk64[0x6C];
    long unkD0;      /* 0xD0 */
    u8 unkD4[4];
} Fighter0223B980;  /* size 0xD8 */

typedef struct Battle0223B980 {
    u8 unk0[0x2C70];
    Fighter0223B980 fighters[12];   /* 0x2C70 */
    u8 unk3690[0x3EC6 - 0x3690];
    Act0223B980 act;                /* 0x3EC6 */
    u8 unk42E0[0x43FE - (0x3EC6 + sizeof(Act0223B980))];
    s16 script[0x1E0];              /* 0x43FE */
    u8 unk47BE[0x5755 - (0x43FE + 0x3C0)];
    u8 unk5755;                     /* 0x5755 */
    u8 unk5756[0x6869 - 0x5756];
    u8 unk6869;                     /* 0x6869 */
    u8 unk686A[0x6C94 - 0x686A];
    s8 unk6C94;                     /* 0x6C94 */
    s8 unk6C95;                     /* 0x6C95 */
} Battle0223B980;

typedef struct Info0223B980 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Info0223B980;

typedef struct Move0223B980 {
    u8 unk0[8];
    u16 unk8;
} Move0223B980;

extern Battle0223B980 *g_Battle;

long func_02055D18(long species);
void func_021FE990(u16 pos, s16 *x, s16 *y);
void func_021FE848(u16 pos, s16 *x, s16 *y);
long func_02028D40(long a, long b);
Move0223B980 *func_02032D88(u16 id);
Info0223B980 *func_02059750(long slot);
void func_02033C64(long v);
BOOL func_ov02_02241980(long mode);

void func_ov02_0223B980(void) {
    long i;
    u8 side;
    u8 hflag;
    u8 last44;
    u8 flags;
    u8 st3C;
    s16 cnt38;
    u16 val34;
    u8 kill30;
    u8 wait2C;
    s16 aAbs;
    u8 dead24;
    Hit0223B980 *row;
    u8 pos;
    long sum4;
    long sum0;
    s16 x74;
    s16 y72;
    s16 x70;
    s16 y6E;
    s16 x6C;
    Act0223B980 *act;
    Info0223B980 *info;
    Battle0223B980 *b;
    long j;
    long m;
    long n;
    u8 any;
    u8 any2; /* fo158 */
    long found;
    long fnd; /* fo158 */
    Hit0223B980 *qr;
    Hit0223B980 *q;
    s16 t;
    long hh;
    u16 id;
    long st;
    Hit0223B980 *e;
    s16 v;
    s16 *p;
    Fighter0223B980 *f;
    Fighter0223B980 *f2; /* fo158 */
    u8 msk; /* fo158 */

    aAbs = dead24 = 0;
    b = g_Battle;
    b->unk6C94 = b->act.actor;
    p = b->script;
    wait2C = sum4 = dead24;
    act = &b->act;
    sum0 = dead24;
    side = act->actor > 5 ? 1 : 0;
    flags = 0;
    g_Battle->unk6C95 = flags - 1;
    cnt38 = flags;
    *p++ = flags;
    if (side == 0) {
        *p++ = flags;
    } else {
        *p++ = 1;
    }
    if (act->move < 0xFFF7) {
        if (side == 1) {
            *p++ = 2;
            *p++ = 0x47;
            *p++ = act->move;
            *p++ = 0x42;
            *p++ = 0xA;
        }
        for (i = 0, row = act->hits[0]; i < 5; row += 12, i++) {
            if (act->mask[i] == 0) {
                break;
            }
            if (flags != 0) {
                *p++ = 0xD;
                if ((flags & 1) && (flags & 2)) {
                    *p++ = 5;
                } else if (flags & 1) {
                    *p++ = 0;
                } else {
                    *p++ = 4;
                }
                *p++ = 0x42;
                *p++ = 0xA;
                flags = 0;
            }
            if (g_Battle->unk6C95 == -1) {
                if (act->mask[i] & 0x40) {
                    hflag = 0;
                } else {
                    hflag = 1;
                }
                if (!(flags & 1)) {
                    if (side == 0 && hflag == 0) {
                        flags |= 1;
                    } else if (side == 1 && hflag == 1) {
                        *p++ = 0xC;
                        *p++ = 0;
                        flags |= 1;
                    }
                }
                found = 0;
                if (side == 0 && hflag == 1) {
                    if (g_Battle->unk5755 == 1) {
                        for (m = 6, f = &g_Battle->fighters[6]; m <= 11; f++, m++) {
                            if (f->slot != -1 && func_02055D18(f->uid) == f->uid) {
                                for (msk = f->posMask, j = 0; j < 5; j++) { /* fo158 */
                                    if (msk & (0x10 >> j)) {
                                        pos = j;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                    any = 0;
                    y72 = 0;
                    x74 = 0;
                    for (j = 0; j < 5; j++) {
                        if (act->mask[i] & (0x10 >> j)) {
                            func_021FE990(j, &x70, &y6E);
                            if (g_Battle->unk5755 == 1) {
                                func_021FE990(pos, &x6C, &y6E);
                            }
                            x74 += x70;
                            y72 += y6E;
                            any++;
                        }
                    }
                    x74 = func_02028D40(x74, any);
                    y72 = func_02028D40(y72, any);
                    found = 1;
                } else if (side == 1) {
                    b = g_Battle;
                    f = &b->fighters[6];
                    if (b->unk5755 == 1) {
                        for (m = 6; m <= 11; f++, m++) {
                            if (f->slot != -1 && func_02055D18(f->uid) == f->uid) {
                                for (msk = f->posMask, j = 0; j < 5; j++) { /* fo158 */
                                    if (msk & (0x10 >> j)) {
                                        func_021FE848(j, &x74, &y72);
                                        break;
                                    }
                                }
                                break;
                            }
                        }
                    } else {
                        for (m = 6; m <= 11; f++, m++) {
                            if (f->slot != -1 && f->slot == act->actor) {
                                for (msk = f->posMask, j = 0; j < 5; j++) { /* fo158 */
                                    if (msk & (0x10 >> j)) {
                                        func_021FE848(j, &x74, &y72);
                                        break;
                                    }
                                }
                                break;
                            }
                        }
                    }
                    found = 1;
                }
                if (found == 1) {
                    *p++ = 9;
                    *p++ = x74;
                    *p++ = y72;
                    *p++ = 0xA;
                    *p++ = 0x42;
                    *p++ = 0xA;
                }
                if (side == 1) {
                    *p++ = 8;
                    *p++ = act->actor;
                    *p++ = 1;
                    *p++ = 1;
                    *p++ = 0x42;
                    *p++ = 0xC;
                }
                *p++ = 3;
                st = act->mask[i] & 0x1F;
                if (act->move & 0x8000) {
                    id = func_02032D88(act->move & ~0x8000)->unk8 * 2;
                } else {
                    id = act->move * 2;
                }
                if ((side == 0 && hflag == 0) || (side == 1 && hflag == 1)) {
                    id++;
                }
                *p++ = act->actor;
                *p++ = st;
                *p++ = hflag;
                *p++ = id;
                if (!(act->move & 0x8000) && i == 0) {
                    f = &g_Battle->fighters[act->actor];
                    info = func_02059750(act->actor);
                    if (row->vE != 0) {
                        *p++ = 0x46;
                        *p++ = act->actor;
                        *p++ = 0;
                        *p++ = -(row->v4 < 0 ? -row->v4 : row->v4);
                        *p++ = 0x80;
                        *p++ = 0xE;
                        *p++ = act->actor;
                        *p++ = 0;
                    } else {
                        *p++ = 0x46;
                        *p++ = act->actor;
                        *p++ = 0;
                        *p++ = -(info->unk8 - f->mp);
                        *p++ = 0x80;
                        *p++ = 0x10;
                        *p++ = act->actor;
                        *p++ = 1;
                        *p++ = -(info->unk8 - f->mp);
                    }
                }
                *p++ = 0x44;
                if (((side == 0 && hflag == 1) || (side == 1 && hflag == 0)) && !(flags & 2)) {
                    *p++ = 0xC;
                    *p++ = 4;
                    flags |= 2;
                }
                *p++ = 0x42;
                *p++ = 8;
            }
                any2 = 0;
                if (hflag == 1) {
                    for (m = 0, e = row; m < 12; e++, m++) {
                        if (e->slot != -1 && (e->kind == 0 || e->kind == 1 || e->kind == 5)) {
                            if (e->slot >= 6) {
                                *p++ = 8;
                                *p++ = e->slot;
                                *p++ = 2;
                                *p++ = 1;
                            }
                            *p++ = 4;
                            *p++ = 0x12;
                            *p++ = 6;
                            *p++ = e->slot;
                            *p++ = 7;
                            *p++ = e->slot;
                            *p++ = 0x1F;
                            *p++ = 0x1F;
                            *p++ = 0x1F;
                            if (e->kind == 1) {
                                *p++ = 5;
                                *p++ = e->slot;
                                *p++ = 0x2711;
                            }
                            any2 = 1;
                            if (g_Battle->unk5755 == 1 && e->slot >= 6) {
                                break;
                            }
                        }
                    }
                    if (any2 == 1) {
                        *p++ = 0x42;
                        *p++ = 0x1E;
                    }
                }
                any = 0;
                st3C = any; /* fo158 */
                last44 = any;
                kill30 = any;
                for (j = any, e = row; j < 12; e++, j++) {
                    if (e->slot == -1) {
                        continue;
                    }
                    v = 0;
                    switch (e->kind) {
                    case 0:
                    case 1:
                        v = e->v2 < 0 ? -e->v2 : e->v2;
                        if (e->slot >= 6 && g_Battle->unk5755 == 1) {
                            sum4 = (s16)(sum4 + (v >= 0 ? v : -v));
                        } else {
                            *p++ = 0x46;
                            *p++ = e->slot;
                            *p++ = -(v >= 0 ? v : -v);
                            *p++ = 0;
                            *p++ = 0x80;
                        }
                        if (last44 == 0) {
                            /* fo158: g_Battle direct (CSE temp) */
                            f = &g_Battle->fighters[e->slot];
                            if (e->slot >= 6 && g_Battle->unk5755 == 1) {
                                for (f = &g_Battle->fighters[6], m = 6; m <= 11; f++, m++) {
                                    if (f->slot != -1 && func_02055D18(f->species) == f->species) {
                                        break;
                                    }
                                }
                            }
                            if (e->v2 < 0 && f->hp == 0) {
                                fnd = 0;
                                m = i + 1; /* fo158: guard before the qr init */
                                if (m < 5) {
                                    qr = act->hits[m];
                                    do {
                                        for (n = 0, q = qr; n < 12; q++, n++) {
                                            if (e->slot >= 6 && g_Battle->unk5755 == 1) {
                                                if (q->v2 < 0 && q->slot >= 6) {
                                                    fnd = 1;
                                                    break;
                                                }
                                            } else {
                                                if (q->v2 < 0 && q->slot == e->slot) {
                                                    fnd = 1;
                                                    break;
                                                }
                                            }
                                        }
                                        if (fnd == 1) {
                                            break;
                                        }
                                        qr += 12;
                                        m++;
                                    } while (m < 5);
                                }
                                if (fnd == 0) {
                                    last44 = 1;
                                }
                            }
                        }
                        if (e->slot >= 6 && e->v2 < 0) {
                            func_02033C64(v);
                        }
                        break;
                    case 3:
                        if (e->v4 != 0 && e->v2 != 0) {
                            v = -(e->v4 + 1);
                            t = -(e->v2 + 1);
                            *p++ = 0x46;
                            *p++ = e->slot;
                            *p++ = (t < 0 ? -t : t) - 1;
                            *p++ = (v >= 0 ? v : -v) - 1;
                            *p++ = 0x80;
                            cnt38++;
                        } else if (e->v4 != 0) {
                            v = -(e->v4 + 1);
                            if (e->vE != 0) {
                                *p++ = 0x46;
                                *p++ = e->slot;
                                *p++ = 0;
                                *p++ = e->vE < 0 ? -e->vE : e->vE;
                                *p++ = 0x80;
                            } else {
                                *p++ = 0x46;
                                *p++ = e->slot;
                                *p++ = 0;
                                *p++ = (v >= 0 ? v : -v) - 1;
                                *p++ = 0x80;
                            }
                        } else if (e->v2 != 0) {
                            v = -(e->v2 + 1);
                            *p++ = 0x46;
                            *p++ = e->slot;
                            *p++ = (v >= 0 ? v : -v) - 1;
                            *p++ = 0;
                            *p++ = 0x80;
                            info = func_02059750(e->slot);
                            if (e->v2 > 0 && info->unk2 == 0) {
                                *p++ = 0x46;
                                *p++ = e->slot;
                                *p++ = 0;
                                *p++ = 0;
                                *p++ = 0xFF;
                                if (st3C == 0) {
                                    st3C = 1;
                                }
                                if (e->slot >= 6) {
                                    *p++ = 0xB;
                                    *p++ = e->slot;
                                }
                            }
                        }
                        if (e->bA != 0xFF) {
                            *p++ = 0x46;
                            *p++ = e->slot;
                            *p++ = 0;
                            *p++ = 0;
                            *p++ = 0xFF;
                        }
                        break;
                    case 5:
                        if (e->b6 != 0xFF && e->b6 != 5) {
                            v = e->b6 + 0x2730;
                            if (e->b6 == 2) {
                                *p++ = 0x46;
                                *p++ = e->slot;
                                *p++ = -9999;
                                *p++ = 0;
                                *p++ = e->b6;
                            } else {
                                *p++ = 0x46;
                                *p++ = e->slot;
                                *p++ = 0;
                                *p++ = 0;
                                *p++ = e->b6;
                            }
                        } else if (e->bB != 0xFF) {
                            v = e->bB + 0x2715;
                            if (e->bB == 6 || e->bB == 7) {
                                st3C = 1;
                            }
                        }
                        break;
                    case 2:
                    case 4:
                    case 6:
                        v = 10000;
                        break;
                    }
                    if (cnt38 == 0 && v != 0) {
                        if (e->v10 != 0) {
                            *p++ = 5;
                            *p++ = e->slot;
                            *p++ = -(e->v10 < 0 ? -e->v10 : e->v10);
                            *p++ = 0x46;
                            *p++ = e->slot;
                            *p++ = 0;
                            *p++ = -(e->v10 < 0 ? -e->v10 : e->v10);
                            *p++ = 0x80;
                        } else if (e->vE != 0) {
                            *p++ = 5;
                            *p++ = e->slot;
                            *p++ = e->vE < 0 ? -e->vE : e->vE;
                            e->v4 = e->vE < 0 ? -e->vE : e->vE;
                        } else {
                            *p++ = 5;
                            *p++ = e->slot;
                            *p++ = v;
                        }
                    }
                    if ((e->b6 != 0xFF && e->b6 != 5) || e->bA != 0xFF || e->v4 != 0 || e->v2 != 0) {
                        if (e->slot < 6 || g_Battle->unk5755 != 1) {
                            *p++ = 0xE;
                            *p++ = e->slot;
                            *p++ = 0;
                        }
                    }
                    if (v > 0x2712) {
                        any = 1;
                    }
                    if (last44 == 1) {
                        if (e->slot != -1 && e->slot >= 6) {
                            b = g_Battle;
                            f = &b->fighters[e->slot];
                            if (b->unk5755 == 1) {
                                for (f = &b->fighters[6], m = 0; m <= 11; f++, m++) {
                                    if (f->slot != -1 && func_02055D18(f->species) == f->species) {
                                        break;
                                    }
                                }
                            }
                        }
                        if (e->slot >= 6) {
                            if (e->v2 < 0) {
                                f->unkD0 += e->v2;
                                if (f->unkD0 < 0) {
                                    f->unkD0 = 0;
                                }
                            }
                            if (f->hp == 0 && e->v2 < 0 && f->unkD0 == 0) {
                                *p++ = 0xA;
                                *p++ = e->slot;
                                kill30 = 1;
                            }
                        } else {
                            if (e->v2 < 0) {
                                f->unkD0 += e->v2;
                                if (f->unkD0 < 0) {
                                    f->unkD0 = 0;
                                }
                            }
                            if (f->hp == 0 && e->v2 < 0 && f->unkD0 == 0) {
                                kill30 = 1;
                            }
                        }
                        last44 = 0;
                    }
                }
                if (sum4 != 0) {
                    *p++ = 0x46;
                    *p++ = 6;
                    sum4 = sum4 >= 0 ? sum4 : -sum4;
                    *p++ = -sum4;
                    sum4 = 0;
                    *p++ = 0;
                    *p++ = 0x80;
                    *p++ = 0xE;
                    *p++ = 6;
                    *p++ = sum4;
                }
                if (kill30 != 0) {
                    *p++ = 0x42;
                    *p++ = 0x78;
                    wait2C = 1;
                    last44 = 0;
                }
                if (st3C == 1) {
                    *p++ = 0x14;
                    *p++ = 0x42;
                    *p++ = 0x78;
                }
                *p++ = 0x42;
                if (any == 0) {
                    *p++ = 0x1E;
                } else {
                    *p++ = 0x3C;
                }
                if (act->a[i] > 0 || act->b[i] > 0) {
                    if (act->actor <= 5 && !(flags & 1)) {
                        *p++ = 0xC;
                        *p++ = 0;
                        flags |= 1;
                        *p++ = 0x42;
                        *p++ = 8;
                    } else if (act->actor >= 6 && !(flags & 2)) {
                        *p++ = 0xC;
                        *p++ = 4;
                        flags |= 2;
                        *p++ = 0x42;
                        *p++ = 8;
                    }
                    *p++ = 5;
                    *p++ = act->actor;
                    *p++ = 0x2713;
                    *p++ = 0x42;
                    *p++ = 0x3C;
                    *p++ = 5;
                    *p++ = act->actor;
                    if (act->a[i] > 0) {
                        if (act->a[i] >= 0x270E) {
                            act->a[i] = 0x270F;
                        }
                        *p++ = -(act->a[i] + 1);
                        *p++ = 0x11;
                        *p++ = act->actor;
                        *p++ = act->a[i];
                        *p++ = 0x46;
                        *p++ = act->actor;
                        *p++ = act->a[i] < 0 ? -act->a[i] : act->a[i];
                        *p++ = 0;
                        *p++ = 0x80;
                        aAbs = act->a[i] < 0 ? -act->a[i] : act->a[i];
                    }
                    if (act->b[i] > 0) {
                        if (act->b[i] >= 0x270E) {
                            act->b[i] = 0x270F;
                        }
                        *p++ = -(act->b[i] + 1);
                        *p++ = 0x12;
                        *p++ = act->actor;
                        *p++ = act->b[i];
                        *p++ = 0x46;
                        *p++ = act->actor;
                        *p++ = 0;
                        *p++ = act->b[i] < 0 ? -act->b[i] : act->b[i];
                        *p++ = 0x80;
                    }
                    *p++ = 0xE;
                    *p++ = act->actor;
                    *p++ = 1;
                    *p++ = 0x42;
                    *p++ = 0x1E;
                }
                if (last44 == 1) {
                    for (m = 0, e = row; m < 12; e++, m++) {
                        if (e->slot != -1 && e->slot >= 6) {
                            b = g_Battle;
                            f = &b->fighters[e->slot];
                            if (b->unk5755 == 1) {
                                for (f = &b->fighters[6], n = 0; n <= 11; f++, n++) {
                                    if (f->slot != -1 && func_02055D18(f->species) == f->species) {
                                        break;
                                    }
                                }
                            }
                            if (f->hp == 0 && e->v2 < 0) {
                                *p++ = 0xA;
                                *p++ = e->slot;
                            }
                        }
                    }
                    *p++ = 0x42;
                    *p++ = 0x78;
                    wait2C = 1;
                }
                any = 0;
                if (act->c[i] < 0) {
                    for (j = 0; j < 6; j++) {
                        if (act->d[i][j] == -1) {
                            break;
                        }
                        *p++ = 5;
                        *p++ = act->d[i][j];
                        *p++ = 0x2714;
                    }
                    *p++ = 0x42;
                    *p++ = 0x3C;
                    if (act->actor <= 5 && !(flags & 1)) {
                        *p++ = 0xC;
                        *p++ = 0;
                        *p++ = 0x42;
                        flags |= 1;
                        *p++ = 8;
                    } else if (act->actor >= 6 && !(flags & 2)) {
                        *p++ = 0xC;
                        *p++ = 4;
                        flags |= 2;
                        *p++ = 0x42;
                        *p++ = 8;
                    }
                    *p++ = 0x42;
                    *p++ = 8;
                    if (act->actor >= 6) {
                        *p++ = 8;
                        *p++ = act->actor;
                        *p++ = 2;
                        *p++ = 1;
                    }
                    *p++ = 4;
                    *p++ = 0x12;
                    *p++ = 6;
                    *p++ = act->actor;
                    *p++ = 7;
                    *p++ = act->actor;
                    *p++ = 0x1F;
                    *p++ = 0x1F;
                    *p++ = 0x1F;
                    *p++ = 0x42;
                    *p++ = 0x1E;
                    *p++ = 5;
                    *p++ = act->actor;
                    *p++ = act->c[i] < 0 ? -act->c[i] : act->c[i];
                    *p++ = 0x46;
                    *p++ = act->actor;
                    *p++ = -(act->c[i] < 0 ? -act->c[i] : act->c[i]);
                    *p++ = 0;
                    *p++ = 0x80;
                    *p++ = 0x11;
                    *p++ = act->actor;
                    *p++ = act->c[i];
                    if (act->actor >= 6) {
                        b = g_Battle;
                        if (b->unk5755 == 1) {
                            for (f = &b->fighters[6], m = 0; m <= 11; f++, m++) {
                                if (f->slot != -1 && func_02055D18(f->species) == f->species) {
                                    break;
                                }
                            }
                        } else {
                            f = &b->fighters[act->actor];
                        }
                    } else {
                        f = &g_Battle->fighters[act->actor];
                    }
                    *p++ = 0xE;
                    *p++ = act->actor;
                    *p++ = 1;
                    *p++ = 0x42;
                    *p++ = 0x1E;
                    sum0 = (s16)(sum0 + (act->c[i] < 0 ? -act->c[i] : act->c[i]));
                    if (f->hp <= (sum0 >= 0 ? sum0 : -sum0)) {
                        if (act->mask[i + 1] != 0) {
                            act->mask[i + 1] = 0;
                        }
                        dead24 = any = 1; /* fo158 */
                    }
                }
                if (any == 1) {
                    if (act->actor >= 6) {
                        *p++ = 0xA;
                        *p++ = act->actor;
                        *p++ = 0x42;
                        *p++ = 0x78;
                        wait2C = 1;
                    } else {
                        *p++ = 0x42;
                        *p++ = 0x78;
                        wait2C = 1;
                    }
                }
                if (hflag == 1) {
                    for (n = 0, e = row; n < 12; e++, n++) {
                        if (e->slot != -1 && e->kind <= 1 && e->bA == 4) {
                            *p++ = 0x46;
                            *p++ = act->actor;
                            *p++ = 0;
                            *p++ = 0;
                            *p++ = 0xFF;
                            *p++ = 0xE;
                            *p++ = e->slot;
                            *p++ = 0;
                            *p++ = 0x42;
                            *p++ = 0x2D;
                        }
                    }
                }
                st = 0;
                any2 = 0;
                for (j = 0, e = row; j < 12; e++, j++) {
                    if (e->slot == -1) {
                        continue;
                    }
                    if (e->kind > 1) {
                        continue;
                    }
                    if (e->b6 == 0xFF && e->bB == 0xFF) {
                        continue;
                    }
                    b = g_Battle;
                    f = &b->fighters[e->slot];
                    if (b->unk5755 == 1) {
                        for (f = &b->fighters[6], n = 0; n <= 11; f++, n++) {
                            if (f->slot != -1 && func_02055D18(f->species) == f->species) {
                                break;
                            }
                        }
                    }
                    if (f->hp == 0) {
                        continue;
                    }
                    if (e->slot >= 6) {
                        *p++ = 8;
                        *p++ = e->slot;
                        *p++ = 2;
                        *p++ = 1;
                    }
                    *p++ = 4;
                    *p++ = 0x12;
                    *p++ = 6;
                    *p++ = e->slot;
                    *p++ = 7;
                    *p++ = e->slot;
                    *p++ = 0x1F;
                    *p++ = 0x1F;
                    *p++ = 0x1F;
                    if (e->b6 != 0xFF) {
                        if (e->b6 == 5) {
                            val34 = 0x2712;
                            st = 2;
                            f = &g_Battle->fighters[e->slot];
                            f->b60 = 0xFF;
                            f->h62 = 0;
                            f->b61 = 0;
                        } else {
                            val34 = e->b6 + 0x2730;
                            if (e->b6 == 2) {
                                f = &g_Battle->fighters[e->slot];
                                e->v2 = -f->hp;
                                *p++ = 0x11;
                                *p++ = e->slot;
                                *p++ = e->v2;
                                *p++ = 0x46;
                                *p++ = e->slot;
                                *p++ = -9999;
                                *p++ = 0;
                                *p++ = 2;
                                any2 = 1;
                            } else {
                                *p++ = 0x46;
                                *p++ = e->slot;
                                *p++ = 0;
                                *p++ = 0;
                                *p++ = e->b6;
                                *p++ = 0xE;
                                *p++ = e->slot;
                                *p++ = 0;
                            }
                        }
                    } else if (e->bB != 0xFF) {
                        val34 = e->bB + 0x2715;
                        if (e->bB == 6 || e->bB == 7) {
                            st = 2;
                        }
                    }
                    *p++ = 5;
                    if (st == 0) {
                        st = 1;
                    }
                    *p++ = e->slot;
                    *p++ = val34;
                    *p++ = 0xE;
                    *p++ = e->slot;
                    *p++ = 0;
                }
                if (st == 2) {
                    st = 1;
                    *p++ = 0x14;
                }
                if (st == 1) {
                    *p++ = 0x42;
                    *p++ = 0x3C;
                }
                if (any2 == 1) {
                    for (n = 0, e = row; n < 12; e++, n++) {
                        if (e->slot != -1 && e->slot >= 6) {
                            f = &g_Battle->fighters[e->slot];
                            if (e->b6 == 2) {
                                *p++ = 0xA;
                                *p++ = e->slot;
                            }
                        }
                    }
                    *p++ = 0x42;
                    *p++ = 0x78;
                    wait2C = 1;
                }
        }
        if (flags != 0) {
            *p++ = 0xD;
            if ((flags & 1) && (flags & 2)) {
                *p++ = 5;
            } else if (flags & 1) {
                *p++ = 0;
            } else {
                *p++ = 4;
            }
            *p++ = 0x42;
            *p++ = 0xA;
            flags = 0;
        }
    } else if (act->move >= 0xFFFA && act->move <= 0xFFFE) {
        *p++ = 2;
        if (act->move == 0xFFFA) {
            *p++ = 0xC;
        } else if (act->move == 0xFFFB) {
            *p++ = 0xB;
        } else if (act->move == 0xFFFC) {
            *p++ = 0xD;
        } else if (act->move == 0xFFFD) {
            *p++ = 0xA;
        } else {
            *p++ = 9;
        }
        *p++ = 0;
        *p++ = 0x42;
        *p++ = 0x4B;
        if (g_Battle->unk6869 == 0 && side == 0) {
            flags |= 1;
        }
    } else if (act->move == 0xFFF7) {
        *p++ = 2;
        *p++ = 0x44;
        *p++ = 0;
        *p++ = 0x42;
        *p++ = 0x4B;
    } else if (act->move == 0xFFF8) {
        *p++ = 2;
        *p++ = 0x45;
        *p++ = 0;
        *p++ = 0x42;
        *p++ = 0x4B;
        *p++ = 4;
        *p++ = 9;
        *p++ = 7;
        *p++ = act->actor;
        *p++ = 0x1F;
        *p++ = 0x1F;
        *p++ = 0x1F;
        *p++ = 0x42;
        *p++ = 0x1E;
    } else if (act->move == 0xFFF9) {
        *p++ = 2;
        *p++ = 0x46;
        *p++ = 0;
        *p++ = 0x42;
        *p++ = 0x4B;
    } else if (side == 0) {
        *p++ = 2;
        *p++ = 1;
        *p++ = 0;
        *p++ = 0x42;
        *p++ = 0x4B;
        *p++ = 2;
        *p++ = 2;
        *p++ = 0;
        *p++ = 0x42;
        *p++ = 0x1E;
        *p++ = 2;
        *p++ = 3;
        *p++ = 0;
        *p++ = 0x42;
        *p++ = 0x1E;
        *p++ = 2;
        *p++ = 4;
        *p++ = 0;
        *p++ = 0x42;
        *p++ = 0x1E;
        *p++ = 2;
        if (act->hits[0][0].kind == 7) {
            *p++ = 6;
        } else {
            *p++ = 5;
        }
        *p++ = 0;
        if (act->hits[0][0].kind == 7) {
            *p++ = 4;
            *p++ = 0x2F;
        }
        *p++ = 0x42;
        *p++ = 0x4B;
    } else {
        for (m = 6, f = &g_Battle->fighters[6]; m <= 11; f++, m++) {
            if (f->slot != -1 && f->slot == act->actor) {
                for (msk = f->posMask, j = 0; j < 5; j++) { /* fo158 */
                    if (msk & (0x10 >> j)) {
                        func_021FE848(j, &x74, &y72);
                        break;
                    }
                }
                break;
            }
        }
        *p++ = 9;
        *p++ = x74;
        *p++ = y72;
        *p++ = 0xA;
        *p++ = 0x42;
        *p++ = 0xA;
        *p++ = 2;
        *p++ = 8;
        *p++ = 0;
        *p++ = 0x42;
        *p++ = 0xA;
        *p++ = 0xA;
        *p++ = act->actor;
        *p++ = 0x42;
        *p++ = 0x2D;
    }
    if (func_ov02_02241980(1) == 0) {
        f2 = &g_Battle->fighters[act->actor];
        if (f2->hp > 0 && f2->h62 < 0 && dead24 == 0) {
            if (act->actor <= 5 && !(flags & 1)) {
                *p++ = 0xC;
                flags |= 1;
                *p++ = 0;
                *p++ = 0x42;
                *p++ = 8;
            } else if (act->actor >= 6 && !(flags & 2)) {
                *p++ = 0xC;
                *p++ = 4;
                flags |= 2;
                *p++ = 0x42;
                *p++ = 8;
            }
            *p++ = 0x11;
            *p++ = act->actor;
            *p++ = f2->h62;
            *p++ = 5;
            *p++ = act->actor;
            *p++ = 0x2730;
            *p++ = 4;
            *p++ = 0x12;
            *p++ = 6;
            *p++ = act->actor;
            *p++ = 0x42;
            *p++ = 0x1E;
            *p++ = 0x42;
            *p++ = 0x3C;
            found = 0;
            t = f2->h62 < 0 ? -f2->h62 : f2->h62;
            *p++ = 5;
            *p++ = act->actor;
            *p++ = t;
            *p++ = 0x46;
            *p++ = act->actor;
            *p++ = -(t < 0 ? -t : t);
            *p++ = 0;
            *p++ = 0x80;
            if (sum0 != 0) {
                hh = f2->h62 < 0 ? -f2->h62 : f2->h62;
                sum0 = sum0 < 0 ? -sum0 : sum0;
                if (f2->hp + aAbs - sum0 <= hh) {
                    found = 1;
                }
            } else {
                hh = f2->h62 < 0 ? -f2->h62 : f2->h62;
                if (f2->hp + aAbs <= hh) {
                    found = 1;
                }
            }
            *p++ = 0xE;
            *p++ = act->actor;
            *p++ = 0;
            *p++ = 0x42;
            *p++ = 0x1E;
            if (found == 1) {
                if (act->actor >= 6) {
                    *p++ = 0xA;
                    *p++ = act->actor;
                    *p++ = 0x42;
                    *p++ = 0x78;
                    wait2C = 1;
                } else {
                    *p++ = 0x42;
                    *p++ = 0x78;
                    wait2C = 1;
                }
            }
        }
    }
    if (wait2C != 0) {
        *p++ = 0x13;
        *p++ = 0x42;
        *p++ = 0x3C;
    }
    if (flags != 0) {
        *p++ = 0xD;
        if ((flags & 1) && (flags & 2)) {
            *p++ = 5;
        } else if (flags & 1) {
            *p++ = 0;
        } else {
            *p++ = 4;
        }
        *p++ = 0x42;
        *p++ = 0xA;
    }
    *p++ = 1;
    *p++ = side != 0 ? 1 : 0;
}
