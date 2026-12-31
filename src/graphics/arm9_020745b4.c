/* arm9 0x02074720-0x02075124, 18 functions: the movie player.
 * Written by hand from src\arm9\func_<ADDR>.c; functions are in ROM order.
 * 0x020745B4, after which the file is still called, stands in arm9_0206700c: it works on that file's data (c2).
 * Data tables of the movie names were generated from the ROM (a script). */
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
#include "shared/overlays.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/structs_e.h"

/* one clip of a movie: names of the character, palette and screen files; 0 = as the clip before */
typedef struct {
    const char *chr;
    const char *pal;
    const char *scr;
} Movie;

/* NitroSDK FSFile, the fields used here */
typedef struct {
    u8 pad0[0xc];
    u32 stat;
    u8 pad10[0x14];
    u32 top;
    u32 bottom;
    u8 pad2c[0x1c];
} FSFile;

typedef struct {
    u8 pad0[0x10];
    u32 size;
    void *data;
} CharData;

typedef struct {
    u8 pad0[0xc];
    u16 data[1];
} ScreenData;

/* the loaded files and the data in them */
typedef struct {
    void *paletteFile;
    CharData *charFile;
    void *screenFile;
    void *palette;              /* 0x0C */
    CharData *charData;
    ScreenData *screenData;
} MovieFiles;

typedef void (*TaskFn)(void);

/* the movie task */
typedef struct {
    u8 pad0[0x10];
    TaskFn f10;
    u8 pad14[8];
    u16 h1c;                /* state */
    u16 h1e;
    u16 h20;                /* first clip */
    u16 h22;                /* last clip */
    u16 h24;                /* clip shown */
    u16 h26;                /* clips of the movie */
    s16 h28;                /* repeats, -1 = for ever */
    s16 h2a;
    const Movie *movie;     /* 0x2c */
    u8 *w30;
    u8 *p34;
    u8 *p38;
    u16 h3c;
    u16 h3e;
    s16 h40;
    u16 h42;
    u16 h44;
    s16 h46;
    u16 h48;
    u16 h4a;
    s16 h4c;
    u16 h4e;
    u16 h50;
    u16 h52;
    s16 h54;
    u8 b56;
    u8 b57;
    u8 b58;
    u8 b59;
    u8 b5a;
    u8 b5b;
} MovieTask;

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
} Cfg02074B08;

static inline u32 bit0(u32 v)
{
    if (v & 1) {
        return 1;
    }
    return 0;
}

s32 func_arm9_02074720(void *dst, const char *path);
void func_arm9_02074784(void);
void func_arm9_020747B4(s16 a, u16 b, u16 c, s32 d);
void func_arm9_020747F4(s16 a, u16 b, u16 c, s32 d);
void func_arm9_020748C8(void);
void func_arm9_020748E4(s32 n);
void func_arm9_02074B08(void);
void func_arm9_02074BAC(void);
void func_arm9_02074C5C(void);
void func_arm9_02074CA4(void);
void func_arm9_02074CD4(u16 a, u16 b, s16 c);
void func_arm9_02074D00(u16 a, u16 b, s16 c);
void func_arm9_02074D34(u16 a, u16 b, s16 c);
void func_arm9_02074D60(u16 a, u16 b, s16 c);
void func_arm9_02074D94(u16 a, u16 b, s16 c);
void func_arm9_02074DC8(u16 a, s32 b, s32 c, s16 d);
void func_arm9_02074E6C(void);
s32 func_arm9_02075108(void);

static Movie sMovies0_02126550[60] = {
    { "0_0c", "0p", "0s" },
    { "0_1c" },
    { "0_2c" },
    { "0_3c" },
    { "0_4c" },
    { "0_5c" },
    { "0_6c" },
    { "0_7c" },
    { "0_8c" },
    { "0_9c" },
    { "0_10c" },
    { "0_11c" },
    { "0_12c" },
    { "0_13c" },
    { "0_14c" },
    { "0_15c" },
    { "0_16c" },
    { "0_17c" },
    { "0_18c" },
    { "0_19c" },
    { "0_20c" },
    { "0_21c" },
    { "0_22c" },
    { "0_23c" },
    { "0_24c" },
    { "0_25c" },
    { "0_26c" },
    { "0_27c" },
    { "0_28c" },
    { "0_29c" },
    { "0_30c" },
    { "0_31c" },
    { "0_32c" },
    { "0_33c" },
    { "0_34c" },
    { "0_35c" },
    { "0_36c" },
    { "0_37c" },
    { "0_38c" },
    { "0_39c" },
    { "0_40c" },
    { "0_41c" },
    { "0_42c" },
    { "0_43c" },
    { "0_44c" },
    { "0_45c" },
    { "0_46c" },
    { "0_47c" },
    { "0_48c" },
    { "0_49c" },
    { "0_50c" },
    { "0_51c" },
    { "0_52c" },
    { "0_53c" },
    { "0_54c" },
    { "0_55c" },
    { "0_56c" },
    { "0_57c" },
    { "0_58c" },
    { "0_59c" },
};

