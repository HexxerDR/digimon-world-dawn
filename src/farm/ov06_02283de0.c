/* Merged source file: ov06 0x02283DE0-0x02286BD8, 33 functions, with the file's own data. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_args.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/globals_g.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/ov06.h"
#include "shared/ov14.h"

/* one record per item: messages (five per item), thresholds, five values, twelve foes */
typedef struct { const u16 *p0; const u16 *p; const u16 *f8; const s16 *f0c; } Item02283DE0;
/* the task of 02284628 */
typedef struct {
    u8 pad0[0x1c];
    s32 f1c;
    s16 f20;
    u8 pad22[2];
    s32 f24;
    s32 f28;
    s16 f2c;
    u16 f2e;
    u8 f30;
    u8 pad31;
    u16 f32;
    u16 f34;
    u16 f36;
    s32 f38;
    s32 f3c;
    s32 f40;
    const u16 *f44;
    s8 f48;
    u8 pad49;
    u16 f4a;
    s16 f4c;
} Obj02284628;
typedef struct { u16 a; u16 pad; s32 b; s32 c; s8 d; u8 padd[3]; s32 e; s32 f; s32 g; s32 h; u16 i; u16 j; u16 k; u16 l; u16 m; u16 padm; s32 n; } Cfg02284D08;
typedef struct { s16 x; s16 y; s16 w; s16 h; } R02284D08;
typedef struct {
    u8 pad0[0xe];
    s16 x;
    s16 y;
} Window02284E60;
typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect02284E60;
typedef struct { u8 pad0[0xe]; s16 w; s16 h; } Rect02284F54;
typedef struct { s32 pad0; s32 f4; } Party02284F54;
typedef struct { u8 pad0[0xe]; s16 w; s16 h; } Rect02284FB4;
/* the status window tasks (022851F4, 02285504) */
typedef struct {
    u8 pad0[0x1c]; s32 f1c; s16 f20; u8 pad22[2]; void *f24; void *f28; s8 f2c; s8 f2d; u8 f2e; u8 pad2f; s16 f30; u8 pad32[2]; s32 f34;
    s8 f38; s8 f39;
} S022851F4;
typedef struct { u16 a; u16 pad; s32 b; s32 c; s8 d; u8 padd[3]; s32 e; s32 f; s32 g; s32 h; u16 i; u16 j; u16 k; u16 l; u16 m; u16 padm; s32 n; } Cfg022851F4;
typedef struct { u8 pad0[0xe]; s16 fe; s16 f10; } R022851F4;
typedef struct { u8 pad0[0x1c]; s32 f1c; s16 f20; u8 pad22[2]; s16 f24; u8 pad26[6]; void *f2c; } Rec022851F4;
typedef struct { u16 a; u16 pad; s32 b; s32 c; s8 d; u8 padd[3]; s32 e; s32 f; s32 g; s32 h; u16 i; u16 j; u16 k; u16 l; u16 m; u16 padm; s32 n; } Cfg02285504;
typedef struct { u8 pad0[0xe]; s16 fe; s16 f10; } R02285504;
typedef struct { u8 pad0[2]; s8 f2; u8 pad3[5]; u16 f8; } Rect022857D4;
typedef struct {
    u8 a0; u8 pad1; s16 f2; s16 f4; s16 f6; s16 f8; s16 fa; void *fc; s16 f10; s16 f12; s16 f14; s16 f16;
    s16 f18; s16 f1a; s16 f1c; s16 f1e; s16 f20; s16 f22; s16 f24; u16 f26; s16 f28; s16 f2a; u8 f2c; u8 pad2d[3];
} Q022857D4;
typedef struct { u8 pad0[2]; s8 f2; u8 pad3[5]; u16 f8; } Rect02285900;
typedef struct {
    u8 a0; u8 pad1; s16 f2; s16 f4; s16 f6; s16 f8; s16 fa; void *fc; s16 f10; s16 f12; s16 f14; s16 f16;
    s16 f18; s16 f1a; s16 f1c; s16 f1e; s16 f20; s16 f22; s16 f24; u16 f26; s16 f28; s16 f2a; u8 f2c; u8 pad2d[3];
} Q02285900;
/* 02285A2C and 02285C24: the window, the digimon record, the block 020688C0 takes */
typedef struct { u8 pad0[2]; s8 b2; u8 pad3[5]; u16 f8; u8 padA[4]; s16 fe; s16 f10; } R02285A2C;
typedef struct { u8 pad0[0x1f]; s8 f1f; } P02285A2C;
typedef struct { u8 b0; u8 pad1; s16 h2; s16 h4; s16 h6; void *w8; s16 hc; s16 he; s16 h10; s16 h12; s16 h14; s16 h16; s16 h18; s16 h1a; s16 h1c; s16 h1e; s16 h20; s16 h22; s16 h24; s16 h26; s16 h28; } B02285A2C;
typedef struct { u8 pad0[0x1c]; s32 f1c; s16 f20; s16 pad22; s16 f24; s16 f26; void *f28; void *f2c; u16 f30; u16 f32; u16 f34; s16 f36; s16 f38; } S02285E1C;
typedef struct { u8 pad0[4]; s32 f4; } E02285E1C;
typedef struct { u8 pad0[0x24]; s32 f24; s32 f28; u8 pad2c[8]; s32 f34; } Obj02285FE4;
typedef struct { u8 pad0[0x1c]; s32 f1c; s16 f20; u8 pad22[2]; s32 f24; s32 f28; u8 f2c; u8 f2d; s16 f2e; u8 pad30[4]; s32 f34; } Obj022861D4;
typedef struct Work0228625C {
    u8 pad0[0x1C];
    s32 state;          /* 0x1C */
    u8 pad20[4];
    s32 slot;           /* 0x24 */
    u8 pad28[4];
    u8 palBase;         /* 0x2C */
    u8 resBase;         /* 0x2D */
    u8 pad2E[2];
    u8 winLeft;         /* 0x30 */
    u8 winRight;        /* 0x31 */
    s8 font;            /* 0x32 */
    u8 pad33;
    void *party;        /* 0x34 */
} Work0228625C;
typedef struct Window0228625C {
    u8 pad0[2];
    s8 layer;           /* 0x02 */
    u8 pad3[5];
    u16 unk8;           /* 0x08 */
    u8 padA[4];
    s16 x;              /* 0x0E: tiles */
    s16 y;              /* 0x10 */
    u8 pad12[0x1C];
    u8 sprites[9];      /* 0x2E */
} Window0228625C;
typedef struct WindowParam0228625C {
    s16 unk0;           /* 0x00 */
    s32 x;              /* 0x04 */
    s32 y;              /* 0x08 */
    s8 font;            /* 0x0C */
    s32 w;              /* 0x10 */
    s32 h;              /* 0x14 */
    s32 unk18;          /* 0x18 */
    s32 unk1C;          /* 0x1C */
    s16 unk20;          /* 0x20 */
    s16 unk22;          /* 0x22 */
    s16 unk24;          /* 0x24 */
    u16 unk26;          /* 0x26 */
    u16 unk28;          /* 0x28 */
    s32 unk2C;          /* 0x2C */
} WindowParam0228625C;
typedef struct PanelParam0228625C {
    u8 bg;              /* 0x00 */
    u8 pad1;
    s16 x;              /* 0x02 */
    s16 y;              /* 0x04 */
    s16 w;              /* 0x06 */
    s16 h;              /* 0x08 */
    u8 padA[2];
    void *mon;          /* 0x0C */
    u16 palFrame;       /* 0x10 */
    u16 palIcon;        /* 0x12 */
    u16 palMon;         /* 0x14 */
    u16 palGauge;       /* 0x16 */
    u16 unk18[5];       /* 0x18 */
    s16 priority;       /* 0x22 */
    s16 objX;           /* 0x24 */
    s16 objY;           /* 0x26 */
    u16 unk28;          /* 0x28 */
    u16 flags;          /* 0x2A */
    u8 showStats;       /* 0x2C */
} PanelParam0228625C;
typedef struct { u8 pad0[0x30]; s8 f30; s8 f31; s8 f32; } Obj022867B8;
typedef struct { u8 pad0[0x24]; s32 f24; s32 f28; u8 pad2c[5]; u8 f31; u8 pad32[2]; void *f34; } O02286834;
typedef struct { u8 pad0[0xe]; s16 w; s16 h; u8 pad12[0x1d]; u8 b2f, b30, b31, b32, b33, b34, b35, b36; } R02286834;
typedef struct { u8 pad0[0x40]; s32 f40; s16 pad44; s16 f46; s16 f48; s16 f4a; s16 f4c; s16 f4e; u8 pad50[2]; s16 f52; u8 pad54[0x22]; s16 f76; } E02286834;

