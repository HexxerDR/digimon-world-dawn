/* arm9 0x0207D54C-0x02080548, 75 functions (-ipa file). From src/arm9/func_<ADDR>.c; 0207D9BC written from the ROM. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_g.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/globals_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_d.h"
#include "shared/arm9_lib_e.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "shared/globals.h"
#include "shared/heap.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/globals_d.h"
#include "shared/globals_e.h"
#include "shared/globals_f.h"
#include "shared/globals_g.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/structs_e.h"

/* one entry of a callback list: 0 ends the list, -1 is a free entry */
typedef struct Entry {
    s32 update;                                 /* address of a function (void (*)(Entry *, void *)) */
    void (*destroy)(struct Entry *, void *);
    void *buffer;
    u32 flags;
} Entry;
typedef void (*EntryFn)(Entry *, void *);

/* NitroSystem's NNSG2dPaletteData layout (fmt, bExtendedPlt, szByte, pRawData). */
typedef struct {
    u32 fmt;
    s32 bExtendedPlt;
    u32 szByte;
    void *pRawData;
} PalData;
typedef struct {
    u8 pad0[0x10];
    u32 size;
    void *data;
} Chars;
/* NitroSystem's NNSG2dScreenData layout */
typedef struct {
    u16 width;
    u16 height;
    u16 colorMode;
    u16 format;
    u32 size;
    u16 data[1];
} Screen;
/* one background's three files and their unpacked data */
typedef struct {
    void *paletteFile;
    void *charFile;
    void *screenFile;
    PalData *palette;
    Chars *chars;
    Screen *screen;
} Gfx;
/* request of 02049F5C (copy to video memory) */
typedef struct {
    u16 flags;
    void *src;
    u8 *dest;
    s16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    u16 size;
} CopyReq;
/* request of 0204A3A4 / 0204A3D0 (map to video memory) */
typedef struct {
    u8 b0;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    s16 hc;
    s16 he;
    s16 h10;
    u16 *w14;
    s16 h18;
    s16 h1a;
} Cfg;
typedef struct {
    u32 flags;     /* 0x00 */
    u16 unk4;
    u8 unk6[4];
    u16 unkA;
    u16 unkC;
    u8 unkE[4];
    s16 width;     /* 0x12 */
    s16 height;    /* 0x14 */
    u8 unk16[6];
    void *unk1C;
    void *unk20;
    u8 unk24[4];
} TextWindow;

/* Round dial: turns with the stylus, then rolls on to the nearest notch. Angles are 0..255. */
typedef struct Dial {
    u8 unk0[0x1C];
    u16 unk1C;     /* 0x1C */
    u8 dragging;   /* 0x1E */
    u8 rolling;    /* 0x1F */
    s16 startX;    /* 0x20 */
    s16 startY;    /* 0x22 */
    s16 startDist; /* 0x24 */
    s16 startArg;  /* 0x26 */
    s16 oldAngle;  /* 0x28 */
    s16 centerX;   /* 0x2A */
    s16 centerY;   /* 0x2C */
    s16 outer;     /* 0x2E */
    s16 inner;     /* 0x30 */
    s16 angle;     /* 0x32 */
    s16 count;     /* 0x34 */
    s16 step;      /* 0x36 */
    s16 unk38;
    s16 selected;  /* 0x3A */
    s16 shake;     /* 0x3C */
    u8 shakeTime;  /* 0x3E */
    u8 pressed;    /* 0x3F */
} Dial;
/* settings of a new dial */
typedef struct {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    s16 hc;
} DialInit;

/* the task of 0207EDF4: frees the block it was given */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);
    u8 pad14[8];
    void *block;    /* 0x1c */
} FreeTask;
typedef struct {
    u32 w0;
    u32 w4;
    u8 d8[1];
} MapArg;
/* the task of 0207FD7C */
typedef struct {
    u8 pad0[0x10];
    void (*onEnd)(void);
    u8 pad14[8];
    Gfx *gfx;       /* 0x1c: two */
    u16 state;      /* 0x20 */
    u8 pad22[2];
    MapArg *arg;    /* 0x24 */
    s32 w28;
    s32 w2c;
} MapTask;

typedef struct { u32 w[32]; } Blk7E194;
typedef struct { u16 key; u16 b; u16 c; } Ent;

void func_arm9_0207D83C(s32 a);
void func_arm9_0207DA60(u16 *src, u16 *dst, u16 *out, u16 *cnt);
void func_arm9_0207E16C(void);
void func_arm9_0207E194(void);
u32 func_arm9_0207E2E4(void *a, PalData *p);
void func_arm9_0207E45C(void);
void func_arm9_0207E478(Dial *d);
s32 func_arm9_0207E918(Dial *o);
void func_arm9_0207E99C(s32 h, s16 b);
s32 func_arm9_0207EA3C(s16 a, s16 b);
Dial *func_arm9_0207EB8C(s32 a);
void func_arm9_0207EBD4(s32 h);
void func_arm9_0207EDF4(void);
s8 func_arm9_0207EE60(void);
s8 func_arm9_0207EE70(void);
void func_arm9_0207EE80(void);
void func_arm9_0207F1D0(Gfx *o, s32 k, u16 idx, u16 p3, s16 p4, s16 a8, s16 aa, s16 ac, s16 ae, s16 a10, s16 a18, s16 a1a);
void func_arm9_0207F324(Gfx *o, s32 k, s32 idx, s32 p3, s16 p4, s16 a8, s16 aa, s16 ac, s16 ae, s16 a10, s16 a18, s16 a1a);
void func_arm9_0207F158(void *a, s32 b, u16 c, u16 d);
void func_arm9_0207F194(void *a, s32 b, s32 c, s32 d);
void func_arm9_0207F990(Gfx *o);
void func_arm9_0207FA24(void);
void func_arm9_0207FCD8(void);
void func_arm9_0207FD20(MapTask *s);
void func_arm9_0207FD7C(void);
void func_arm9_02080100(void);
u32 *func_arm9_02080244(const char *path, s32 b);
u16 func_arm9_020804BC(u16 a, u16 *p);
/* NitroSDK mi_uncompress.h */
static inline void Uncomp(u32 *h, void *dst)
{
    switch (*h & 0xf0) {
    case 0x10:
        sub_02007788(h, dst);
        break;
    case 0x20:
        sub_02007860(h, dst);
        break;
    case 0x30:
        sub_02007938(h, dst);
        break;
    }
}
/* NitroSDK os_system.h */
static inline u16 OS_EnableIrq(void)
{
    u16 ime = reg_OS_IME;
    reg_OS_IME = 1;
    return ime;
}
/* own data */
/* The variables of the maps, 0218A478 to 0218EA0B (lo). The sister game has the same variables in one run, sorted by
 * size (021AB79C to 021B3D67), so they are one file's. With -ipa file the compiler sorts by size too, but puts only the
 * words this file uses itself into one section (0218A480 to 0218A867, reached from 0218A480 in 0207D87C, 0207ED64,
 * 0207EDAC, 0207FC20); a byte array, and a variable that only other files use, gets a section of its own. That gives the
 * two runs of the ROM. The order of definitions of equal size is ONE of several that give the ROM's places
 * (UNDECIDABLE which one the original had; found with a search script; allowed, only for this file). */
s32 D_0218A8AC[8];         /* main screen, used by ov00_02200578 only */
s32 D_0218A8EC[8];          /* sub screen, the same */
u8 D_0218A47C[2];           /* bit array, set and tested bit by bit in 0207D83C, 0207D850, 0207D864 */
u8 D_0218A8CC[0x20];        /* only cleared, 0207E194 */
u8 D_0218A88C[0x20];        /* only cleared, 0207E194 */
MapConfig *D_0218A868;      /* main screen */
MapConfig *D_0218A86C;      /* sub screen */
s32 D_0218A490[4];          /* task ids of the dials, -1 = none */
/* Each 0x80 bytes. ov02_02250650 uses them as eight entries of 0x10 bytes, ov01_021fc2a8 the first word as a pointer
 * (globals_b.h). UNDECIDABLE: the element type of the definition; no function of this file uses them, and the two overlays use
 * different types. */