static Movie sMovies1_02125CE0[60] = {
    { "1_0c", "1p", "1s" },
    { "1_1c" },
    { "1_2c" },
    { "1_3c" },
    { "1_4c" },
    { "1_5c" },
    { "1_6c" },
    { "1_7c" },
    { "1_8c" },
    { "1_9c" },
    { "1_10c" },
    { "1_11c" },
    { "1_12c" },
    { "1_13c" },
    { "1_14c" },
    { "1_15c" },
    { "1_16c" },
    { "1_17c" },
    { "1_18c" },
    { "1_19c" },
    { "1_20c" },
    { "1_21c" },
    { "1_22c" },
    { "1_23c" },
    { "1_24c" },
    { "1_25c" },
    { "1_26c" },
    { "1_27c" },
    { "1_28c" },
    { "1_29c" },
    { "1_30c" },
    { "1_31c" },
    { "1_32c" },
    { "1_33c" },
    { "1_34c" },
    { "1_35c" },
    { "1_36c" },
    { "1_37c" },
    { "1_38c" },
    { "1_39c" },
    { "1_40c" },
    { "1_41c" },
    { "1_42c" },
    { "1_43c" },
    { "1_44c" },
    { "1_45c" },
    { "1_46c" },
    { "1_47c" },
    { "1_48c" },
    { "1_49c" },
    { "1_50c" },
    { "1_51c" },
    { "1_52c" },
    { "1_53c" },
    { "1_54c" },
    { "1_55c" },
    { "1_56c" },
    { "1_57c" },
    { "1_58c" },
    { "1_59c" },
};

static Movie sMovies2_02126280[60] = {
    { "2_0c", "2p", "2s" },
    { "2_1c" },
    { "2_2c" },
    { "2_3c" },
    { "2_4c" },
    { "2_5c" },
    { "2_6c" },
    { "2_7c" },
    { "2_8c" },
    { "2_9c" },
    { "2_10c" },
    { "2_11c" },
    { "2_12c" },
    { "2_13c" },
    { "2_14c" },
    { "2_15c" },
    { "2_16c" },
    { "2_17c" },
    { "2_18c" },
    { "2_19c" },
    { "2_20c" },
    { "2_21c" },
    { "2_22c" },
    { "2_23c" },
    { "2_24c" },
    { "2_25c" },
    { "2_26c" },
    { "2_27c" },
    { "2_28c" },
    { "2_29c" },
    { "2_30c" },
    { "2_31c" },
    { "2_32c" },
    { "2_33c" },
    { "2_34c" },
    { "2_35c" },
    { "2_36c" },
    { "2_37c" },
    { "2_38c" },
    { "2_39c" },
    { "2_40c" },
    { "2_41c" },
    { "2_42c" },
    { "2_43c" },
    { "2_44c" },
    { "2_45c" },
    { "2_46c" },
    { "2_47c" },
    { "2_48c" },
    { "2_49c" },
    { "2_50c" },
    { "2_51c" },
    { "2_52c" },
    { "2_53c" },
    { "2_54c" },
    { "2_55c" },
    { "2_56c" },
    { "2_57c" },
    { "2_58c" },
    { "2_59c" },
};