s32 func_ov06_02283E94(s32 a, s32 b);
s32 func_ov06_022841D8(s32 a, s32 b);
void func_ov06_02284D08(Obj02284628 *o);
void func_ov06_02284DE0(Obj02284628 *o);
void func_ov06_02284E60(Obj02284628 *o);
void func_ov06_02284F54(Obj02284628 *o);
void func_ov06_02284FB4(Obj02284628 *o);
void func_ov06_022857D4(S022851F4 *p, void *n);
void func_ov06_02285900(S022851F4 *p, void *n);
void func_ov06_02285A2C(S022851F4 *o, void *p);
void func_ov06_02285C24(S022851F4 *o, void *p);
void func_ov06_02285F8C(S02285E1C *p);
void func_ov06_02285FD4(s32 id);
void func_ov06_02286030(void *a);
void func_ov06_02286060(void *a);
void func_ov06_02286090(void);
void func_ov06_02286138(void);

/* own data */
u16 g_02297ee0[10] = { 2, 4, 8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200 };
/* .bss 0x02298A20-0x02298A58, in reverse order of definition. NOBODY READS the two lists in this game. In the sister game
 * two functions (022856F8, 022857D0) that stand directly in front of the twin of 0x02283DE0 look up which of these sprites
 * is touched, in lists of 0x20 and 0x10 bytes (022A1D5C, 022A1D3C). Here the functions are gone and the lists are left.
 * Their types come from there, their order fits the ROM by size; UNDECIDABLE
 * whether it was the original's (lo). */
void *D_ov06_02298A54;      /* the record behind id -2 of 0x02032AE4; never written, in the sister game (022A1D14) neither */
u16 D_ov06_02298A34[8][2];  /* sprites, two per row, 0xffff = none */
u16 D_ov06_02298A24[8];     /* sprites, 0xffff = none */
s32 g_02298a20;             /* the id of the task */
/* the .rodata tables: generated from the ROM (gen_tables_3de0.py) */
#include "../src/farm/ov06_02283de0_tables.inc"

/* 0x02283DE0 */
s32 func_ov06_02283DE0(s32 a, s32 b)
{
    s32 r;
    DigimonData *m = sub_02032ae4(a);
    s32 i;
    sub_0202e58c(b);
    for (i = 0; i < 8; i++) {
        sub_0203db84(i, sub_0202e574(5));
    }
    sub_0203db84(0, sub_0203dc60(m->unk1A));
    sub_0203db84(1, sub_0203d720(m->species));
    sub_0203db84(2, sub_0203d76c(a));
    r = func_ov06_022841D8(b, a);
    if (r == -1) {
        r = func_ov06_02283E94(b, a);
    }
    return r;
}

/* 0x02283E94 */
s32 func_ov06_02283E94(s32 a, s32 b)
{
    void *h;
    DigimonData *m;
    const Item02283DE0 *t;
    u32 pct;
    s32 i;
    s32 r;
    s32 z;
    s32 x;
    s32 y;
    s32 b1[5];
    s32 b2[5];
    h = sub_0202e58c(a);
    m = sub_02032ae4(b);
    t = &g_0229663c[m->unk1D];
    pct = (u16)(sub_02082090(t->p[10] * 100) / 100);
    i = 0;
    do {
        if (pct < t->p[i]) {
            break;
        }
        i++;
    } while (1);
    if ((u32)(i - 7) <= 2 && (m->unk11C & 0x400) != 0) {
        i = 0;
    }
    switch (i) {
    case 1:
        if (m->unk70 < 0x32) {
            r = 0x10;
        } else if (m->unk70 < 0x5a) {
            r = 0x11;
        } else {
            r = 0x12;
        }
        break;
    case 2:
        r = m->unk72;
        if (r == 0) {
            r = 0x13;
        } else if ((u16)(s16)(r - 1) <= 1) {
            r = 0x14;
        } else if ((u16)(s16)(r - 3) <= 1) {
            r = 0x15;
        } else {
            r = 0x16;
        }
        break;
    case 3:
        r = sub_020cdf4c(h, g_021357C8.items);
        z = sub_020ce040(h, g_021357C8.digimon, b1, b2);
        if (z == 0) {
            r = (s16)(sub_02082090(0x640) / 100);
        } else if (r == z) {
            r = 0x18;
        } else if (r <= z / 2) {
            r = 0x17;
        } else if (r >= z * 2) {
            r = 0x19;
        } else {
            r = (s16)(sub_02082090(0x640) / 100);
        }
        break;
    case 4:
        r = (s16)(sub_02082090(0x640) / 100);
        break;
    case 5:
        r = 0x20;
        sub_02033f00(&x, &y, 0);
        sub_0203dbac(0, x, 3);
        sub_0203dbac(1, y, 2);
        break;
    case 6:
        r = 0x21;
        sub_0203dbac(0, sub_02033064(), 3);
        break;
    case 7:
        r = 0x22;
        break;
    case 8:
        switch (m->stage) {
        case 2:
            r = 0x24;
            break;
        case 3:
        case 5:
            r = 0x25;
            break;
        case 4:
            r = 0x26;
            break;
        default:
            r = 0x23;
            break;
        }
        break;
    case 9:
        r = 0x27;
        break;
    case 10:
        r = sub_02032540(m);
        if (r == 0x3a4) {
            r = (s16)(sub_02082090(0x640) / 100);
        } else if (r == -1) {
            r = 0x29;
        } else {
            sub_0203db84(0, sub_0203d720(r));
            r = 0x28;
        }
        break;
    default:
        r = (s16)(sub_02082090(0x640) / 100);
        break;
    }
    return r;
}