u32 D_0218A98C[0x20];
u32 D_0218A90C[0x20];
u8 data_ov02_0218A478;      /* used by ov02_02250650 only */
s32 D_0218A48C;             /* only cleared, 0207E194 */
s32 D_0218A488;             /* id of the task in 0218A484 */
MapTask *D_0218A484;
s32 D_0218A480;             /* only cleared, 0207E194 */
u8 data_0218CA0C[2][0x1000]; /* main screen */
u8 D_0218AA0C[2][0x1000];   /* sub screen */
BgScroll data_ov02_0218A870; /* used by ov01 and ov02 only */
Blk7E194 D_0218A7E8;
Blk7E194 D_0218A768;
Blk7E194 D_0218A6E8;
Blk7E194 D_0218A668;
Blk7E194 D_0218A5E8;
Blk7E194 D_0218A568;
MapScroll D_0218A504;       /* sub screen */
MapScroll D_0218A4A0;       /* main screen */

typedef void *(*const ScrBaseFn)(void);

/* 96 entries, searched by key in 0208020C */
Ent D_02126D38[96] = {
    { 0x55, 8, 0 }, { 0x58, 0, 8 }, { 0x59, 0, 12 }, { 0x5e, 0, 8 },
    { 0x6d, 0, 16 }, { 0x81, 0, 16 }, { 0x9a, 0, 16 }, { 0xa3, 0, 8 },
    { 0xa8, 0, 16 }, { 0xb0, 8, 0 }, { 0xc1, 0, 8 }, { 0xc2, 0, 8 },
    { 0xc3, 0xfff8, 8 }, { 0xc4, 0, 16 }, { 0xc9, 0, 16 }, { 0xcc, 10, 0 },
    { 0xcf, 0, 8 }, { 0xd0, 0, 8 }, { 0xd7, 0, 8 }, { 0xd8, 0, 8 },
    { 0xe2, 0, 12 }, { 0xe6, 0, 8 }, { 0xea, 0, 8 }, { 0xed, 0, 16 },
    { 0xef, 0xfff0, 0 }, { 0xf3, 0, 12 }, { 0xfa, 16, 24 }, { 0xff, 0, 16 },
    { 0x100, 0, 8 }, { 0x101, 0, 8 }, { 0x103, 0, 8 }, { 0x104, 0, 16 },
    { 0x106, 0, 16 }, { 0x10a, 0, 8 }, { 0x110, 0, 8 }, { 0x114, 0, 20 },
    { 0x117, 0, 8 }, { 0x118, 0, 48 }, { 0x11b, 0xfff8, 0 }, { 0x11d, 0, 12 },
    { 0x11e, 0, 20 }, { 0x11f, 0xfff8, 8 }, { 0x129, 0, 8 }, { 0x12a, 0, 32 },
    { 0x12b, 0, 16 }, { 0x130, 8, 0 }, { 0x131, 0, 8 }, { 0x133, 0, 8 },
    { 0x138, 8, 8 }, { 0x139, 0, 16 }, { 0x13a, 0, 16 }, { 0x13c, 0xfff8, 16 },
    { 0x13d, 0xfff8, 16 }, { 0x13f, 0, 8 }, { 0x140, 0, 8 }, { 0x142, 0, 24 },
    { 0x143, 0, 24 }, { 0x146, 0, 40 }, { 0x147, 0, 16 }, { 0x149, 0, 8 },
    { 0x14c, 8, 0 }, { 0x14d, 16, 0 }, { 0x14e, 0, 16 }, { 0x150, 0, 8 },
    { 0x152, 0, 8 }, { 0x154, 0, 40 }, { 0x157, 0, 16 }, { 0x159, 8, 8 },
    { 0x15d, 0, 16 }, { 0x15e, 0, 16 }, { 0x160, 0, 24 }, { 0x163, 0, 24 },
    { 0x164, 0, 16 }, { 0x166, 0, 16 }, { 0x168, 0, 40 }, { 0x16b, 4, 4 },
    { 0x16f, 0, 12 }, { 0x170, 0, 24 }, { 0x171, 0, 16 }, { 0x172, 0, 24 },
    { 0x175, 0, 16 }, { 0x176, 0, 4 }, { 0x177, 0xfff8, 4 }, { 0x178, 0, 16 },
    { 0x179, 0, 32 }, { 0x17d, 0, 8 }, { 0x17e, 0, 12 }, { 0x17f, 0, 16 },
    { 0x180, 0, 16 }, { 0x181, 0, 16 }, { 0x182, 0, 8 }, { 0x183, 0, 8 },
    { 0x184, 0, 16 }, { 0x189, 0, 16 }, { 0x18e, 0, 24 }, { 0x0, 0, 0 },
};

/* NitroSDK gx.h */
static inline void GX_SetDispSelect(s32 sel)
{
    reg_GX_POWCNT = (reg_GX_POWCNT & ~0x8000) | (sel << 15);
}
static inline void GX_SetOBJVRamModeChar(s32 mode)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x00300010) | mode;
}
static inline void GXS_SetOBJVRamModeChar(s32 mode)
{
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x00300010) | mode;
}
static inline void GX_SetBGScrOffset(s32 offset)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x38000000) | (offset << 27);
}
static inline void GX_SetBGCharOffset(s32 offset)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x07000000) | (offset << 24);
}
/* 0x0207D54C */
void func_arm9_0207D54C(Entry *p, u32 n)
{
    u32 i;
    if (p == 0) {
        return;
    }
    i = 0;
    if (i < n) {
        for (; i < n; i++) {
            p->destroy = 0;
            p->buffer = 0;
            p->update = -1;
            p->flags = 0;
            p++;
        }
    }
    p->update = 0;
    p->destroy = 0;
    p->buffer = 0;
    p->flags = 0;
}

/* 0x0207D5A4 */
s32 func_arm9_0207D5A4(Entry *n, void *fn, Entry **b, void **c, s32 d, EntryFn e)
{
    void *r4;
    u32 t;
    s32 v;
    s32 m = -1;
    if (n != 0) {
        v = n->update;
        while (v != m) {
            if (v == 0) {
                return 0;
            }
            n++;
            v = n->update;
        }
        if (c != 0 && d != 0) {
            r4 = sub_020c6d68(g_0218EA0C, d, 4);
            if (r4 != 0) {
                sub_020807b4();
            }
            if (sub_0202a5f4() != 0) {
                t = sub_020807f4();
                if (t <= g_0218EA10) {
                    t = g_0218EA10;
                }
                g_0218EA10 = t;
            }
            if (r4 == 0) {
                return 0;
            }
            n->buffer = r4;
            *c = r4;
        } else {
            n->buffer = 0;
        }
        n->update = (s32)fn;
        n->destroy = e;
        if (b != 0) {
            *b = n;
        }
    }
    return 1;
}

/* 0x0207D67C */
s32 func_arm9_0207D67C(Entry *p)
{
    void *s;

    if (p != 0 && p->update != 0) {
        do {
            if (p->update != -1) {
                if (p->destroy != 0) {
                    p->destroy(p, p->buffer);
                    p->destroy = 0;
                }
                s = p->buffer;
                if (s != 0) {
                    HeapFree(s);
                }
                p->buffer = 0;
                p->update = -1;
            }
            p++;
        } while (p->update != 0);
    }
    return 1;
}