static Movie sMovies3_02126820[90] = {
    { "3_0c", "3p", "3s" },
    { "3_1c" },
    { "3_2c" },
    { "3_3c" },
    { "3_4c" },
    { "3_5c" },
    { "3_6c" },
    { "3_7c" },
    { "3_8c" },
    { "3_9c" },
    { "3_10c" },
    { "3_11c" },
    { "3_12c" },
    { "3_13c" },
    { "3_14c" },
    { "3_15c" },
    { "3_16c" },
    { "3_17c" },
    { "3_18c" },
    { "3_19c" },
    { "3_20c" },
    { "3_21c" },
    { "3_22c" },
    { "3_23c" },
    { "3_24c" },
    { "3_25c" },
    { "3_26c" },
    { "3_27c" },
    { "3_28c" },
    { "3_29c" },
    { "3_30c" },
    { "3_31c" },
    { "3_32c" },
    { "3_33c" },
    { "3_34c" },
    { "3_35c" },
    { "3_36c" },
    { "3_37c" },
    { "3_38c" },
    { "3_39c" },
    { "3_40c" },
    { "3_41c" },
    { "3_42c" },
    { "3_43c" },
    { "3_44c" },
    { "3_45c" },
    { "3_46c" },
    { "3_47c" },
    { "3_48c" },
    { "3_49c" },
    { "3_50c" },
    { "3_51c" },
    { "3_52c" },
    { "3_53c" },
    { "3_54c" },
    { "3_55c" },
    { "3_56c" },
    { "3_57c" },
    { "3_58c" },
    { "3_59c" },
    { "3_60c" },
    { "3_61c" },
    { "3_62c" },
    { "3_63c" },
    { "3_64c" },
    { "3_65c" },
    { "3_66c" },
    { "3_67c" },
    { "3_68c" },
    { "3_69c" },
    { "3_70c" },
    { "3_71c" },
    { "3_72c" },
    { "3_73c" },
    { "3_74c" },
    { "3_75c" },
    { "3_76c" },
    { "3_77c" },
    { "3_78c" },
    { "3_79c" },
    { "3_80c" },
    { "3_81c" },
    { "3_82c" },
    { "3_83c" },
    { "3_84c" },
    { "3_85c" },
    { "3_86c" },
    { "3_87c" },
    { "3_88c" },
    { "3_89c" },
};

static Movie sMovies4_02125FB0[60] = {
    { "4_0c", "4p", "4s" },
    { "4_1c" },
    { "4_2c" },
    { "4_3c" },
    { "4_4c" },
    { "4_5c" },
    { "4_6c" },
    { "4_7c" },
    { "4_8c" },
    { "4_9c" },
    { "4_10c" },
    { "4_11c" },
    { "4_12c" },
    { "4_13c" },
    { "4_14c" },
    { "4_15c" },
    { "4_16c" },
    { "4_17c" },
    { "4_18c" },
    { "4_19c" },
    { "4_20c" },
    { "4_21c" },
    { "4_22c" },
    { "4_23c" },
    { "4_24c" },
    { "4_25c" },
    { "4_26c" },
    { "4_27c" },
    { "4_28c" },
    { "4_29c" },
    { "4_30c" },
    { "4_31c" },
    { "4_32c" },
    { "4_33c" },
    { "4_34c" },
    { "4_35c" },
    { "4_36c" },
    { "4_37c" },
    { "4_38c" },
    { "4_39c" },
    { "4_40c" },
    { "4_41c" },
    { "4_42c" },
    { "4_43c" },
    { "4_44c" },
    { "4_45c" },
    { "4_46c" },
    { "4_47c" },
    { "4_48c" },
    { "4_49c" },
    { "4_50c" },
    { "4_51c" },
    { "4_52c" },
    { "4_53c" },
    { "4_54c" },
    { "4_55c" },
    { "4_56c" },
    { "4_57c" },
    { "4_58c" },
    { "4_59c" },
};

static u16 sMovieCounts_02125CC0[5] = { 60, 60, 60, 90, 60 };
static Movie *sMovieTables_02125CCC[5] = { sMovies0_02126550, sMovies1_02125CE0, sMovies2_02126280, sMovies3_02126820, sMovies4_02125FB0 };

/* Ten variables, reached from the start of the .bss (-ipa file). The compiler sorts them, the tables and the name strings
 * by size in one run; the ROM's place of all 347 data objects follows only from eight variables of 4 bytes, one struct
 * of 0x18 and the FSFile. 02180F88 and 02180F8C have no reader in the ROM. */
FSFile g_arm9_02180FBC = { 0 };
u16 *g_arm9_02180F90 = 0;       /* the screen map */
s32 g_arm9_02180F98 = 0;
s32 g_arm9_02180F84 = 0;
s32 g_arm9_02180F94 = 0;
MovieFiles g_arm9_02180FA4 = { 0 };