/* 0x022841D8 */
s32 func_ov06_022841D8(s32 a, s32 b)
{
    SaveFarm *o = sub_0202e58c(a);
    DigimonData *m = sub_02032ae4(b);
    u32 i;
    u32 mask;
    s32 res = -1;
    if ((sub_02030c20(m) & 0x10) != 0) {
        if (sub_02035088(m) == 1) {
            return 0x4E;
        }
        return 0x4D;
    }
    for (i = 0; i < 9 && res == -1; i++) {
        mask = g_02297ee0[i];
        if ((m->unk11C & mask) == 0) {
            continue;
        }
        switch (i) {
        case 0:
            if ((m->unk11C & 1) == 0) {
                s32 k;
                const s16 *t = g_0229663c[m->unk1D].f0c;
                res = 0x2A;
                for (k = 0; k < 12; k++) {
                    if (m->species == t[k]) {
                        res = (s16)(k + 0x2C);
                        break;
                    }
                }
                sub_0203db84(0, sub_0203dc60(m->unk1A));
                sub_0203db84(1, sub_0203d720(m->species));
                sub_0203db84(2, sub_0203d76c(b));
            }
            break;
        case 1:
            if (m->unk70 <= 0x13) {
                res = 0x39;
            }
            break;
        case 2:
            if (m->unk70 <= 9) {
                res = 0x38;
            }
            break;
        case 3:
            break;
        case 4:
            if (o->unk70 != 0) {
                DigimonData *t = sub_02032ae4(o->unk70);
                if (m->unk1A == t->unk1A) {
                    res = 0x3D;
                } else {
                    res = 0x3F;
                }
                sub_0203db84(0, sub_0203d76c(o->unk70));
            }
            break;
        case 5:
            if (o->unk74 != 0) {
                SaveItem *e = sub_020cdda0(g_021357C8.items, o->unk74);
                if (e != 0) {
                    u16 *p = sub_020ce9f4(e->kind);
                    if (p != 0) {
                        switch (*p) {
                        case 0x41B:
                            res = 0x47;
                            break;
                        case 0x101:
                        case 0x102:
                            res = 0x40;
                            break;
                        case 0x314:
                            if (m->unk1A == 2) {
                                res = 0x41;
                            }
                            break;
                        case 0x315:
                            if (m->unk1A == 3) {
                                res = 0x41;
                            }
                            break;
                        case 0x318:
                            if (m->unk1A == 6) {
                                res = 0x41;
                            }
                            break;
                        case 0x316:
                            if (m->unk1A == 4) {
                                res = 0x41;
                            }
                            break;
                        case 0x319:
                            if (m->unk1A == 7) {
                                res = 0x41;
                            }
                            break;
                        case 0x317:
                            if (m->unk1A == 5) {
                                res = 0x41;
                            }
                            break;
                        case 0x313:
                            if (m->unk1A == 1) {
                                res = 0x41;
                            }
                            break;
                        case 0x312:
                            if (m->unk1A == 0) {
                                res = 0x41;
                            }
                            break;
                        case 0x31A:
                            res = 0x41;
                            break;
                        case 0x103:
                            res = 0x42;
                            break;
                        case 0x104:
                            res = 0x43;
                            break;
                        case 0x107:
                            res = 0x44;
                            break;
                        case 0x108:
                            res = 0x46;
                            break;
                        }
                        if (res != -1) {
                            sub_0203db84(0, sub_0203dc60(m->unk1A));
                        } else {
                            res = (s16)(sub_02082090(0x640) / 100);
                        }
                    }
                }
            }
            break;
        case 6:
        case 7:
        case 8:
            res = (s16)(sub_02082090(0x640) / 100);
            break;
        }
        sub_0202e5f0(b, mask);
    }
    return res;
}

/* 0x022845AC */
s32 func_ov06_022845AC(void)
{
    return g_02298a20 != 0;
}

/* 0x022845C8 */
void func_ov06_022845C8(u16 a, s32 b, s32 c, s16 d)
{
    Obj02284628 *o = sub_02082320(func_ov06_02284628, 0x113);
    g_02298a20 = sub_020824b8(o);
    o->f1c = 0;
    o->f20 = 0;
    o->f24 = c;
    o->f28 = b;
    o->f2c = d;
    o->f2e = a;
    o->f4a = 0;
}