/* 0x0207D704 */
s32 func_arm9_0207D704(Entry *p)
{
    EntryFn f;
    if (p != 0 && (f = (EntryFn)p->update) != 0) {
        do {
            if (f != (EntryFn)-1 && (p->flags & 1) == 0) {
                f(p, p->buffer);
            }
            p++;
            f = (EntryFn)p->update;
        } while (f != 0);
    }
    return 1;
}

/* 0x0207D750 */
void func_arm9_0207D750(Entry *p)
{
    void *o;
    if (p == 0) {
        return;
    }
    if (p->destroy != 0) {
        p->destroy(p, p->buffer);
        p->destroy = 0;
    }
    o = p->buffer;
    if (o != 0) {
        HeapFree(o);
    }
    p->buffer = 0;
    p->update = -1;
}

/* 0x0207D7B4 */
void func_arm9_0207D7B4(void)
{
    sub_02049acc();
    sub_02049a70();
    sub_0202a610(5);
    sub_020dbf34(2, 4);
    sub_020dc018(6, 0);
    sub_020dbf34(0, 0);
    sub_02003a04(1);
    sub_02000f44(1);
    OS_EnableIrq();
    sub_02006b70();
    sub_02049a58();
    sub_02049a88();
}

/* 0x0207D820 */
void func_arm9_0207D820(void)
{
    sub_0202a610(2);
    sub_0202a610(9);
    func_ov11_022A4EF4();
}

/* 0x0207D83C */
void func_arm9_0207D83C(s32 a) {
    sub_0202bd2c(a, D_0218A47C);
}

/* 0x0207D850 */
void func_arm9_0207D850(s32 a) {
    sub_0202bd68(a, D_0218A47C);
}

/* 0x0207D864 */
u8 func_arm9_0207D864(s32 p0)
{
    return sub_0202bdac(p0, D_0218A47C);
}

/* 0x0207D87C */
void func_arm9_0207D87C(void)
{
    D_02134BE4 = 0xffff;
    D_02134BEA = 0xffff;
    D_02134BE8 = 0xffff;
    D_02134BE6 = 0xffff;
    D_02134BE2 = 0xffff;
    D_0218A4A0.task = -1;
    D_0218A504.task = -1;
    func_arm9_0207EE80();
    func_arm9_0207E16C();
    sub_02075124();
    sub_0205ad1c();
    sub_0207a51c();
    sub_02067810();
    sub_0205ec4c();
    __clear(D_0218A47C, sizeof(D_0218A47C));
    sub_0206018c();
    sub_02077480();
    sub_0205faf0();
    sub_0205a710();
}

/* 0x0207D91C */
void func_arm9_0207D91C(s32 bg, PalData *pal)
{
    if (bg <= 3) {
        sub_0204cba0(0x100, (u32)(pal->szByte << 0xF) >> 0x10, pal->pRawData);
        return;
    }
    sub_0204cbb4(0x100, (u32)(pal->szByte << 0xF) >> 0x10, pal->pRawData);
}

/* 0x0207D958 */
void func_arm9_0207D958(s32 idx, Chars *src, s32 off, s32 h)
{
    static ScrBaseFn D_0211BA08[8] = { sub_02002500, sub_020024ac, sub_02002434, sub_0200238c,
                                       sub_020024e0, sub_0200248c, sub_020023ec, sub_0200233c };
    CopyReq blk = {0};
    blk.src = src->data;
    blk.dest = D_0211BA08[idx]();
    blk.dest = blk.dest + off;
    blk.size = h;
    sub_02049f5c(&blk);
}

/* 0x0207D9BC */
/* No C in src (the log took the entry for a fragment): written here from the ROM. The two halfwords are the 8th and 9th
 * parameter; nothing here reads the others except scr. */
void func_arm9_0207D9BC(s32 a, Screen *scr, s32 c, s32 d, void *dst, s32 f, s32 g, u16 w, u16 cnt)
{
    void *p;
    u32 t;

    p = sub_020c6d68(g_0218EA0C, scr->size, -8);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        t = sub_020807f4();
        if (t <= g_0218EA10) {
            t = g_0218EA10;
        }
        g_0218EA10 = t;
    }
    func_arm9_0207DA60(scr->data, p, &w, &cnt);
    scr->width = w;
    sub_0200745c(p, scr->data, scr->size);
    HeapFree(p);
}

/* 0x0207DA60 */
void func_arm9_0207DA60(u16 *src, u16 *dst, u16 *out, u16 *cnt)
{
    u16 n2;
    u16 n3;
    u16 n1;
    u16 *p1;
    u16 *p2;
    u16 *p3;
    u32 i;
    u32 j;
    u32 row;

    n2 = 0;
    p2 = 0;
    p3 = 0;
    n1 = 0;
    n3 = 0;
    p1 = src + 0x400;
    if (*cnt > 0x20) {
        p2 = p1 + 0x400;
        p3 = p2 + 0x400;
        n1 = 0x20;
        for (i = 0; (s32)i < 0x20; i++) {
            if (p2[i] == 0) {
                n2 = (u16)i;
                break;
            }
        }
        if (i == 0x20) {
            n2 = 0x20;
        }
        for (i = 0; (s32)i < 0x20; i++) {
            if (p3[i] == 0) {
                n3 = (u16)i;
                break;
            }
        }
        if (i == 0x20) {
            n3 = 0x20;
        }
    } else {
        for (i = 0; (s32)i < 0x20; i++) {
            if (p1[i] == 0) {
                n1 = (u16)i;
                break;
            }
        }
        if (i == 0x20) {
            n1 = 0x20;
        }
    }
    for (row = 0; (s32)row < 0x20; row++) {
        for (j = 0; (s32)j < 0x20; j++) {
            *dst++ = *src++;
        }
        if (p1 != 0) {
            for (j = 0; (s32)j < (s32)n1; j++) {
                *dst++ = *p1++;
            }
            p1 += 0x20 - n1;
        }
        if (p2 != 0) {
            for (j = 0; (s32)j < (s32)n2; j++) {
                *dst++ = *p2++;
            }
            p2 += 0x20 - n2;
        }
        if (p3 != 0) {
            for (j = 0; (s32)j < (s32)n3; j++) {
                *dst++ = *p3++;
            }
            p3 += 0x20 - n3;
        }
    }
    *out = n1 + n2 + n3 + 0x20;
}

/* 0x0207DBFC */
void *func_arm9_0207DBFC(const char *path)
{
    u8 buf[0x48];
    void *r = 0;
    s32 n;
    u32 u;

    sub_0200ae30(buf);
    if (sub_0200aae0(buf, path) != 0) {
        n = *(s32 *)(buf + 0x28) - *(s32 *)(buf + 0x24);
        r = sub_020c6d68(g_0218EA0C, n, -8);
        if (r != 0) {
            sub_020807b4();
        }
        if (sub_0202a5f4() != 0) {
            u = sub_020807f4();
            if (u <= g_0218EA10) {
                u = g_0218EA10;
            }
            g_0218EA10 = u;
        }
        if (n != sub_0200a95c(buf, r, n)) {
            HeapFree(r);
            r = 0;
        }
        sub_0200aa98(buf);
    }
    return r;
}

/* 0x0207DCD0 */
s32 func_arm9_0207DCD0(const char *path, void *dst)
{
    u8 buf[0x48];
    s32 n;
    sub_0200ae30(buf);
    n = 0;
    if (sub_0200aae0(buf, path) != 0) {
        n = *(s32 *)(buf + 0x28) - *(s32 *)(buf + 0x24);
        sub_0200a95c(buf, dst, n);
        sub_0200aa98(buf);
    }
    return n;
}