/* 0x02074720 */
s32 func_arm9_02074720(void *dst, const char *path)
{
    static s32 g_arm9_02180F88;     /* no reader in the ROM. UNDECIDABLE: which function it stands in; nothing refers to it */

    sub_0200ae30(&g_arm9_02180FBC);
    if (sub_0200aae0(&g_arm9_02180FBC, path) != 0) {
        s32 n = g_arm9_02180FBC.bottom - g_arm9_02180FBC.top;
        if (n != sub_0200a96c(&g_arm9_02180FBC, dst, n)) {
            return 0;
        }
    }
    return 1;
}

u8 *g_arm9_02180FA0 = 0;        /* the buffer, 0x19800 bytes */

/* 0x02074784 */
void func_arm9_02074784(void)
{
    static s32 g_arm9_02180F8C;     /* no reader in the ROM. UNDECIDABLE: which function it stands in; nothing refers to it */

    if (sub_0207d864(9) != 0) {
        return;
    }
    sub_0207d83c(9);
    g_arm9_02180FA0 = 0;
}

MovieTask *g_arm9_02180F9C = 0;

/* 0x020747B4 */
void func_arm9_020747B4(s16 a, u16 b, u16 c, s32 d)
{
    sub_0202eb88(3);
    func_arm9_020747F4(a, b, c, d);
    func_arm9_020748E4((u16)a);
}

/* 0x020747F4 */
void func_arm9_020747F4(s16 a, u16 b, u16 c, s32 d)
{
    MovieTask *o;
    if (g_arm9_02180F9C != 0) {
        return;
    }
    func_arm9_02074784();
    func_arm9_02074CA4();
    o = sub_02082320(func_arm9_02074E6C, 0x124);
    g_arm9_02180F9C = o;
    o->h1c = 0xff;
    o->h1e = a;
    o->h20 = b;
    o->h22 = c;
    o->h24 = b;
    o->h26 = 0;
    o->h28 = d;
    o->h2a = 0;
    o->movie = 0;
    o->w30 = 0;
    o->h3c = 0;
    o->h3e = 0;
    o->h40 = 0;
    o->b57 = 0;
    o->h42 = 0;
    o->h44 = 0;
    o->h46 = 0;
    o->b58 = 0;
    o->h48 = 0;
    o->h4a = 0;
    o->h4c = 0;
    o->b59 = 0;
    o->h4e = 0;
    o->h50 = 0;
    o->h52 = 0;
    o->h54 = 0;
    o->b5a = 0;
    o->b56 = 0;
    o->b5b = 0;
    o->f10 = func_arm9_02074BAC;
}

/* 0x020748C8 */
void func_arm9_020748C8(void)
{
    MovieTask *p = g_arm9_02180F9C;
    if (p != 0) {
        p->b56 = 1;
    }
}