/* 0x02284628 */
void func_ov06_02284628(void)
{
    Obj02284628 *o = (Obj02284628 *)sub_0208245c();
    DigimonData *m;
    const Item02283DE0 *ent;
    u16 val;
    u16 *a;
    u16 *b;
    s32 r6;
    s32 v;
    u16 *text;
    void *p;

    m = sub_02032ae4(o->f28);
    ent = &g_0229663c[m->unk1D];
    if (o->f20 > 0) {
        o->f20 = o->f20 - 1;
        return;
    }

    switch (o->f1c) {
    case 0:
        o->f30 = 0xff;
        o->f48 = -1;
        if ((u16)(s16)(o->f2c - 0x4d) <= 1) {
            o->f1c = 0x258;
            return;
        }
        {
            const u16 *msgs = ent->p0;
            sub_0203d354(m->unk1D + 1);
            o->f44 = &msgs[o->f2c * 5];
        }
        o->f40 = 0;
        switch (o->f2c) {
        case 0x23:
        case 0x24:
        case 0x25:
        case 0x26:
        case 0x27:
            o->f4a |= 1;
            o->f4c = (s16)(sub_02082090(0x2328) / 4500);
            break;
        default:
            break;
        }
        o->f1c++;
        break;

    case 1:
        D_0214B004 |= 8;
        func_ov06_02284D08(o);
        p = sub_02062370(o->f2e);
        *(u16 *)((u8 *)p + 0x78) = 0;
        *(u16 *)((u8 *)p + 0x7a) = 0x10;
        if (o->f4a & 1) {
            o->f1c = 0x1f4;
        } else {
            o->f1c = 0xc8;
        }
        break;

    case 0xc8:
        v = o->f40;
        o->f40 = v + 1;
        val = o->f44[v];
        if (v + 1 > 5 || val == 0xffff) {
            if (o->f2c == 0x22) {
                sub_0205ecc8(ent->f8[4], 1);
            }
            o->f1c = 0x2710;
            return;
        }
        o->f3c = sub_0203bfc4(sub_0203d40c(val), o->f30, 5, 2, 0x10, 4, 2, 2);
        o->f1c = 0x12c;
        break;

    case 0x12c:
        if (sub_0203d21c(o->f3c) != 1) {
            o->f1c = 0xc8;
        }
        break;

    case 0x1f4:
        text = sub_0203d40c(o->f44[0]);
        o->f3c = sub_0203bfc4(text, o->f30, 5, 2, 0x10, 4, 2, 2);
        o->f1c++;
        break;

    case 0x1f5:
        if (sub_0203d21c(o->f3c) == 1) {
            return;
        }
        func_ov06_02284DE0(o);
        o->f20 = 0x10;
        o->f1c++;
        break;

    case 0x1f6:
        if (o->f4c != 0) {
            a = sub_0203d40c(o->f44[2]);
            b = sub_0203d40c(o->f44[1]);
        } else {
            a = sub_0203d40c(o->f44[1]);
            b = sub_0203d40c(o->f44[2]);
        }
        sub_0202d01c(3, a, b);
        o->f1c++;
        break;

    case 0x1f7:
        if (sub_0202d05c() == -1) {
            return;
        }
        func_ov06_02284D08(o);
        o->f1c++;
        break;

    case 0x1f8:
        r6 = sub_0202d05c();
        if (o->f2c == 0x27) {
            if (r6 == o->f4c) {
                sub_0203383c(o->f28, 5);
            } else {
                sub_0203387c(o->f28, 5);
            }
        } else if (r6 == o->f4c) {
            sub_0205ecc8(ent->f8[o->f2c - 0x23], 1);
        }
        if (r6 == o->f4c) {
            text = sub_0203d40c(o->f44[3]);
        } else {
            text = sub_0203d40c(o->f44[4]);
        }
        o->f3c = sub_0203bfc4(text, o->f30, 5, 2, 0x10, 4, 2, 2);
        o->f1c++;
        break;

    case 0x1f9:
        if (sub_0203d21c(o->f3c) != 1) {
            o->f1c = 0x2710;
        }
        break;

    case 0x258:
        if (o->f2c == 0x4e) {
            text = sub_0203d714(g_ov17_02101110, 3);
        } else {
            text = sub_0203d714(g_ov17_02101110, 2);
        }
        sub_0202c1ec(text, 0, 0xd, 9, 2);
        o->f1c++;
        break;

    case 0x259:
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        if (o->f2c != 0x4e) {
            o->f1c = 0x2710;
            return;
        }
        o->f1c++;
        break;

    case 0x25a:
        sub_0202ea00(0xc4e);
        o->f1c++;
        break;

    case 0x25b:
        o->f1c++;
        break;

    case 0x25c:
        o->f20 = 2;
        o->f1c++;
        break;

    case 0x25d:
        o->f1c++;
        break;

    case 0x25e:
        D_0214B004 &= ~8;
        sub_020823e8(g_02298a20);
        g_02298a20 = 0;
        break;

    case 0x2710:
        if (!(m->unk11C & 0x400)) {
            sub_0203383c(o->f28, 4);
            sub_0202e5d4(o->f28, 0x400);
            sub_0202e5f0(o->f28, 0xc000);
            func_ov06_02285FE4(o->f28);
        }
        func_ov06_02284DE0(o);
        sub_0203d3dc();
        D_0214B004 &= ~8;
        sub_020823e8(g_02298a20);
        g_02298a20 = 0;
        break;

    default:
        break;
    }
}

/* 0x02284D08 */
void func_ov06_02284D08(Obj02284628 *o)
{
    Cfg02284D08 c;
    R02284D08 r;
    o->f48 = sub_0204e95c(0xab, -1, 0xe);
    sub_02050a04(&r, o->f2e, 0);
    c.a = 3;
    c.b = r.x;
    c.c = r.y;
    c.d = o->f48;
    c.e = 0;
    c.f = 0;
    c.g = 0x17;
    c.h = 8;
    c.i = 0;
    c.j = 0;
    c.k = 0xffff;
    c.l = 0xffff;
    c.m = 0xffff;
    c.n = 0;
    o->f30 = sub_0204f510(&c);
    o->f32 = 0xffff;
    o->f34 = 0xffff;
    o->f36 = 0xffff;
    o->f38 = 0;
    func_ov06_02284E60(o);
    func_ov06_02284F54(o);
    func_ov06_02284FB4(o);
    sub_0204bfa4(5);
}

/* 0x02284DE0 */
void func_ov06_02284DE0(Obj02284628 *o)
{
    if (o->f36 != 0xFFFF) {
        sub_0207ad14(o->f36);
    }
    if (o->f34 != 0xFFFF) {
        sub_0207ad14(o->f34);
    }
    if (o->f32 != 0xFFFF) {
        sub_0207ad14(o->f32);
    }
    if (o->f38 != 0) {
        sub_0203d1c0(o->f38);
    }
    if (o->f30 != 0xFF) {
        sub_0204f99c(o->f30);
    }
    if (o->f48 != -1) {
        sub_0204f384(o->f48);
    }
}

/* 0x02284E60 */
void func_ov06_02284E60(Obj02284628 *o)
{
    Window02284E60 *win;
    Rect02284E60 r;
    s16 top;
    s16 left;
    s32 row;
    s16 py;
    s16 px;
    s32 flag;

    win = sub_0204fbdc(o->f30);
    sub_02050a04(&r, o->f2e, 0);
    top = r.y << 3;
    left = r.x << 3;
    row = win->y;
    if (r.h < top) {
        flag = 0;
    } else {
        row += 6;
        flag = 1;
    }
    py = row << 3;
    if (r.w - left < 0x40) {
        px = win->x * 8 + 0x29;
    } else if (r.w - left > 0x77) {
        px = win->x * 8 + 0x6f;
    } else {
        px = r.w - 8;
    }
    o->f32 = sub_0207aaa8(0x15b, px, py, 0xb, 0);
    sub_0207c078(o->f32, flag, -1);
    sub_0207d298(o->f32, 0);
    sub_0207d358(o->f32, 0x80);
}

/* 0x02284F54 */
void func_ov06_02284F54(Obj02284628 *o)
{
    Rect02284F54 *r = sub_0204fbdc(o->f30);
    Party02284F54 *p = sub_02032ae4(o->f28);
    u16 v = sub_020306ec(p->f4);
    o->f36 = sub_0207aaa8(v, (r->w + 1) * 8, (r->h + 2) * 8, 12, 0);
    sub_0207d298(o->f36, 0);
}