/* 0x0207DD30 */
u32 func_arm9_0207DD30(void **out, const char *path)
{
    u32 *h;
    u32 size;
    void *mem;
    u32 t;

    h = func_arm9_0207DBFC(path);
    if (h == 0) {
        return 0;
    }
    size = ((*h >> 8) + 0xf) & ~0xf;
    mem = sub_020c6d68(g_0218EA0C, size, 0x10);
    if (mem != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        t = sub_020807f4();
        if (t <= g_0218EA10) {
            t = g_0218EA10;
        }
        g_0218EA10 = t;
    }
    *out = mem;
    if (*out == 0) {
        HeapFree(h);
        return 0;
    }
    Uncomp(h, *out);

    HeapFree(h);
    return size;
}

/* 0x0207DE44 */
u32 func_arm9_0207DE44(void **out, const char *path)
{
    u32 *h;
    u32 size;
    void *mem;
    u32 t;

    h = func_arm9_0207DBFC(path);
    if (h == 0) {
        return 0;
    }
    size = ((*h >> 8) + 0xf) & ~0xf;
    mem = sub_020c6d68(g_0218EA0C, size, -16);
    if (mem != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        t = sub_020807f4();
        if (t <= g_0218EA10) {
            t = g_0218EA10;
        }
        g_0218EA10 = t;
    }
    *out = mem;
    if (*out == 0) {
        HeapFree(h);
        return 0;
    }
    switch (*h & 0xf0) {
    case 0x10:
        sub_02007788(h, *out);
        break;
    case 0x20:
        sub_02007860(h, *out);
        break;
    case 0x30:
        sub_02007938(h, *out);
        break;
    }
    HeapFree(h);
    return size;
}

/* 0x0207DF58 */
void func_arm9_0207DF58(s8 *d, s8 *a, s8 *b)
{
    s32 i;
    s32 c;
    i = 0;
    for (;;) {
        c = *a;
        if (c == 0) {
            break;
        }
        d[i] = c;
        a++;
        i++;
    }
    for (;;) {
        c = *b;
        if (c == 0) {
            break;
        }
        d[i] = c;
        b++;
        i++;
    }
    d[i] = 0;
}

/* 0x0207DF98 */
void func_arm9_0207DF98(u16 *pal, s32 start, s32 end, u16 col) {
    u16 pr = col & 0x1f;
    u16 pg = (col & 0x3e0) >> 5;
    u16 pb = (col & 0x7c00) >> 10;
    s32 i;

    for (i = start; i <= end; i++) {
        u16 c = pal[i];
        u16 r = c & 0x1f;
        u16 g = (c & 0x3e0) >> 5;
        u16 b = (c & 0x7c00) >> 10;

        r += pr;
        g += pg;
        b += pb;
        if (r >= 0x1f) {
            r = 0x1f;
        }
        if (g >= 0x1f) {
            g = 0x1f;
        }
        if (b >= 0x1f) {
            b = 0x1f;
        }
        pal[i] = r | (g << 5) | (b << 10);
    }
}

/* 0x0207E050 */
void func_arm9_0207E050(u16 *pal, s32 start, s32 end, u16 sub) {
    s16 pr = sub & 0x1f;
    s16 pg = (sub & 0x3e0) >> 5;
    s16 pb = (sub & 0x7c00) >> 10;
    s32 i;

    for (i = start; i <= end; i++) {
        u16 c = pal[i];
        u16 r = c & 0x1f;
        u16 g = (c & 0x3e0) >> 5;
        u16 b = (c & 0x7c00) >> 10;

        r -= pr;
        g -= pg;
        b -= pb;
        if (r < -1) {
            r = 0;
        }
        if (g < -1) {
            g = 0;
        }
        if (b < -1) {
            b = 0;
        }
        pal[i] = r | (g << 5) | (b << 10);
    }
}

/* 0x0207E10C */
void func_arm9_0207E10C(u8 *src, u8 *dst, u8 add, u32 n)
{
    u32 i = 0;
    if (i < n) {
        do {
            u8 b = *src;
            u8 lo, hi;
            i++;
            lo = b & 0xf;
            hi = b >> 4;
            *dst = lo;
            if (lo != 0) {
                *dst = *dst + add;
            }
            dst[1] = hi;
            if (hi != 0) {
                dst[1] = dst[1] + add;
            }
            dst += 2;
            src = src + 1;
        } while (i < n);
    }
}

/* 0x0207E16C */
void func_arm9_0207E16C(void)
{
    FreeTask *p;

    p = sub_02082320(func_arm9_0207E194, 0x101);
    p->onEnd = 0;
    func_arm9_0207E194();
}

/* 0x0207E194 */
void func_arm9_0207E194(void)
{
    sub_0201a154(D_0218A88C, 0, 0x20);
    __clear(&D_0218A7E8, 0x80);
    __clear(&D_0218A768, 0x80);
    __clear(&D_0218A6E8, 0x80);
    D_0218A48C = 0;
    sub_0201a154(D_0218A8CC, 0, 0x20);
    __clear(&D_0218A668, 0x80);
    __clear(&D_0218A5E8, 0x80);
    __clear(&D_0218A568, 0x80);
    D_0218A480 = 0;
}

/* 0x0207E2E4 */
u32 func_arm9_0207E2E4(void *a, PalData *p)
{
    u16 *r = 0;
    s32 m;
    if (sub_020c7a80(a, &r) != 0) {
        m = 0x10;
        if (p->fmt == 4) {
            m = 0x100;
        }
        return *r * m * 2;
    }
    return p->szByte;
}

/* 0x0207E33C */
void func_arm9_0207E33C(void) {
    s32 i = 0;
    do {
        D_0218A490[i] = -1;
        i = i + 1;
    } while (i < 4);
}

/* 0x0207E360 */
s32 func_arm9_0207E360(DialInit *in)
{
    s32 *p = 0;
    s32 i;
    Dial *o;

    for (i = 0; i < 4; i++) {
        if (D_0218A490[i] == -1) {
            p = &D_0218A490[i];
            break;
        }
    }
    if (p == 0) {
        return -1;
    }
    o = sub_02082320(func_arm9_0207E45C, 0xf00b);
    *p = sub_020824b8(o);
    o->unk1C = 0;
    o->dragging = 0;
    o->rolling = 0;
    o->startY = 0;
    o->startX = 0;
    o->startDist = 0;
    o->startArg = 0;
    o->oldAngle = 0;
    o->centerX = in->h0;
    o->centerY = in->h2;
    o->outer = in->h4;
    o->inner = in->h6;
    o->angle = 0;
    o->count = in->ha;
    o->step = 0x100 / in->ha;
    o->unk38 = in->h8;
    o->shakeTime = 0;
    o->shake = 0;
    o->pressed = 0;
    func_arm9_0207E99C(*p, in->hc);
    return *p;
}

/* 0x0207E450 */
void func_arm9_0207E450(s32 h)
{
    func_arm9_0207EBD4(h);
}

/* 0x0207E45C */
void func_arm9_0207E45C(void)
{
    Dial *p = sub_0208245c();
    if (p->unk1C == 0) {
        func_arm9_0207E478(p);
    }
}