/* 0x020748E4 */
void func_arm9_020748E4(s32 n)
{
    char buf[0x40];
    Movie *e;
    u8 *p;
    u8 *r;
    MovieTask *q;
    u16 *src;
    s32 j;
    s32 k;
    s32 i;
    s32 m;

    q = g_arm9_02180F9C;
    e = sMovieTables_02125CCC[n];
    q->movie = e;
    q->h26 = sMovieCounts_02125CC0[n];
    p = g_arm9_02180FA0;
    if (p != 0) {
        HeapFree(p);
        g_arm9_02180FA0 = 0;
    }
    r = sub_020c6d68(g_0218EA0C, 0x19800, 4);
    if (r != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u32 v = sub_020807f4();
        if (v <= g_0218EA10) {
            v = g_0218EA10;
        }
        g_0218EA10 = v;
    }
    g_arm9_02180FA0 = r;
    q->w30 = r + 0x19000;
    g_arm9_02180FA4.palette = 0;
    g_arm9_02180FA4.charData = 0;
    g_arm9_02180FA4.screenData = 0;
    g_arm9_02180F94 = 0;
    g_arm9_02180F84 = 0;
    g_arm9_02180F98 = 0;
    sub_0207df58(buf, "/dat/movie/", e->pal);
    g_arm9_02180FA4.paletteFile = sub_02081f10(&g_arm9_02180FA4.palette, buf);
    sub_0207df58(buf, "/dat/movie/", e->chr);
    func_arm9_02074720(g_arm9_02180FA0 + 0xc400, buf);
    sub_02007938(g_arm9_02180FA0 + 0xc400, g_arm9_02180FA0);
    g_arm9_02180FA4.charFile = (CharData *)g_arm9_02180FA0;
    sub_020c7a10(g_arm9_02180FA0, &g_arm9_02180FA4.charData);
    sub_0207df58(buf, "/dat/movie/", e->scr);
    g_arm9_02180FA4.screenFile = sub_02081fb8(&g_arm9_02180FA4.screenData, buf);
    g_arm9_02180F90 = (u16 *)(g_arm9_02180FA0 + 0x18800);
    sub_02007444(0x3ff, g_arm9_02180F90, 0x800);
    src = g_arm9_02180FA4.screenData->data;
    j = 0;
    i = 0;
    m = 0;
    do {
        k = 0;
        do {
            g_arm9_02180F90[m + k] = src[j];
            j = j + 1;
            k = k + 1;
        } while (k < 0x20);
        i = i + 1;
        m = m + 0x20;
    } while (i < 0x18);
    *(u32 *)REG_BG2OFS_ADDR = 0;
    *(u32 *)REG_BG3OFS_ADDR = 0;
    *(u32 *)REG_BG1OFS_ADDR = 0;
    *(u32 *)REG_BG0OFS_ADDR = 0;
}

/* 0x02074B08 */
void func_arm9_02074B08(void)
{
    Cfg02074B08 c;

    if (g_arm9_02180FA4.charData != 0) {
        sub_0207d958(0, g_arm9_02180FA4.charData, 0, g_arm9_02180FA4.charData->size);
    }
    if (g_arm9_02180FA4.palette != 0) {
        sub_0207d91c(0, g_arm9_02180FA4.palette);
    }
    if (g_arm9_02180FA4.screenData != 0) {
        c.b0 = 0;
        c.h2 = 0;
        c.h4 = 0;
        c.h6 = 0;
        c.h8 = 0;
        c.ha = 0;
        c.hc = 0;
        c.he = 0x20;
        c.h10 = 0x20;
        c.w14 = g_arm9_02180F90;
        c.h18 = 0x20;
        c.h1a = 0x20;
        sub_0204a3a4(&c);
    }
}

/* 0x02074BAC */
void func_arm9_02074BAC(void)
{
    void *p;

    g_arm9_02180F9C = 0;
    p = g_arm9_02180FA0;
    HeapFree(p);
    g_arm9_02180FA0 = 0;
    p = g_arm9_02180FA4.paletteFile;
    if (p != 0) {
        HeapFree(p);
        g_arm9_02180FA4.paletteFile = 0;
    }
    p = g_arm9_02180FA4.screenFile;
    if (p != 0) {
        HeapFree(p);
        g_arm9_02180FA4.screenFile = 0;
    }
    func_arm9_02074C5C();
}

/* 0x02074C5C */
void func_arm9_02074C5C(void)
{
    sub_020074a4(0, (void *)0x6000000, 0x80000);
    sub_020074a4(0, (void *)0x6400000, 0x40000);
    sub_020074a4(0, (void *)0x7000000, 0x400);
    sub_020014f8();
    sub_020014e4();
    sub_020014c0();
    sub_0200149c();
}

/* 0x02074CA4 */
void func_arm9_02074CA4(void)
{
    if (sub_0207d864(10) != 0) {
        return;
    }
    sub_0207d83c(10);
    g_arm9_02180F9C = 0;
}

/* 0x02074CD4 */
void func_arm9_02074CD4(u16 a, u16 b, s16 c) {
    MovieTask *o = g_arm9_02180F9C;
    if (o == 0) {
        return;
    }
    o->h3c = a;
    o->h3e = b;
    o->h40 = c;
    o->b57 = 1;
}

/* 0x02074D00 */
void func_arm9_02074D00(u16 a, u16 b, s16 c)
{
    MovieTask *p;
    p = g_arm9_02180F9C;
    if (p == 0) {
        return;
    }
    p->h20 = a;
    p->h22 = b;
    p->h24 = a;
    p->h28 = c;
    p->h2a = 0;
    p->b56 = 0;
}