/* 0x02284FB4 */
void func_ov06_02284FB4(Obj02284628 *o)
{
    Rect02284FB4 *r = sub_0204fbdc(o->f30);
    u8 *m = sub_02032ae4(o->f28);
    o->f38 = sub_0203cc88(m + 8, (s16)((r->w + 3) * 8 - 8), (s16)(r->h * 8), 0xd, 0, 0, 1, 0);
    o->f34 = sub_0207aaa8(0x15b, (r->w + 2) * 8 - 8, r->h * 8 - 2, 0xb, 0);
    sub_0207c078(o->f34, 2, -1);
    sub_0207d298(o->f34, 0);
    sub_0207d358(o->f34, 0x7e);
}

/* 0x02285088 */
void func_ov06_02285088(void *mon, u8 b, s16 c)
{
    s32 *p = mon;
    S022851F4 *o;
    if (sub_020537c8(0) != 0) {
        func_ov06_02285FC4(*p);
        return;
    }
    o = sub_02082320(func_ov06_022851F4, 0x110);
    D_02134BDC = sub_020824b8(o);
    o->f1c = 0;
    o->f20 = 0;
    o->f24 = p;
    o->f28 = p;
    o->f2d = b;
    o->f30 = c;
    sub_020537a0(0);
}

/* 0x022850FC */
void func_ov06_022850FC(void *mon, u8 b, s16 c)
{
    s32 *p = mon;
    S022851F4 *o;
    if (sub_020537c8(10) != 0) {
        func_ov06_02285FD4(*p);
        return;
    }
    o = sub_02082320(func_ov06_02285504, 0x110);
    D_02134BD8 = sub_020824b8(o);
    o->f1c = 0;
    o->f20 = 0;
    o->f24 = p;
    o->f28 = p;
    o->f2d = b;
    o->f30 = c;
    sub_020537a0(10);
}

/* 0x02285174 */
void func_ov06_02285174(s32 p, u8 b, s16 c)
{
    S022851F4 *o;
    if (sub_020537c8(0) == 1) {
        func_ov06_02285FC4(p);
        return;
    }
    o = sub_02082320(func_ov06_022851F4, 0x110);
    D_02134BDC = sub_020824b8(o);
    o->f1c = 0;
    o->f20 = 0;
    o->f24 = sub_02032ae4(p);
    o->f28 = o->f24;
    o->f2d = b;
    o->f30 = c;
    sub_020537a0(0);
}

/* 0x022851F4 */
void func_ov06_022851F4(void)
{
    S022851F4 *o = sub_0208245c();
    Cfg022851F4 c;
    R022851F4 *rc;
    Rec022851F4 *rec;
    void *v;
    switch (o->f1c) {
    case 0:
        o->f38 = 0;
        o->f39 = 0;
        o->f2c = sub_0204e8d4(0x9b, -1, o->f2d);
        sub_02067828();
        o->f1c = 200;
        return;
    case 200:
        rec = sub_02082320(func_ov06_02285E1C, 0x110);
        rec->f1c = 0;
        rec->f20 = 0;
        rec->f24 = o->f30;
        rec->f2c = o->f24;
        o->f34 = sub_020824b8(rec);
        switch (o->f30) {
        case 0:
            c.b = 0;
            c.c = 4;
            c.e = 0x20;
            c.f = 0x2a;
            c.g = 0x20;
            c.h = 0x13;
            c.k = sub_02069dc0(0) + 0x40 + sub_02068cd8();
            break;
        case 1:
            c.b = 0;
            c.c = 4;
            c.e = 0xf;
            c.f = 0x15;
            c.g = 0x11;
            c.h = 0x12;
            c.k = sub_02069dc0(0);
            break;
        case 2:
            break;
        }
        c.a = 0;
        c.d = o->f2c;
        c.i = 0;
        c.j = 0;
        c.l = 0xffff;
        c.m = 0xffff;
        c.n = 0;
        o->f2e = sub_0204f510(&c);
        rc = sub_0204fbdc(o->f2e);
        v = o->f24;
        sub_0205014c(0x221, rc->fe * 8 + 0x80, rc->f10 * 8 + 0x3ff, 0xb, 0, 0, 0, 0, o->f2e, 0);
        if (o->f30 == 0) {
            func_ov06_02285A2C(o, v);
        }
        func_ov06_022857D4(o, v);
        o->f1c = 300;
        return;
    case 300:
        v = o->f28;
        if (v == o->f24) {
            return;
        }
        rec = sub_02082478(o->f34);
        rec->f2c = v;
        sub_0204fe74(o->f2e, -1, -1, -1, -1, 0xffff);
        sub_0204ff40(o->f2e);
        func_ov06_022857D4(o, v);
        if (o->f30 == 0) {
            func_ov06_02285A2C(o, v);
        }
        o->f24 = o->f28;
        return;
    case 600:
        return;
    case 700:
        sub_0204fe74(o->f2e, -1, -1, -1, -1, 0xffff);
        func_ov06_02285A2C(o, 0);
        func_ov06_022857D4(o, 0);
        o->f1c = 600;
        return;
    case 10000:
        func_ov06_02286090();
        return;
    }
}

/* 0x02285504 */
void func_ov06_02285504(void)
{
    S022851F4 *o = sub_0208245c();
    Cfg02285504 c;
    R02285504 *rc;
    void *v;
    switch (o->f1c) {
    case 0:
        o->f38 = 0;
        o->f39 = 0;
        o->f2c = sub_0204e95c(0x9b, -1, o->f2d);
        sub_02067828();
        o->f1c = 200;
        return;
    case 200:
        switch (o->f30) {
        case 0:
            c.b = 0;
            c.c = 1;
            c.e = 0x20;
            c.f = 0x2a;
            c.g = 0x20;
            c.h = 0x13;
            c.k = sub_02069dc0(1) + 0x40 + sub_02068cd8();
            break;
        case 1:
            c.b = 0;
            c.c = 1;
            c.e = 0xf;
            c.f = 0x15;
            c.g = 0x11;
            c.h = 0x12;
            c.k = sub_02069dc0(1);
            break;
        case 2:
            break;
        }
        c.a = 1;
        c.d = o->f2c;
        c.i = 0;
        c.j = 0;
        c.l = 0xffff;
        c.m = 0xffff;
        c.n = 0;
        o->f2e = sub_0204f510(&c);
        rc = sub_0204fbdc(o->f2e);
        v = o->f24;
        sub_0205014c(0x221, rc->fe * 8 + 0x80, rc->f10 * 8 + 0x3ff, 0xb, 0, 0, 0, 0, o->f2e, 0);
        if (o->f30 == 0) {
            func_ov06_02285C24(o, v);
        }
        func_ov06_02285900(o, v);
        o->f1c = 300;
        return;
    case 300:
        v = o->f28;
        if (v == o->f24) {
            return;
        }
        sub_0204fe74(o->f2e, -1, -1, -1, -1, 0xffff);
        sub_0204ff40(o->f2e);
        func_ov06_02285900(o, v);
        if (o->f30 == 0) {
            func_ov06_02285C24(o, v);
        }
        o->f24 = o->f28;
        return;
    case 600:
        return;
    case 700:
        sub_0204fe74(o->f2e, -1, -1, -1, -1, 0xffff);
        func_ov06_02285C24(o, 0);
        func_ov06_02285900(o, 0);
        o->f1c = 600;
        return;
    case 10000:
        func_ov06_02286138();
        return;
    }
}