/* 0x0207E478 */
void func_arm9_0207E478(Dial *d)
{
    s32 x = -1;
    s32 y = -1;
    s32 dist;
    s32 i;
    s32 found;
    s16 pos;

    if (d->shakeTime) {
        d->shakeTime++;
        if (d->shakeTime % 3) {
            d->shake *= -1;
        }
        if (d->shakeTime >= 12) {
            d->shakeTime = 0;
            d->shake = 0;
            d->rolling = 0;
        }
    }
    if (d->rolling == 1) {
        found = 0;
        d->angle %= 256;
        pos = (d->angle + d->step / 2) % 256;
        for (i = 0; i < d->count; i++) {
            if (d->step * i <= pos && d->step * i + d->step / 2 > pos) {
                d->angle += 4;
                if ((d->angle + d->step / 2) % 256 >= d->step * i + d->step / 2) {
                    d->angle = d->step * i;
                    d->shakeTime = 1;
                    d->shake = 1;
                }
                found = 1;
                break;
            } else if (d->step * i + d->step / 2 < pos && d->step * (i + 1) > pos) {
                d->angle -= 4;
                if ((d->angle + d->step / 2) % 256 <= d->step * i + d->step / 2) {
                    d->angle = d->step * i;
                    d->shakeTime = 1;
                    d->shake = 1;
                }
                found = 1;
                break;
            }
        }
        if (!found) {
            d->rolling = 0;
        }
        d->angle %= 256;
        if (d->angle < 0) {
            d->angle += 256;
        }
    }
    if (sub_0208115c()) {
        d->rolling = 1;
        d->dragging = 0;
        d->pressed = 0;
        d->selected = func_arm9_0207E918(d);
        return;
    }
    if (sub_0208113c()) {
        x = (s16)sub_0208118c();
        y = (s16)sub_0208119c();
    }
    dist = 256.0f * sub_020287b0(((float)x - (float)d->centerX) * ((float)x - (float)d->centerX)
                                 + ((float)y - (float)d->centerY) * ((float)y - (float)d->centerY));
    if (d->inner >= dist / 256 || dist / 256 >= d->outer) {
        d->dragging = 0;
        if (sub_0208114c()) {
            d->pressed = 1;
        }
        d->selected = func_arm9_0207E918(d);
        return;
    }
    if (d->pressed == 1) {
        d->selected = func_arm9_0207E918(d);
        return;
    }
    if (!d->dragging) {
        d->rolling = 0;
        d->dragging = 1;
        d->startX = x;
        d->startY = y;
        d->startDist = dist;
        d->startArg = func_arm9_0207EA3C(((y - d->centerY) << 16) / dist, ((x - d->centerX) << 16) / dist);
        d->oldAngle = d->angle;
        return;
    }
    d->angle = d->oldAngle
               + (d->startArg
                  - func_arm9_0207EA3C(((y - d->centerY) << 16) / dist, ((x - d->centerX) << 16) / dist));
    d->angle %= 256;
    if (d->angle < 0) {
        d->angle += 256;
    }
    d->selected = func_arm9_0207E918(d);
}

/* 0x0207E8E0 */
Dial *func_arm9_0207E8E0(s32 h)
{
    return func_arm9_0207EB8C(h);
}

/* 0x0207E8EC */
s16 func_arm9_0207E8EC(s32 h) {
    Dial *o = func_arm9_0207EB8C(h);
    if (o == 0) {
        return 0;
    }
    return (s16)(o->angle + o->shake);
}

/* 0x0207E918 */
s32 func_arm9_0207E918(Dial *o)
{
    s32 a;
    s32 t;
    s32 r;
    s32 h;

    a = o->step;
    t = (s16)((s16)(o->angle + a / 2) % 256);
    if (o != 0) {
        r = o->angle % a;
        h = o->unk38 / 2;
        if (r <= h || r >= a - h) {
            return (s16)(t / a);
        }
        return -1;
    }
    return -1;
}

/* 0x0207E99C */
void func_arm9_0207E99C(s32 h, s16 b)
{
    Dial *p;
    s16 q;
    p = func_arm9_0207EB8C(h);
    if (p == 0) {
        return;
    }
    q = (s16)(b * p->step);
    p->angle = q % 0x100;
    p->selected = b;
}

/* 0x0207E9D8 */
void func_arm9_0207E9D8(s32 a, s32 d)
{
    Dial *o = func_arm9_0207EB8C(a);
    if (o == 0) {
        return;
    }
    o->angle = o->angle + d;
    if (o->angle < 0) {
        o->angle = o->angle + 0x100;
    }
    o->angle = o->angle % 256;
    o->selected = func_arm9_0207E918(o);
}

/* 0x0207EA2C */
s16 func_arm9_0207EA2C(s32 h)
{
    return func_arm9_0207EB8C(h)->selected;
}

/* 0x0207EA3C */
s32 func_arm9_0207EA3C(s16 a, s16 b)
{
    s32 i;

    if (a >= 0) {
        if (b >= 0) {
            for (i = 0; i <= 0x40; i++) {
                if (b >= data_02100B08[i] && a <= data_02100D08[i]) {
                    return (s16)i;
                }
            }
        } else if (b < 0) {
            for (i = 0x40; i <= 0x80; i++) {
                if (b >= data_02100B08[i] && a >= data_02100D08[i]) {
                    return (s16)i;
                }
            }
        }
    } else if (a < 0) {
        if (b <= 0) {
            for (i = 0x80; i <= 0xc0; i++) {
                if (b <= data_02100B08[i] && a >= data_02100D08[i]) {
                    return (s16)i;
                }
            }
        } else if (b >= 0) {
            for (i = 0xc0; i < 0x100; i++) {
                if (b <= data_02100B08[i] && a <= data_02100D08[i]) {
                    return (s16)i;
                }
            }
            if (b <= data_02100B08[0] && a <= data_02100D08[0]) {
                return (s16)i;
            }
        }
    }
    return 0;
}

/* 0x0207EB8C */
Dial *func_arm9_0207EB8C(s32 a)
{
    s32 i;
    if (a == -1) {
        return 0;
    }
    i = 0;
    do {
        if (a == D_0218A490[i]) {
            return sub_02082478(a);
        }
        i = i + 1;
    } while (i < 4);
    return 0;
}

/* 0x0207EBD4 */
void func_arm9_0207EBD4(s32 h)
{
    s32 i;
    if (h == -1) {
        return;
    }
    i = 0;
    do {
        if (h == D_0218A490[i]) {
            sub_020823e8(h);
            D_0218A490[i] = -1;
            return;
        }
        i++;
    } while (i < 4);
}

/* 0x0207EC20 */
void func_arm9_0207EC20(u16 *src, u16 *dst, s32 x0, s32 y0, u16 w, u16 h)
{
    u16 *d2;
    s32 x1;
    s32 y;
    s32 j;
    s32 x2;
    long i;
    s32 sx;

    x2 = x0 + 0x20;
    d2 = dst + 0x400;
    x1 = (s16)(x0 + 0x20);
    y = y0;
    for (j = y0; j < ((s32)((s16)(y0 + 0x20))); j++, y++) {
        if (y >= h) {
            y = y % h;
        }
        sx = x0;
        for (i = x0; i < x1; i++, sx++) {
            if (sx >= w) {
                sx = sx % w;
            }
            *dst++ = src[y * w + sx];
        }
        sx = x2;
        for (i = x2; i < ((s32)(x1 + 1)); i++, sx++) {
            if (sx >= w) {
                sx = sx % w;
            }
            *d2++ = src[y * w + sx];
        }
        d2 += 0x1f;
    }
}

/* 0x0207ED64 */
void func_arm9_0207ED64(s32 *a, s32 *b, u16 *c, u16 *d)
{
    if (a != 0) {
        *a = D_0218A4A0.x.w;
    }
    if (b != 0) {
        *b = D_0218A4A0.y.w;
    }
    if (c != 0) {
        *c = D_0218A4A0.w;
    }
    if (d != 0) {
        *d = D_0218A4A0.h;
    }
}

/* 0x0207EDAC */
void func_arm9_0207EDAC(s32 *a, s32 *b, u16 *c, u16 *d)
{
    if (a != 0) {
        *a = D_0218A504.x.w;
    }
    if (b != 0) {
        *b = D_0218A504.y.w;
    }
    if (c != 0) {
        *c = D_0218A504.w;
    }
    if (d != 0) {
        *d = D_0218A504.h;
    }
}

/* 0x0207EDF4 */
void func_arm9_0207EDF4(void)
{
    FreeTask *p;
    void *v;
    p = sub_0208245c();
    v = p->block;
    HeapFree(v);
    sub_020823d8(p);
}