/* 0x02074D34 */
void func_arm9_02074D34(u16 a, u16 b, s16 c) {
    MovieTask *o = g_arm9_02180F9C;
    if (o == 0) {
        return;
    }
    o->h42 = a;
    o->h44 = b;
    o->h46 = c;
    o->b58 = 1;
}

/* 0x02074D60 */
void func_arm9_02074D60(u16 a, u16 b, s16 c)
{
    MovieTask *p;
    p = g_arm9_02180F9C;
    if (p == 0) {
        return;
    }
    p->h20 = a;
    p->h22 = b;
    p->h24 = a;
    p->h28 = c;
    p->h2a = 0;
    p->b56 = 0;
}

/* 0x02074D94 */
void func_arm9_02074D94(u16 a, u16 b, s16 c)
{
    MovieTask *p;
    p = g_arm9_02180F9C;
    if (p == 0) {
        return;
    }
    p->h20 = a;
    p->h22 = b;
    p->h24 = a;
    p->h28 = c;
    p->h2a = 0;
    p->b56 = 0;
}

/* 0x02074DC8 */
void func_arm9_02074DC8(u16 a, s32 b, s32 c, s16 d)
{
    void *p;
    MovieTask *q = g_arm9_02180F9C;

    q->h1c = 0xff;
    q->h24 = 0;
    q->h26 = 0x1e;
    q->h28 = d;
    p = g_arm9_02180FA4.paletteFile;
    if (p != 0) {
        HeapFree(p);
        g_arm9_02180FA4.paletteFile = 0;
    }
    p = g_arm9_02180FA4.screenFile;
    if (p != 0) {
        HeapFree(p);
        g_arm9_02180FA4.screenFile = 0;
    }
    func_arm9_020748E4(a);
}

/* 0x02074E6C */
void func_arm9_02074E6C(void)
{
    MovieTask *o;
    char buf[0x20];             /* path */
    CharData *q;
    s32 st;

    o = sub_0208245c();
    st = o->h1c;
    switch (st) {
    case 0xff:
        func_arm9_02074B08();
        o->h1c = 0;
        return;
    case 0:
        o->b5b = 0;
        if (o->b56 != 0) {
            sub_020823d8(o);
            return;
        }
        o->p34 = g_arm9_02180FA0 + 0xc400;
        sub_0207df58(buf, "/dat/movie/", o->movie[o->h24].chr);
        func_arm9_02074720(o->p34, buf);
        o->h1c = o->h1c + 1;
        return;
    case 1:
        o->p38 = g_arm9_02180FA0;
        o->h1c = o->h1c + 1;
        return;
    case 2:
        if (bit0(g_arm9_02180FBC.stat)) {
            return;
        }
        sub_0200aa98(&g_arm9_02180FBC);
        sub_02007938(o->p34, o->p38);
        g_arm9_02180FA4.charFile = (CharData *)o->p38;
        o->h1c = o->h1c + 1;
        return;
    case 3:
    sub_020c7a10(g_arm9_02180FA4.charFile, &g_arm9_02180FA4.charData);
    q = g_arm9_02180FA4.charData;
    if (q != 0) {
        sub_0207d958(0, q, 0, q->size);
    }
    o->h24 = o->h24 + 1;
    if (o->b57 != 0) {
        o->b57 = 0;
        func_arm9_02074D00(o->h3c, o->h3e, o->h40);
    }
    if (o->b5a != 0) {
        o->b5a = 0;
        func_arm9_02074DC8(o->h4e, o->h50, o->h52, o->h54);
        return;
    }
    if (o->h24 > o->h22 || o->h24 >= o->h26) {
        if (o->h28 != -1) {
            o->h2a = o->h2a + 1;
            if (o->h2a >= o->h28) {
                if (o->b59 != 0) {
                    o->b59 = 0;
                    func_arm9_02074D94(o->h48, o->h4a, o->h4c);
                } else {
                    func_arm9_020748C8();
                    return;
                }
            }
        }
        if (o->b58 != 0) {
            o->b58 = 0;
            func_arm9_02074D60(o->h42, o->h44, o->h46);
        }
        o->h24 = o->h20;
        o->b5b = 1;
    }
    o->h1c = 0;
        break;
    }
}

/* 0x02075108 */
s32 func_arm9_02075108(void)
{
    MovieTask *p = g_arm9_02180F9C;
    return p != 0 ? p->b5b : 1;
}