/* 0x022857D4 */
void func_ov06_022857D4(S022851F4 *p, void *n)
{
    Rect022857D4 *r;
    Q022857D4 q;
    r = sub_0204fbdc(p->f2e);
    if (n == 0) {
        if (p->f39 != 0) {
            sub_02069fc8(0);
            sub_02069dc8(0);
            p->f39 = 0;
        }
    } else if (p->f39 != 0) {
        sub_0206a030(0, n);
    } else {
        if (p->f30 == 0) {
            q.f4 = 7;
            q.f8 = 3;
        } else {
            q.f4 = 6;
            q.f8 = 2;
        }
        q.a0 = p->f2e;
        q.f2 = 2;
        q.f6 = 2;
        q.fc = n;
        q.f10 = 3;
        q.f12 = 4;
        q.f14 = 5;
        q.f16 = 5;
        q.f18 = 0;
        q.f1a = 0;
        q.f1c = 0;
        q.f1e = 0;
        q.f20 = 0;
        q.f22 = 0;
        q.f24 = r->f2;
        q.f26 = r->f8;
        q.f28 = 2;
        q.f2a = 0;
        q.f2c = 1;
        sub_02069768(0, &q);
        p->f39 = 1;
    }
}

/* 0x02285900 */
void func_ov06_02285900(S022851F4 *p, void *n)
{
    Rect02285900 *r;
    Q02285900 q;
    r = sub_0204fbdc(p->f2e);
    if (n == 0) {
        if (p->f39 != 0) {
            sub_02069fc8(1);
            sub_02069dc8(1);
            p->f39 = 0;
        }
    } else if (p->f39 != 0) {
        sub_0206a030(1, n);
    } else {
        if (p->f30 == 0) {
            q.f4 = 7;
            q.f8 = 3;
        } else {
            q.f4 = 6;
            q.f8 = 2;
        }
        q.a0 = p->f2e;
        q.f2 = 2;
        q.f6 = 2;
        q.fc = n;
        q.f10 = 3;
        q.f12 = 4;
        q.f14 = 5;
        q.f16 = 5;
        q.f18 = 0;
        q.f1a = 0;
        q.f1c = 0;
        q.f1e = 0;
        q.f20 = 0;
        q.f22 = 1;
        q.f24 = r->f2;
        q.f26 = r->f8;
        q.f28 = 2;
        q.f2a = 1;
        q.f2c = 1;
        sub_02069768(1, &q);
        p->f39 = 1;
    }
}

/* 0x02285A2C */
void func_ov06_02285A2C(S022851F4 *o, void *p)
{
    R02285A2C *rc = sub_0204fbdc(o->f2e);
    if (p == 0) {
        if (o->f38 != 0) {
            sub_02068e00(0);
            sub_02068ce0(0);
            o->f38 = 0;
        }
        sub_02050304(o->f2e, 0, 999, 999);
        return;
    }
    if ((sub_02030c20(p) & 0x10) != 0) {
        sub_02050304(o->f2e, 0, rc->fe * 8 + 0x80, rc->f10 * 8 + 0x18);
        if (o->f38 != 0) {
            sub_02068e00(0);
            sub_02068ce0(0);
            o->f38 = 0;
        }
        sub_0203d354(0x10);
        sub_02051724(o->f2e, 0x11, 5, 0xc, 0xc, sub_0203d40c(((P02285A2C *)p)->f1f), sub_02069dc0(1), 2, 0x80);
        sub_0203d3dc();
        return;
    }
    sub_02050304(o->f2e, 0, 999, 999);
    if (o->f38 != 0) {
        sub_02068ecc(0, p);
        return;
    }
    sub_02050304(o->f2e, 0, 999, 999);
    {
        B02285A2C b;
        b.b0 = o->f2e;
        b.h2 = 0x11;
        b.h4 = 3;
        b.w8 = p;
        b.hc = 6;
        b.he = 7;
        b.h12 = 8;
        b.h14 = 8;
        b.h16 = 0;
        b.h18 = 0;
        b.h1a = 0;
        b.h1c = 0;
        b.h1e = 0;
        b.h20 = 0;
        b.h22 = rc->b2;
        b.h24 = rc->f8 + sub_02069dc0(1);
        b.h26 = 2;
        b.h28 = 8;
        sub_020688c0(0, &b);
        o->f38 = 1;
    }
}

/* 0x02285C24 */
void func_ov06_02285C24(S022851F4 *o, void *p)
{
    R02285A2C *rc = sub_0204fbdc(o->f2e);
    if (p == 0) {
        if (o->f38 != 0) {
            sub_02068e00(1);
            sub_02068ce0(1);
            o->f38 = 0;
        }
        sub_02050304(o->f2e, 0, 999, 999);
        return;
    }
    if ((sub_02030c20(p) & 0x10) != 0) {
        sub_02050304(o->f2e, 0, rc->fe * 8 + 0x80, rc->f10 * 8 + 0x18);
        if (o->f38 != 0) {
            sub_02068e00(1);
            sub_02068ce0(1);
            o->f38 = 0;
        }
        sub_0203d354(0x10);
        sub_02051724(o->f2e, 0x11, 5, 0xc, 0xc, sub_0203d40c(((P02285A2C *)p)->f1f), sub_02069dc0(1), 2, 0x80);
        sub_0203d3dc();
        return;
    }
    sub_02050304(o->f2e, 0, 999, 999);
    if (o->f38 != 0) {
        sub_02068ecc(1, p);
        return;
    }
    sub_02050304(o->f2e, 0, 999, 999);
    {
        B02285A2C b;
        b.b0 = o->f2e;
        b.h2 = 0x11;
        b.h4 = 3;
        b.w8 = p;
        b.hc = 6;
        b.he = 7;
        b.h12 = 8;
        b.h14 = 8;
        b.h16 = 0;
        b.h18 = 0;
        b.h1a = 0;
        b.h1c = 0;
        b.h1e = 0;
        b.h20 = 0;
        b.h22 = rc->b2;
        b.h24 = rc->f8 + sub_02069dc0(1);
        b.h26 = 2;
        b.h28 = 9;
        sub_020688c0(1, &b);
        o->f38 = 1;
    }
}