/* 0x0207EE30 */
void func_arm9_0207EE30(void *p)
{
    FreeTask *r;
    if (p == 0) {
        return;
    }
    r = sub_02082320(func_arm9_0207EDF4, 0x101);
    r->onEnd = 0;
    r->block = p;
}

/* 0x0207EE60 */
s8 func_arm9_0207EE60(void)
{
    return D_021699EA;
}

/* 0x0207EE70 */
s8 func_arm9_0207EE70(void)
{
    return D_021699E9;
}

/* 0x0207EE80 */
void func_arm9_0207EE80(void)
{
}

/* 0x0207EE84 */
void func_arm9_0207EE84(s16 a, s16 b, s16 c, s16 d)
{
    Cfg cfg;
    cfg.b0 = func_arm9_0207EE60();
    cfg.h2 = 0;
    cfg.h4 = 0;
    cfg.h6 = a;
    cfg.h8 = b;
    cfg.ha = 0;
    cfg.hc = 0;
    cfg.he = c;
    cfg.h10 = d;
    cfg.w14 = 0;
    cfg.h18 = 0x20;
    cfg.h1a = 0x20;
    sub_0204a3a4(&cfg);
}

/* 0x0207EEE8 */
void func_arm9_0207EEE8(s16 a, s16 b, s16 c, s16 d)
{
    Cfg cfg;
    cfg.b0 = func_arm9_0207EE70();
    cfg.h2 = 0;
    cfg.h4 = 0;
    cfg.h6 = a;
    cfg.h8 = b;
    cfg.ha = 0;
    cfg.hc = 0;
    cfg.he = c;
    cfg.h10 = d;
    cfg.w14 = 0;
    cfg.h18 = 0x20;
    cfg.h1a = 0x20;
    sub_0204a3d0(&cfg);
}

/* 0x0207EF4C */
void func_arm9_0207EF4C(s16 a, s16 b, u16 *c, s32 d, u16 e)
{
    TextWindow r;
    TextWindow *p = &r;
    s32 n;

    if (d != 0) {
        sub_020529ac();
    }
    n = sub_020743d4(c);
    p->unk4 = func_arm9_0207EE70();
    p->unkC = d;
    p->unkA = e + 1;
    if (d == 0) {
        n = func_arm9_020804BC(0, c) + 1;
    }
    p->width = n;
    p->height = 2;
    p->unk1C = sub_0204a05c(p->width << 6);
    p->unk20 = sub_0204a05c(p->width << 2);
    p->flags = 1;
    sub_02051330(p);
    sub_02052a0c(p, c, 0, 0x270f);
    sub_02052474(a, b, p);
    if (d != 0) {
        sub_020529c4();
    }
    if (r.width != 0 && r.height != 0) {
        sub_02051bc4(&r);
        __clear(&r, sizeof(TextWindow));
    }
}

/* 0x0207F064 */
void func_arm9_0207F064(s16 x, s16 y, u16 *text, s32 flag, u16 color, u32 data, s16 width)
{
    TextWindow win;
    TextWindow *p = &win;

    if (flag != 0) {
        sub_020529ac();
    }
    p->unk4 = func_arm9_0207EE60();
    p->unkA = color + 1;
    p->width = width;
    p->unkC = flag;
    p->height = 2;
    p->unk1C = sub_0204a05c(p->width << 6);
    p->unk20 = sub_0204a05c(p->width << 2);
    p->flags = data;
    sub_02051330(p);
    sub_02052a0c(p, text, 0, 9999);
    sub_02052474(x, y, p);
    if (flag != 0) {
        sub_020529c4();
    }
    if (win.width != 0 && win.height != 0) {
        sub_02051bc4(&win);
        __clear(&win, sizeof(win));
    }
}

/* 0x0207F158 */
void func_arm9_0207F158(void *a, s32 b, u16 c, u16 d)
{
    func_arm9_0207F1D0(a, b, c, d, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20);
}

/* 0x0207F194 */
void func_arm9_0207F194(void *a, s32 b, s32 c, s32 d)
{
    func_arm9_0207F324(a, b, c, d, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20);
}

/* 0x0207F1D0 */
void func_arm9_0207F1D0(Gfx *o, s32 k, u16 idx, u16 p3, s16 p4, s16 a8, s16 aa, s16 ac, s16 ae, s16 a10, s16 a18, s16 a1a)
{
    static ScrBaseFn D_0211B9C8[4] = { sub_02002500, sub_020024ac, sub_02002434, sub_0200238c };
    CopyReq a = {0};
    Cfg c = {0};
    char *const *pp;
    Chars *ch;
    PalData *pal;
    Screen *scr;

    pp = sub_0205adf0(k);
    o->paletteFile = sub_02081f10(&o->palette, pp[0]);
    o->charFile = sub_02081e68(&o->chars, pp[1]);
    o->screenFile = sub_02081fb8(&o->screen, pp[2]);
    ch = o->chars;
    a.src = ch->data;
    a.dest = D_0211B9C8[idx]();
    a.size = ch->size;
    sub_02049f5c(&a);
    pal = o->palette;
    sub_0204cba0((u16)(p3 << 4), (u16)(func_arm9_0207E2E4(o->paletteFile, pal) >> 1), pal->pRawData);
    scr = o->screen;
    c.b0 = idx;
    c.h2 = 0;
    c.h4 = p3;
    c.h6 = p4;
    c.h8 = a8;
    c.ha = aa;
    c.hc = ac;
    c.he = ae;
    c.h10 = a10;
    c.w14 = scr->data;
    c.h18 = a18;
    c.h1a = a1a;
    sub_0204a3a4(&c);
}

/* 0x0207F324 */
void func_arm9_0207F324(Gfx *o, s32 k, s32 idx, s32 p3, s16 p4, s16 a8, s16 aa, s16 ac, s16 ae, s16 a10, s16 a18, s16 a1a)
{
    static ScrBaseFn D_0211B998[4] = { sub_020024e0, sub_0200248c, sub_020023ec, sub_0200233c };
    /* no reader in the ROM. UNDECIDABLE: which function it stands in; nothing refers to it */
    static ScrBaseFn D_0211B9A8[4] = { sub_020024e0, sub_0200248c, sub_020023ec, sub_0200233c };
    CopyReq a = {0};
    Cfg c = {0};
    char *const *pp;
    Chars *ch;
    PalData *pal;
    Screen *scr;

    pp = sub_0205adf0(k);
    o->paletteFile = sub_02081f10(&o->palette, pp[0]);
    o->charFile = sub_02081e68(&o->chars, pp[1]);
    o->screenFile = sub_02081fb8(&o->screen, pp[2]);
    ch = o->chars;
    a.src = ch->data;
    a.dest = D_0211B998[idx]();
    a.size = ch->size;
    sub_02049f5c(&a);
    pal = o->palette;
    sub_0204cbb4((u16)(p3 << 4), (u16)(func_arm9_0207E2E4(o->paletteFile, pal) >> 1), pal->pRawData);
    scr = o->screen;
    c.b0 = idx;
    c.h2 = 0;
    c.h4 = p3;
    c.h6 = p4;
    c.h8 = a8;
    c.ha = aa;
    c.hc = ac;
    c.he = ae;
    c.h10 = a10;
    c.w14 = scr->data;
    c.h18 = a18;
    c.h1a = a1a;
    sub_0204a3d0(&c);
}