/* 0x02285E1C */
void func_ov06_02285E1C(void)
{
    S02285E1C *o = sub_0208245c();
    E02285E1C *e;
    if (o->f20 > 0) {
        o->f20 = o->f20 - 1;
        return;
    }
    switch (o->f1c) {
    case 0:
        o->f26 = 0;
        o->f30 = 0xffff;
        o->f32 = 0xffff;
        o->f34 = 0xffff;
        o->f28 = 0;
        o->f36 = 0x78;
        o->f38 = 0x30;
        o->f1c = 300;
        return;
    case 300:
        if (o->f2c != o->f28) {
            o->f26 = 4;
            o->f1c = 500;
        }
        return;
    case 500:
        e = o->f2c;
        if (o->f24 == 0) {
            if (e == 0) {
                if (o->f34 != 0xffff) {
                    sub_02061ca8(o->f34);
                    o->f34 = 0xffff;
                    o->f30 = 0xffff;
                }
            } else {
                u16 v = sub_02030698(e->f4);
                if (o->f30 != v) {
                    if (o->f34 != 0xffff) {
                        sub_02061ca8(o->f34);
                    }
                    o->f34 = sub_02060560(v, o->f36, o->f38, 0x10);
                    sub_02066dcc(o->f34, 0);
                    o->f30 = v;
                }
            }
        }
        o->f28 = o->f2c;
        o->f1c = 300;
        return;
    case 10000:
        func_ov06_02285F8C(o);
        return;
    }
}

/* 0x02285F8C */
void func_ov06_02285F8C(S02285E1C *p)
{
    if (p->f24 == 0 && p->f34 != 0xffff) {
        sub_02061ca8(p->f34);
    }
    sub_020823d8(p);
}

/* 0x02285FC4 */
void func_ov06_02285FC4(s32 id)
{
    func_ov06_02286030(sub_02032ae4(id));
}

/* 0x02285FD4 */
void func_ov06_02285FD4(s32 id)
{
    func_ov06_02286060(sub_02032ae4(id));
}

/* 0x02285FE4 */
void func_ov06_02285FE4(s32 a)
{
    Obj02285FE4 *o;
    if (sub_020537c8(0) == 0) {
        return;
    }
    o = sub_02082478(D_02134BDC);
    o->f24 = 0;
    o = sub_02082478(o->f34);
    o->f28 = 0;
    func_ov06_02285FC4(a);
}

/* 0x02286030 */
void func_ov06_02286030(void *a)
{
    S022851F4 *o;
    if (sub_020537c8(0) == 0) {
        return;
    }
    o = sub_02082478(D_02134BDC);
    o->f28 = a;
}

/* 0x02286060 */
void func_ov06_02286060(void *a)
{
    S022851F4 *o;
    if (sub_020537c8(10) == 0) {
        return;
    }
    o = sub_02082478(D_02134BD8);
    o->f28 = a;
}

/* 0x02286090 */
void func_ov06_02286090(void)
{
    S022851F4 *o;
    if (sub_020537c8(0) == 0) {
        return;
    }
    o = sub_02082478(D_02134BDC);
    func_ov06_02285F8C(sub_02082478(o->f34));
    if (o->f39 != 0) {
        sub_02069fc8(0);
        sub_02069dc8(0);
    }
    if (o->f38 != 0) {
        sub_02068e00(0);
        sub_02068ce0(0);
    }
    sub_0202e550(&o->f2e);
    sub_02067c30();
    sub_0204f384(o->f2c);
    sub_020823e8(D_02134BDC);
    D_02134BDC = 0;
    sub_0203d3dc();
    sub_020537b4(0);
}

/* 0x02286138 */
void func_ov06_02286138(void)
{
    S022851F4 *o;
    if (sub_020537c8(10) == 0) {
        return;
    }
    o = sub_02082478(D_02134BD8);
    if (o->f39 != 0) {
        sub_02069fc8(1);
        sub_02069dc8(1);
    }
    if (o->f38 != 0) {
        sub_02068e00(1);
        sub_02068ce0(1);
    }
    sub_0202e550(&o->f2e);
    sub_02067c30();
    sub_0204f384(o->f2c);
    sub_020823e8(D_02134BD8);
    D_02134BD8 = 0;
    sub_0203d3dc();
    sub_020537b4(10);
}

/* 0x022861D4 */
void func_ov06_022861D4(s32 a, u8 b, u8 c, s16 d, s32 e)
{
    Obj022861D4 *o;
    if (sub_020537c8(7) != 0) {
        func_ov06_02286834(a);
        return;
    }
    o = sub_02082320(func_ov06_0228625C, 0x110);
    D_02134BDC = sub_020824b8(o);
    o->f1c = 0;
    o->f20 = 0;
    o->f24 = a;
    o->f28 = 0;
    o->f2c = b;
    o->f2d = c;
    o->f2e = d;
    o->f34 = e;
    sub_020537a0(7);
}