/* 0x0207F478 */
void func_arm9_0207F478(Gfx *o, s32 k, s32 idx, s32 p3, s16 p4, s16 a8, s16 aa, s16 ac, s16 ae, s16 a10, s16 a18, s16 a1a, s16 h2p)
{
    /* no reader in the ROM. UNDECIDABLE: which function it stands in; nothing refers to it */
    static ScrBaseFn D_0211B988[4] = { sub_020024e0, sub_0200248c, sub_020023ec, sub_0200233c };
    static ScrBaseFn D_0211B9B8[4] = { sub_02002500, sub_020024ac, sub_02002434, sub_0200238c };
    CopyReq a = {0};
    Cfg c = {0};
    char *const *pp;
    Chars *ch;
    PalData *pal;
    Screen *scr;

    pp = sub_0205adf0(k);
    o->paletteFile = sub_02081f10(&o->palette, pp[0]);
    o->charFile = sub_02081e68(&o->chars, pp[1]);
    o->screenFile = sub_02081fb8(&o->screen, pp[2]);
    ch = o->chars;
    a.src = ch->data;
    a.dest = (u8 *)D_0211B9B8[idx]() + h2p * 0x20;
    a.size = ch->size;
    sub_02049f5c(&a);
    pal = o->palette;
    sub_0204cba0((u16)(p3 << 4), (u16)(func_arm9_0207E2E4(o->paletteFile, pal) >> 1), pal->pRawData);
    scr = o->screen;
    c.b0 = idx;
    c.h2 = h2p;
    c.h4 = p3;
    c.h6 = p4;
    c.h8 = a8;
    c.ha = aa;
    c.hc = ac;
    c.he = ae;
    c.h10 = a10;
    c.w14 = scr->data;
    c.h18 = a18;
    c.h1a = a1a;
    sub_0204a3a4(&c);
}

/* 0x0207F5D4 */
void func_arm9_0207F5D4(Gfx *o, s32 idx, s32 p3, s32 p4, s16 a8, s16 aa, s16 ac, s16 ae, s16 a10, s16 a18, s16 a1a)
{
    /* GX_LoadBG0Scr to GXS_LoadBG3Scr: no reader in the ROM. UNDECIDABLE: which function it stands in */
    static void (*const D_0211B9E8[8])(const void *, u32, u32) = {
        sub_02003434, sub_02003364, sub_02003294, sub_020031c4, sub_020033cc, sub_020032fc, sub_0200322c, sub_0200315c,
    };
    static ScrBaseFn D_0211B9D8[4] = { sub_02002500, sub_020024ac, sub_02002434, sub_0200238c };
    CopyReq a = {0};
    Cfg c = {0};
    Chars *ch;
    PalData *pal;
    Screen *scr;
    u16 v;

    if (o == 0) {
        return;
    }
    ch = o->chars;
    if (ch != 0) {
        a.src = ch->data;
        a.dest = D_0211B9D8[idx]();
        a.size = ch->size;
        sub_02049f5c(&a);
    }
    pal = o->palette;
    if (pal != 0) {
        v = func_arm9_0207E2E4(o->paletteFile, pal) >> 1;
        sub_0204cba0((u16)(p3 << 4), v, pal->pRawData);
    }
    scr = o->screen;
    if (scr != 0) {
        c.b0 = idx;
        c.h2 = 0;
        c.h4 = p3;
        c.h6 = p4;
        c.h8 = a8;
        c.ha = aa;
        c.hc = ac;
        c.he = ae;
        c.h10 = a10;
        c.w14 = scr->data;
        c.h18 = a18;
        c.h1a = a1a;
        sub_0204a3a4(&c);
    }
}

/* 0x0207F710 */
void func_arm9_0207F710(Gfx *o, s32 idx, s32 p3, s32 p4, s16 a8, s16 aa, s16 ac, s16 ae, s16 a10, s16 a18, s16 a1a)
{
    static ScrBaseFn D_0211B968[4] = { sub_020024e0, sub_0200248c, sub_020023ec, sub_0200233c };
    CopyReq a = {0};
    Cfg c = {0};
    Chars *ch;
    PalData *pal;
    Screen *scr;
    u16 v;

    if (o == 0) {
        return;
    }
    ch = o->chars;
    if (ch != 0) {
        a.src = ch->data;
        a.dest = D_0211B968[idx]();
        a.size = ch->size;
        sub_02049f5c(&a);
    }
    pal = o->palette;
    if (pal != 0) {
        v = func_arm9_0207E2E4(o->paletteFile, pal) >> 1;
        sub_0204cbb4((u16)(p3 << 4), v, pal->pRawData);
    }
    scr = o->screen;
    if (scr != 0) {
        c.b0 = idx;
        c.h2 = 0;
        c.h4 = p3;
        c.h6 = p4;
        c.h8 = a8;
        c.ha = aa;
        c.hc = ac;
        c.he = ae;
        c.h10 = a10;
        c.w14 = scr->data;
        c.h18 = a18;
        c.h1a = a1a;
        sub_0204a3d0(&c);
    }
}

/* 0x0207F84C */
void func_arm9_0207F84C(Gfx *o, s32 idx, s32 p3, s32 p4, s16 a8, s16 aa, s16 ac, s16 ae, s16 a10, s16 a18, s16 a1a, s16 e)
{
    static ScrBaseFn D_0211B978[4] = { sub_02002500, sub_020024ac, sub_02002434, sub_0200238c };
    CopyReq a = {0};
    Cfg c = {0};
    Chars *ch;
    PalData *pal;
    Screen *scr;
    u16 v;

    if (o == 0) {
        return;
    }
    ch = o->chars;
    if (ch != 0) {
        a.src = ch->data;
        a.dest = D_0211B978[idx]();
        a.dest = a.dest + e * 0x20;
        a.size = ch->size;
        sub_02049f5c(&a);
    }
    pal = o->palette;
    if (pal != 0) {
        v = func_arm9_0207E2E4(o->paletteFile, pal) >> 1;
        sub_0204cba0((u16)(p3 << 4), v, pal->pRawData);
    }
    scr = o->screen;
    if (scr != 0) {
        c.b0 = idx;
        c.h2 = e;
        c.h4 = p3;
        c.h6 = p4;
        c.h8 = a8;
        c.ha = aa;
        c.hc = ac;
        c.he = ae;
        c.h10 = a10;
        c.w14 = scr->data;
        c.h18 = a18;
        c.h1a = a1a;
        sub_0204a3a4(&c);
    }
}

/* 0x0207F990 */
void func_arm9_0207F990(Gfx *o)
{
    void *p;
    p = o->paletteFile;
    if (p != 0) {
        HeapFree(p);
        o->paletteFile = 0;
    }
    p = o->charFile;
    if (p != 0) {
        HeapFree(p);
        o->charFile = 0;
    }
    p = o->screenFile;
    if (p != 0) {
        HeapFree(p);
        o->screenFile = 0;
    }
}

/* 0x0207FA24 */
void func_arm9_0207FA24(void)
{
    sub_0204b6bc(1, 0, 1, 1, 1);
    sub_0204b738(1, 0, 1, 1, 1);
    GX_SetDispSelect(1);
    sub_02001fcc(1);
    sub_020016d8(4);
    sub_02001e60(2);
    sub_0200165c(8);
    sub_02000e3c(1, 0, 0);
    sub_02000e20(0);
    GX_SetOBJVRamModeChar(0x200010);
    GXS_SetOBJVRamModeChar(0x200010);
    sub_02049bc8(0x1f);
    sub_02049c0c(0x1f);
    sub_02049d94(0, 1, 2, 3);
    sub_02049e24(0, 1, 2, 3);
    GX_SetBGScrOffset(0);
    GX_SetBGCharOffset(0);
    sub_02001d4c(0x10);
    sub_02001c94(0x20);
    sub_020015d0(0x80);
    sub_02001544(0x100);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & 0x43) | 0x4004;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & 0x43) | 0x4208;
    reg_G2S_DB_BG2CNT = (reg_G2S_DB_BG2CNT & 0x43) | 0x4410;
    reg_G2S_DB_BG3CNT = (reg_G2S_DB_BG3CNT & 0x43) | 0x4614;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & 0x43) | 0x4004;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & 0x43) | 0x4208;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & 0x43) | 0x4410;
    reg_G2_BG3CNT = (reg_G2_BG3CNT & 0x43) | 0x4614;
}