/* 0x0228625C */
void func_ov06_0228625C(void)
{
    Work0228625C *work = sub_0208245c();

    switch (work->state) {
    case 0:
        work->font = sub_0204e8d4(0x9b, -1, work->palBase);
        sub_02067828();
        work->state = 200;
        break;
    case 200: {
        PanelParam0228625C panel;
        WindowParam0228625C win;
        Window0228625C *window;

        win.x = 0;
        win.y = 5;
        win.w = 0xf;
        win.h = 0x15;
        win.unk18 = 0x10;
        win.unk1C = 0x12;
        win.unk24 = sub_02069dc0(0) + 0x40;
        win.unk0 = 0;
        win.font = work->font;
        win.unk20 = 0;
        win.unk22 = 0;
        win.unk26 = 0xffff;
        win.unk28 = 0xffff;
        win.unk2C = 0;
        work->winLeft = sub_0204f510(&win);
        win.x += 0x10;
        win.w = 0x10;
        work->winRight = sub_0204f510(&win);

        window = sub_0204fbdc(work->winLeft);
        panel.bg = work->winLeft;
        panel.x = 2;
        panel.y = 6;
        panel.w = 2;
        panel.h = 2;
        panel.mon = sub_020cdc34(work->party, work->slot);
        panel.palFrame = work->resBase;
        panel.palIcon = work->resBase + 1;
        panel.palMon = work->resBase + 2;
        panel.palGauge = work->palBase + 4;
        panel.priority = 0;
        panel.unk18[0] = 0;
        panel.unk18[1] = 0;
        panel.unk18[2] = 0;
        panel.unk18[3] = 0;
        panel.unk18[4] = 0;
        panel.objX = window->layer;
        panel.objY = window->unk8;
        panel.unk28 = 2;
        panel.flags = 0;
        panel.showStats = 1;
        sub_02069768(0, &panel);

        window = sub_0204fbdc(work->winRight);
        panel.bg = work->winRight;
        panel.x = 1;
        panel.y = 6;
        panel.w = 1;
        panel.h = 2;
        panel.mon = sub_020cdc34(g_021357C8.digimon, work->slot);
        panel.palFrame = work->resBase;
        panel.palIcon = work->resBase + 1;
        panel.palMon = work->resBase + 2;
        panel.palGauge = work->palBase + 4;
        panel.unk18[0] = 0;
        panel.unk18[1] = 0;
        panel.unk18[2] = 0;
        panel.unk18[3] = 0;
        panel.unk18[4] = 0;
        panel.priority = 0;
        panel.objX = window->layer;
        panel.objY = window->unk8;
        panel.unk28 = 2;
        panel.flags = 0;
        panel.showStats = 1;
        sub_02069768(1, &panel);

        window->sprites[0] = sub_0202e4a0(0x167, (s16)((window->x - 1) * 8), (s16)((window->y + 8) * 8), 9, 0, 0, 0, 0);
        window->sprites[1] = sub_0202e4a0(0x166, (s16)((window->x + 9) * 8), (s16)((window->y + 6) * 8 + 0xfe), 9, 0, 0, 0, 0);
        window->sprites[2] = sub_0202e4a0(0x166, (s16)((window->x + 9) * 8), (s16)((window->y + 8) * 8 + 0xfe), 9, 0, 0, 0, 0);
        window->sprites[3] = sub_0202e4a0(0x166, (s16)((window->x + 9) * 8), (s16)((window->y + 10) * 8 + 0xfe), 9, 0, 0, 0, 0);
        window->sprites[4] = sub_0202e4a0(0x166, (s16)((window->x + 9) * 8), (s16)((window->y + 12) * 8 + 0xfe), 9, 0, 0, 0, 0);
        window->sprites[5] = sub_0202e4a0(0x166, (s16)((window->x + 9) * 8), (s16)((window->y + 14) * 8 + 0xfe), 9, 0, 0, 0, 0);
        window->sprites[6] = sub_0202e4a0(0x166, (s16)(window->x * 8), (s16)(window->y * 8 + 0x100), 9, 0, 0, 0, 0);
        window->sprites[7] = sub_0202e4a0(0x166, (s16)(window->x * 8), (s16)(window->y * 8 + 0x100), 9, 0, 0, 0, 0);
        window->sprites[8] = sub_0202e4a0(0x166, (s16)(window->x * 8), (s16)(window->y * 8 + 0x100), 9, 0, 0, 0, 0);
        work->state++;
        break;
    }
    case 201:
        func_ov06_02286834(work->slot);
        work->state = 300;
        break;
    case 300:
        break;
    case 10000:
        func_ov06_022867B8();
        break;
    }
}

/* 0x022867B8 */
void func_ov06_022867B8(void)
{
    Obj022867B8 *o = sub_02082478(D_02134BDC);
    sub_02069fc8(0);
    sub_02069dc8(0);
    sub_02069fc8(1);
    sub_02069dc8(1);
    sub_02067c30();
    sub_0202e550(&o->f30);
    sub_0202e550(&o->f31);
    sub_0204f384(o->f32);
    sub_020823e8(D_02134BDC);
    D_02134BDC = 0;
    sub_0203d3dc();
    sub_020537b4(7);
}

/* 0x02286834 */
void func_ov06_02286834(s32 idx)
{
    O02286834 *o = sub_02082478(D_02134BDC);
    R02286834 *rc = sub_0204fbdc(o->f31);
    E02286834 *a;
    E02286834 *b;
    if (sub_020537c8(7) == 0 || idx == o->f28) {
        return;
    }
    o->f28 = idx;
    o->f24 = idx;
    b = sub_020cdc34(o->f34, idx);
    a = sub_020cdc34(g_021357C8.digimon, o->f24);
    sub_0206a030(0, b);
    sub_0206a030(1, a);
    if (b == 0 || a == 0) {
        sub_0204fe74(o->f31, -1, -1, -1, -1, 0xFFFF);
        sub_02050304(o->f31, 1, 999, 999);
        sub_02050304(o->f31, 2, 999, 999);
        sub_02050304(o->f31, 3, 999, 999);
        sub_02050304(o->f31, 4, 999, 999);
        sub_02050304(o->f31, 5, 999, 999);
        sub_02050304(o->f31, 6, 999, 999);
        sub_02050304(o->f31, 7, 999, 999);
        sub_02050304(o->f31, 8, 999, 999);
        return;
    }
    if (a->f48 > b->f48) {
        sub_0207c37c(rc->b2f, (rc->w + 10) * 8, (rc->h + 6) * 8 - 2);
    } else {
        sub_0207c37c(rc->b2f, 999, 999);
    }
    if (a->f4a > b->f4a) {
        sub_0207c37c(rc->b30, (rc->w + 10) * 8, (rc->h + 8) * 8 - 2);
    } else {
        sub_0207c37c(rc->b30, 999, 999);
    }
    if (a->f4c > b->f4c) {
        sub_0207c37c(rc->b31, (rc->w + 10) * 8, (rc->h + 10) * 8 - 2);
    } else {
        sub_0207c37c(rc->b31, 999, 999);
    }
    if (a->f4e > b->f4e) {
        sub_0207c37c(rc->b32, (rc->w + 10) * 8, (rc->h + 12) * 8 - 2);
    } else {
        sub_0207c37c(rc->b32, 999, 999);
    }
    if (a->f52 > b->f52) {
        sub_0207c37c(rc->b33, (rc->w + 10) * 8, (rc->h + 14) * 8 - 2);
    } else {
        sub_0207c37c(rc->b33, 999, 999);
    }
    if (a->f40 > b->f40) {
        sub_0207c37c(rc->b34, rc->w * 8 + 0x34, rc->h * 8 + 0x20);
    } else {
        sub_0207c37c(rc->b34, 999, 999);
    }
    if (a->f46 > b->f46) {
        sub_0207c37c(rc->b35, rc->w * 8 + 0x6C, rc->h * 8 + 0x20);
    } else {
        sub_0207c37c(rc->b35, 999, 999);
    }
    if (a->f76 > b->f76) {
        sub_0207c37c(rc->b36, rc->w * 8 + 0x73, rc->h * 8 + 0x12);
    } else {
        sub_0207c37c(rc->b36, 999, 999);
    }
}