/* 0x0207FC20 */
void func_arm9_0207FC20(MapArg *arg)
{
    MapTask *o;
    void *buf;
    u32 v;
    func_arm9_0207FA24();
    o = sub_02082320(func_arm9_0207FD7C, 0x11e);
    D_0218A488 = sub_020824b8(o);
    D_0218A484 = o;
    o->onEnd = func_arm9_0207FCD8;
    o->arg = arg;
    o->state = 0;
    buf = sub_020c6d68(g_0218EA0C, 0x30, 4);
    if (buf != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) {
            v = g_0218EA10;
        }
        g_0218EA10 = v;
    }
    o->gfx = buf;
    sub_0201a154(buf, 0, 0x30);
}

/* 0x0207FCD8 */
void func_arm9_0207FCD8(void)
{
    MapTask *o = sub_0208245c();
    void *p = o->gfx;
    HeapFree(p);
    D_0218A488 = -1;
    D_0218A484 = 0;
}

/* 0x0207FD20 */
void func_arm9_0207FD20(MapTask *s)
{
    sub_0204d444(s->w28);
    sub_0204d430(s->w2c);
    func_arm9_0207F990(s->gfx);
    func_arm9_0207F990(s->gfx + 1);
    sub_0207ac0c();
    sub_0207ac30();
    func_arm9_02080100();
}

/* 0x0207FD5C */
u8 func_arm9_0207FD5C(void) {
    return D_0218A484 == 0;
}

/* 0x0207FD7C */
void func_arm9_0207FD7C(void)
{
    MapTask *o;

    o = sub_0208245c();
    switch (o->state) {
    case 0:
        func_arm9_0207F194(o->gfx, 0x59, 3, 0);
        func_arm9_0207F158(o->gfx + 1, 0x59, 3, 0);
        sub_0204cca4(0, 0x100, 0, 0, 4);
        sub_0204cca4(0x900, 0x100, 0, 0, 4);
        sub_0204cca4(0xa00, 0x7fd, 0, 0, 4);
        sub_0204cd00(0, 0x100, 0, 0, 4);
        sub_0204cd00(0x900, 0x100, 0, 0, 4);
        sub_0204cd00(0xa00, 0x7fd, 0, 0, 4);
        o->state = o->state + 1;
        return;
    case 1:
        if (sub_0204cf78(-1) == 1) {
            return;
        }
        o->w28 = sub_0204d1b0(2, 0xe, 6, 1, 0x2710);
        o->w2c = sub_0204d180(2, 0xe, 6, 1, 0x2710);
        o->state = o->state + 1;
        return;
    case 2:
        sub_02058898(1, 1, 8, o->arg->d8);
        sub_02058854();
        sub_020588d4(2, 1);
        sub_020588f8(o->arg->w0);
        o->state = o->state + 1;
        return;
    case 3:
        sub_020586dc();
        o->state = o->state + 1;
        return;
    case 4:
        o->state = 10;
        return;
    case 10:
        if (sub_02058700() == 0) {
            return;
        }
        o->state = o->state + 1;
        return;
    case 11:
        o->state = 0x384;
        return;
    case 0x384:
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xa00, 0x7fd, 0, 0, 4);
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xa00, 0x7fd, 0, 0, 4);
        o->state = o->state + 1;
        return;
    case 0x385:
        if (sub_0204cf78(-1) == 1) {
            return;
        }
        func_arm9_0207FD20(o);
        o->state = o->state + 1;
        return;
    case 0x386:
        sub_020823d8(o);
        return;
    }
}

/* 0x02080100 */
void func_arm9_02080100(void) {
    /* video and object memory, fixed addresses (SDK HW_BG_VRAM ...) */
    sub_020074a4(0, (void *)0x6000000, 0x80000);
    sub_020074a4(0, (void *)0x6400000, 0x40000);
    sub_020074a4(0, (void *)0x7000000, 0x400);
    sub_020014f8();
    sub_020014e4();
    sub_020014c0();
    sub_0200149c();
    reg_G2_BLDCNT = 0;
    sub_020074a4(0, (void *)0x6200000, 0x20000);
    sub_020074a4(0, (void *)0x6600000, 0x20000);
    sub_020074a4(0, (void *)0x7000400, 0x400);
    sub_0200144c();
    sub_02001438();
    sub_02001410();
    sub_020013e8();
    reg_G2S_DB_BLDCNT = 0;
}

/* 0x020801A8 */
s32 func_arm9_020801A8(s32 x, s32 y, s32 w, s32 h)
{
    s16 a;
    s16 b;

    a = (s16)sub_0208118c();
    b = (s16)sub_0208119c();
    if (sub_0208117c() != 0)
    {
        if (x <= a)
        {
            if (x + w >= a)
            {
                if (y <= b)
                {
                    if (y + h >= b)
                    {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

/* 0x0208020C */
Ent *func_arm9_0208020C(u16 k)
{
    u32 i;
    Ent *p = D_02126D38;
    for (i = 0; i < 0x5f; i++) {
        if (k == p->key) break;
        p++;
    }
    return p;
}

/* 0x0208023C */
s32 func_arm9_0208023C(void)
{
    return 0;
}

/* 0x02080244 */
u32 *func_arm9_02080244(const char *path, s32 b)
{
    u8 st[0x48];
    u32 w[2];
    u32 *r;
    u32 t;

    sub_0200ae30(st);
    sub_0200aae0(st, path);
    sub_0200a8f0(st, (u32)(b * 8 + 4), 0);
    sub_0200a95c(st, w, 8);
    w[1] = w[1] & ~0xc0000000;
    sub_0200a8f0(st, w[0], 0);
    r = sub_020c6d68(g_0218EA0C, w[1], -8);
    if (r != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        t = sub_020807f4();
        if (t <= g_0218EA10) {
            t = g_0218EA10;
        }
        g_0218EA10 = t;
    }
    sub_0200a95c(st, r, (s32)w[1]);
    sub_0200aa98(st);
    return r;
}

/* 0x0208031C */
s32 func_arm9_0208031C(void **out, const char *path, s32 b)
{
    u32 *blk;
    u32 size;
    void *res;
    u32 t;

    blk = func_arm9_02080244(path, b);
    if (blk == 0) {
        return 0;
    }
    size = ((blk[0] >> 8) + 0xf) & ~0xf;
    res = sub_020c6d68(g_0218EA0C, size, 0x10);
    if (res) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        t = sub_020807f4();
        if (t <= g_0218EA10) {
            t = g_0218EA10;
        }
        g_0218EA10 = t;
    }
    *out = res;
    if (*out == 0) {
        HeapFree(blk);
        return 0;
    }
    Uncomp(blk, *out);
    HeapFree(blk);
    return size;
}

/* 0x02080434 */
void func_arm9_02080434(const char *path, s32 b, void *c) {
    u32 t[2];
    u8 buf[0x48];
    sub_0200ae30(buf);
    sub_0200aae0(buf, path);
    sub_0200a8f0(buf, (b << 3) + 4, 0);
    sub_0200a95c(buf, t, 8);
    t[1] &= ~0xc0000000;
    sub_0200a8f0(buf, t[0], 0);
    sub_0200a95c(buf, c, t[1]);
    sub_0200aa98(buf);
}

/* 0x020804BC */
u16 func_arm9_020804BC(u16 a, u16 *p)
{
    s32 i;
    u16 total;
    u16 v;
    u16 r;
    if (p == 0) {
        return 0;
    }
    total = 0;
    for (i = 0; i < 0x20; i++) {
        v = p[i];
        if (v == 0xffff || v == 0xfffd) {
            break;
        }
        total = total + sub_02052420(a, v);
    }
    r = total % 8;
    total /= 8;
    if (r != 0) {
        total = total + 1;
    }
    return total;
}
