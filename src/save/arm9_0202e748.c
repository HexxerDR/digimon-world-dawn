/* arm9_0202e748: the save data, 161 functions 0x0202E748-0x02034438.
 * Compiler flags: -ipa file -str noreuse
 * The save data is one object, g_021357C8 (0x7B2C bytes): the ROM reaches its fields from the start of this file's .bss. */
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
#include "shared/arm9_lib_d.h"
#include "shared/arm9_lib_e.h"
#include "shared/arm9_lib_f.h"
#include "shared/globals.h"
#include "shared/globals_d.h"
#include "shared/globals_f.h"
#include "shared/globals_g.h"
#include "shared/arm9_tables.h"
#include "shared/ov00.h"

/* ------------------------------------------------------------------ types */

/* The Digimon of the player: DigimonData with EvoLine, LinkName and Lineage, shared/globals.h */

/* A species, record of the files /dat/dm/ */
typedef struct Species {
    u8 unk0[2];
    s8 level;           /* 0x02 */
    u8 unk3;
    s32 hp;             /* 0x04 */
    s16 mp;             /* 0x08 */
    s16 stat[4];        /* 0x0a */
    s16 unk12;
    s8 unk14;
    u8 unk15;
    s16 resist[8];      /* 0x16 */
    u8 unk26;
    u8 unk27;           /* bits, 02030918 picks one */
    u8 skill[4];        /* 0x28: 0xff = none */
    u8 unk2C;
    u8 growth;          /* 0x2d */
    u8 unk2E[2];
    u16 equip[4];       /* 0x30 */
    u8 unk38[3];
    u8 unk3B;           /* not 0: counts for the list of species */
    u8 unk3C;
} Species;

/* A condition for a change, 020326C0 */
typedef struct EvoCond {
    u32 kind;
    s32 value;
} EvoCond;

/* What a species comes from and can change into, record of the files /dat/sk/ */
typedef struct EvoData {
    s32 from;           /* 0x00: -1 = none */
    s32 to[3];          /* 0x04: -1 = none */
    EvoCond fromCond[3];    /* 0x10 */
    EvoCond toCond[3][3];   /* 0x28 */
} EvoData;

/* Task of 02033E30, the play time counter */
typedef struct TimerTask {
    u8 unk0[0x1c];
    s16 state;          /* 0x1c */
    s16 unk1E;
} TimerTask;

/* ------------------------------------------------------------------ own functions */
void func_arm9_0202E8D8(SaveData *p);
s32 func_arm9_0202E9AC(void);
u32 func_arm9_0202E9D0(void);
void func_arm9_0202EA00(s32 a);
void func_arm9_0202EA98(s32 id);
s32 func_arm9_0202EAFC(s32 a);
void func_arm9_0202EB48(void);
void func_arm9_02030218(s16 p0);
void func_arm9_02030234(u32 p0);
void func_arm9_02030254(u32 a);
void func_arm9_02030278(s32 a);
void func_arm9_02030290(s32 a);
void func_arm9_020302A8(s16 param_1, s16 param_2, s16 param_3, s16 param_4);
void func_arm9_020302D4(s16 param_1, s16 param_2, s16 param_3, s16 param_4);
void func_arm9_02030300(s32 a, s32 b, s32 c, s32 d, s32 e);
void func_arm9_02030334(s32 a, s32 b, s32 c, s32 d, s32 e);
void func_arm9_02030368(s16 param_1, s16 param_2, s16 param_3, s16 param_4);
void func_arm9_02030394(s32 a, s32 b, s32 c, s32 d, s32 e);
void func_arm9_020303C8(s16 param_1, s16 param_2, s16 param_3, s16 param_4);
void func_arm9_020303F4(s32 a, s32 b, s32 c, s32 d, s32 e);
void func_arm9_02030428(s16 param_1, s16 param_2, s16 param_3, s16 param_4);
void func_arm9_02030454(s16 param_1, s16 param_2, s16 param_3, s16 param_4);
void func_arm9_02030480(s32 id, u16 *name);
s32 func_arm9_02030574(s32 v);
s32 func_arm9_02030698(s32 i);
s32 func_arm9_020306A8(s32 v);
s32 func_arm9_02030714(s32 a);
s32 func_arm9_02030794(s32 p0);
s32 func_arm9_020307FC(s32 a);
void func_arm9_02030880(SaveData *p);
void func_arm9_020308A4(SaveData *p);
u8 func_arm9_02030918(u32 mask);
void func_arm9_0203097C(void);
s32 func_arm9_020309B4(s32 id);
s32 func_arm9_02030B2C(s32 a);
void func_arm9_02030B7C(DigimonData *p, u16 m);
void func_arm9_02030BB0(DigimonData *p, u16 m);
u16 func_arm9_02030C20(DigimonData *p);
void func_arm9_02030D44(s32 id, DigimonData *o);
void func_arm9_02030F78(EvoLine *a, s32 b);
u8 func_arm9_020326C0(DigimonData *p, EvoCond *q);
DigimonData *func_arm9_02032AE4(s32 id);
DigimonData *func_arm9_02032B4C(s32 i);
Species *func_arm9_02032BA4(s32 v);
EvoData *func_arm9_02032DB8(s32 v);
u32 func_arm9_02032EAC(s32 idx);
u32 func_arm9_02032EFC(s32 idx);
s32 func_arm9_02032F74(void);
void func_arm9_020330B8(s32 a);
s32 func_arm9_020330F0(s32 v);
s16 func_arm9_02033124(void);
void func_arm9_0203315C(s32 a);
s32 func_arm9_020331D4(s32 v);
s32 func_arm9_02033958(s16 v);
s32 func_arm9_02033A94(s32 id, s32 d);
s32 func_arm9_02033B88(s32 id, s32 d);
SpeciesCount *func_arm9_02033C34(s32 idx);
s32 func_arm9_02033C64(s32 a);
void func_arm9_02033CDC(s32 id);
void func_arm9_02033D74(void);
void func_arm9_02033E30(void);
void func_arm9_02033EBC(s32 a, s32 b, s32 c);
s32 func_arm9_02033F00(s32 *a, s32 *b, s32 *c);
void func_arm9_02034194(DigimonData *p);
void func_arm9_020341A4(Lineage *p);
void func_arm9_020342E4(u8 *d, u16 *s);

/* ------------------------------------------------------------------ own data: .rodata */
/* 02033524: third argument of 0207C034 by the result of 02030794 */
const s16 D_02100F08[6] = { 18, 19, 20, 21, 22, 17 };
/* 020332D4: first argument of 0207A944 */
const u16 D_02100F14[8] = { 166, 167, 161, 168, 163, 165, 164, 162 };
/* 020333C4: second argument of 0207C034 */
const s16 D_02100F24[9] = { 0, 1, 2, 3, 4, 5, 6, 7, 8 };
/* 020336B4: first argument of 0207A944; the last is for every number above */
const u16 D_02100F36[10] = { 468, 473, 469, 475, 474, 470, 472, 471, 476, 476 };
/* 0203441C: number of a text by species, 0xec to 0x1f4 */
const u8 D_02100F4C[0x109] = {
    0, 21, 22, 23, 27, 25, 26, 24, 28, 28, 29, 29, 30, 30, 31, 31,
    32, 33, 33, 34, 35, 35, 36, 37, 38, 39, 43, 41, 42, 40, 28, 28,
    29, 29, 44, 44, 45, 45, 46, 47, 47, 48, 49, 49, 50, 51, 51, 52,
    53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68,
    69, 70, 71, 72, 73, 74, 3, 3, 3, 3, 3, 3, 3, 3, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 4, 4, 4, 4, 4, 4, 4, 4, 10,
    10, 10, 10, 10, 10, 10, 10, 9, 9, 9, 9, 9, 9, 9, 9, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 13, 13, 13, 13, 13, 13,
    13, 13, 13, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 11, 11, 11,
    11, 11, 11, 11, 11, 11, 11, 11, 14, 14, 14, 14, 14, 14, 14, 14,
    14, 14, 14, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 18,
    18, 18, 18, 18, 18, 18, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
    15, 15, 15, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 19, 19, 19,
    19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 5, 5, 5, 5, 5, 5,
    5, 5, 5, 5, 5, 5, 5, 5, 20, 20, 20, 20, 20, 20, 20, 20,
    20, 20, 20, 20, 20, 20, 20, 20, 20, 6, 6, 6, 6, 6, 6, 6,
    6, 6, 6, 6, 6, 6, 6, 6, 6,
};

/* ------------------------------------------------------------------ own data: .bss */
SaveData g_021357C8;            /* the save data */
s32 D_02135424[0xe9];           /* the last file of 02032DB8: distances of its eight records, then the records */
s32 D_021350A0[0xe1];           /* 02032C38 */
s32 D_02134E3C[0x99];           /* 02032CCC */
s32 D_02134BF8[0x91];           /* 02032BA4 */
Unk02134BF0 D_02134BF0;
s32 D_02134BEC;                 /* task of 02033E30, 0 = none */
u16 D_02134BE6;                 /* number of the file in each of the four, 0xffff = none */
u16 D_02134BE2;
u16 D_02134BE0;
u16 D_02134BE4;
u16 D_02134BEA;
u16 D_02134BE8;

/* ------------------------------------------------------------------ code */
/* 0x0202E748 */
void func_arm9_0202E748(void)
{
    D_02134BE4 = 0xffff;
    D_02134BEA = 0xffff;
    D_02134BE8 = 0xffff;
    D_02134BE6 = 0xffff;
    D_02134BE0 = 0xffff;
    D_02134BE2 = 0xffff;
    func_arm9_0202E8D8(&g_021357C8);
    func_arm9_02033EBC(0, 0, 0);
    func_arm9_02033958(1);
    sub_020dc844(g_021357C8.unk20);
}

/* This one and the next stand in the table 0211DA7C: 0203F360 calls them with the script thread, which neither reads. */
/* 0x0202E7A8 */
void func_arm9_0202E7A8(void *thread)
{
}

/* 0x0202E7AC */
void func_arm9_0202E7AC(void *thread)
{
    u16 buf[10];
    s32 h;
    DigimonData *o;
    s32 i;

    for (i = 0; i < 0x28; i++) {
        o = func_arm9_02032B4C(i);

        if (o->id == 0 || o->species == 0x9c) {
            continue;
        }
        h = sub_020cc230(o->species, 2);
        sub_0203d840((u16 *)o->name, buf);
        func_arm9_02030D44(h, o);
        o->equip[1] = 0xffff;
        o->equip[2] = 0xffff;
        o->equip[3] = 0xffff;
        o->unk9C = sub_02055848(o->id, o->level);
        func_arm9_02030480(o->id, buf);
        func_arm9_020330B8(h);
        func_arm9_02034194(o);
        func_arm9_02033D74();
    }
}

/* 0x0202E85C */
void func_arm9_0202E85C(DigimonData *p, s32 n)
{
    s32 buf[9];
    s32 i;
    for (i = 0; i < 9; i++) {
        buf[i] = 0;
    }
    while (p->level < n) {
        buf[0] = sub_02055810(p, p->level);
        p->level += sub_02055bd0(p, buf);
    }
    p->unk78[0] = 0;
}

/* 0x0202E8D8 */
void func_arm9_0202E8D8(SaveData *p)
{
    sub_0201a154(p, 0, 0x7b2c);
    sub_020297d0(p, "DSDIG2");
    p->unk230 = 0x3e8;
    p->unk25C = p->unk234 = func_arm9_0202E9AC();
    p->name[0] = 0;
    p->name[1] = -1;
    p->money = 0x64;
    p->unk248 = 0;
    p->unk3A28 = 0;
    func_arm9_0203097C();
    func_arm9_02030880(p);
    func_arm9_020308A4(p);
    sub_020cd0f8();
    p->unk4080 = 0;
    func_ov00_021FAC64(-1);
    sub_02007478(0, &D_02134BF0, 8);
    D_02134BF0.unk4 = 0xffff;
    func_arm9_0202EB48();
    func_arm9_0202EA00(0xca3);
    sub_020e5b6c();
    sub_020344e4();
}

/* 0x0202E9AC */
s32 func_arm9_0202E9AC(void) {
    s32 a = sub_02082090(0xFFFF);
    s32 b = sub_02082090(0xFFFF);
    return a * b;
}

/* 0x0202E9D0 */
u32 func_arm9_0202E9D0(void) {
    u32 v = g_021357C8.unk25C;
    do {
        do {
            v++;
        } while (v == 0);
    } while (v >= 0xffff0000u);
    g_021357C8.unk25C = v;
    return v;
}

/* 0x0202EA00 */
void func_arm9_0202EA00(s32 a)
{
    if (a >= 0x296 && a <= 0x5b5 && func_arm9_0202EAFC(a) == 0) {
        sub_0204bfa4(0xb5);
    }
    if ((a >= 0xcb2 && a <= 0xcc6) || (a >= 0xcc7 && a <= 0xcdb)) {
        if (func_arm9_0202EAFC(a + 0x3f) != 0) {
            return;
        }
    }
    sub_0202bd2c(a, g_021357C8.flags);
}

/* 0x0202EA98 */
void func_arm9_0202EA98(s32 id)
{
    if (((id >= 0xcb2 && id <= 0xcb2 + 0x14) || (id >= 0xcc7 && id <= 0xcc7 + 0x14))
        && func_arm9_0202EAFC(id + 0x3f) != 0) {
        return;
    }
    sub_0202bd68(id, g_021357C8.flags);
}

/* 0x0202EAFC */
s32 func_arm9_0202EAFC(s32 a)
{
    if (a < 0 || a >= 0x1388) {
        return 1;
    }
    switch (a) {
    case 0xc3e:
        return 0;
    default:
        return sub_0202bdac(a, g_021357C8.flags);
    }
}

/* 0x0202EB48 */
void func_arm9_0202EB48(void)
{
    s32 i;
    s32 j;
    s32 end;
    i = 0;
    do {
        func_arm9_0202EA98(i);
        i = i + 1;
    } while (i <= 0x45);
    j = 0xc1c;
    end = j + 0x63;
    do {
        func_arm9_0202EA98(j);
        j = j + 1;
    } while (j <= end);
}

/* 0x0202EB88 */
void func_arm9_0202EB88(s32 mode)
{
    switch (mode) {
    case 0:
        sub_0204f4dc();
        sub_0204fbbc();
        sub_0204b6bc(1, 1, 1, 1, 1);
        sub_0204b738(1, 1, 1, 1, 1);
        func_arm9_02030218(0);
        sub_02001fcc(1);
        sub_020016d8(4);
        sub_02001e60(2);
        sub_0200165c(8);
        sub_02000e3c(1, 0, 0);
        sub_02000e20(0);
        func_arm9_02030234(0x200010);
        func_arm9_02030254(0x200010);
        sub_02049bc8(0x1f);
        sub_02049c0c(0x1f);
        sub_02049d94(0, 1, 2, 3);
        sub_02049e24(0, 1, 2, 3);
        func_arm9_02030278(0);
        func_arm9_02030290(0);
        sub_02001d4c(0x10);
        sub_02001c94(0x20);
        sub_020015d0(0x80);
        sub_02001544(0x100);
        func_arm9_020302A8(0, 0, 0, 1);
        func_arm9_020302D4(2, 0, 2, 4);
        func_arm9_02030300(2, 0, 4, 5, 0);
        func_arm9_02030334(1, 0, 6, 6, 0);
        func_arm9_02030368(1, 0, 0, 1);
        func_arm9_02030394(1, 0, 4, 6, 0);
        func_arm9_020303C8(1, 0, 2, 3);
        func_arm9_020303F4(1, 0, 6, 4, 0);
        break;
    case 1:
        sub_0204b6bc(1, 1, 1, 1, 1);
        sub_02001fcc(1);
        sub_02001e60(2);
        sub_02000e3c(1, 0, 0);
        sub_02000e20(0);
        func_arm9_02030234(0x200010);
        sub_02049bc8(0x1f);
        sub_02049d94(0, 1, 3, 2);
        func_arm9_02030278(0);
        func_arm9_02030290(0);
        sub_02001d4c(0x10);
        sub_02001c94(0x20);
        func_arm9_020303C8(1, 0, 0, 1);
        func_arm9_02030368(1, 0, 2, 3);
        func_arm9_02030394(1, 0, 4, 4, 0);
        func_arm9_020303F4(1, 0, 6, 5, 0);
        sub_0204b62c(0, 0, 0);
        sub_0204b62c(1, 0, 0);
        sub_0204b62c(2, 0, 0);
        sub_0204b62c(3, 0, 0);
        break;
    case 2:
        sub_0204b738(1, 1, 1, 1, 1);
        sub_020016d8(4);
        sub_0200165c(8);
        sub_02000e3c(1, 0, 0);
        sub_02000e20(0);
        func_arm9_02030254(0x200010);
        sub_02049c0c(0x1f);
        sub_02049e24(0, 1, 3, 2);
        func_arm9_02030278(0);
        func_arm9_02030290(0);
        sub_020015d0(0x80);
        sub_02001544(0x100);
        func_arm9_020302D4(1, 0, 0, 1);
        func_arm9_020302A8(1, 0, 2, 3);
        func_arm9_02030300(1, 0, 4, 4, 0);
        func_arm9_02030334(1, 0, 6, 5, 0);
        sub_0204b64c(0, 0, 0);
        sub_0204b64c(1, 0, 0);
        sub_0204b64c(2, 0, 0);
        sub_0204b64c(3, 0, 0);
        break;
    case 3:
        sub_0204b6bc(1, 1, 1, 1, 1);
        sub_02001fcc(1);
        sub_02001e60(2);
        sub_02000e3c(1, 0, 0);
        sub_02000e20(0);
        func_arm9_02030234(0x200010);
        sub_02049bc8(0x1f);
        sub_02049d94(3, 2, 1, 0);
        func_arm9_02030278(0);
        func_arm9_02030290(0);
        sub_02001d4c(0x10);
        sub_02001c94(0x20);
        func_arm9_020303F4(0, 1, 0, 1, 0);
        func_arm9_02030394(1, 0, 2, 4, 0);
        func_arm9_020303C8(1, 0, 4, 5);
        func_arm9_02030368(1, 0, 6, 6);
        break;
    case 4:
        sub_0204b6bc(1, 1, 1, 1, 1);
        sub_02001fcc(1);
        sub_02001e60(2);
        sub_02000e3c(1, 0, 0);
        sub_02000e20(0);
        func_arm9_02030234(0x200010);
        sub_02049bc8(0x1f);
        sub_02049d94(0, 1, 2, 3);
        func_arm9_02030278(0);
        func_arm9_02030290(0);
        sub_02001d4c(0x10);
        sub_02001c94(0x20);
        func_arm9_020303F4(1, 0, 0, 5, 0);
        func_arm9_02030394(1, 0, 2, 4, 0);
        func_arm9_020303C8(0, 0, 4, 1);
        func_arm9_02030368(0, 0, 6, 3);
        sub_0204b62c(0, 0, 0);
        sub_0204b62c(1, 0, 0);
        sub_0204b62c(2, 0, 0);
        sub_0204b62c(3, 0, 0);
        break;
    case 11:
    case 14:
        sub_0204f4dc();
        sub_0204fbbc();
        func_arm9_02030218(1);
        sub_0204b6bc(1, 1, 1, 1, 1);
        sub_0204b738(1, 1, 1, 1, 1);
        sub_02001fcc(1);
        sub_020016d8(4);
        sub_02001e60(2);
        sub_0200165c(8);
        sub_02000e3c(1, 0, 0);
        sub_02000e20(0);
        func_arm9_02030234(0x200010);
        func_arm9_02030254(0x200010);
        sub_02049bc8(0x1f);
        sub_02049c0c(0x1f);
        sub_02049d94(0, 1, 2, 3);
        sub_02049e24(0, 1, 2, 3);
        func_arm9_02030278(0);
        func_arm9_02030290(0);
        sub_02001d4c(0x10);
        sub_02001c94(0x20);
        sub_020015d0(0x80);
        sub_02001544(0x100);
        func_arm9_020303F4(1, 0, 0, 5, 0);
        func_arm9_02030394(1, 0, 2, 4, 0);
        func_arm9_020303C8(0, 0, 4, 1);
        func_arm9_02030368(0, 0, 6, 3);
        func_arm9_02030334(0, 0, 0, 5, 0);
        func_arm9_02030300(0, 0, 2, 4, 0);
        func_arm9_020302D4(0, 0, 4, 1);
        func_arm9_020302A8(0, 0, 6, 3);
        break;
    case 15:
    case 16:
    case 18:
        sub_0204f4dc();
        sub_0204fbbc();
        func_arm9_02030218(1);
        sub_0204b6bc(1, 1, 1, 1, 1);
        sub_0204b738(1, 1, 1, 1, 1);
        sub_02001fcc(1);
        sub_020016d8(4);
        sub_02001e60(2);
        sub_0200165c(8);
        sub_02000e3c(1, 0, 0);
        sub_02000e20(0);
        func_arm9_02030234(0x200010);
        func_arm9_02030254(0x200010);
        sub_02049bc8(0x1f);
        sub_02049c0c(0x1f);
        sub_02049d94(0, 1, 2, 3);
        sub_02049e24(0, 1, 2, 3);
        func_arm9_02030278(0);
        func_arm9_02030290(0);
        sub_02001d4c(0x10);
        sub_02001c94(0x20);
        sub_020015d0(0x80);
        sub_02001544(0x100);
        func_arm9_020303F4(1, 0, 0, 5, 0);
        func_arm9_02030394(1, 0, 2, 3, 0);
        func_arm9_020303C8(0, 0, 4, 2);
        func_arm9_02030368(0, 0, 6, 1);
        func_arm9_02030334(0, 0, 0, 5, 0);
        func_arm9_02030300(0, 0, 2, 3, 0);
        func_arm9_020302D4(0, 0, 4, 2);
        func_arm9_020302A8(0, 0, 6, 1);
        break;
    case 5:
        sub_0204b738(1, 1, 1, 1, 1);
        sub_020016d8(4);
        sub_0200165c(8);
        sub_02000e20(0);
        func_arm9_02030254(0x200010);
        sub_02049c0c(0x1f);
        sub_02049e24(0, 1, 2, 3);
        func_arm9_02030278(0);
        func_arm9_02030290(0);
        sub_020015d0(0x80);
        sub_02001544(0x100);
        func_arm9_02030334(0, 0, 0, 5, 0);
        func_arm9_02030300(0, 0, 2, 4, 0);
        func_arm9_020302D4(0, 0, 4, 1);
        func_arm9_020302A8(0, 0, 6, 3);
        sub_0204b64c(0, 0, 0);
        sub_0204b64c(1, 0, 0);
        sub_0204b64c(2, 0, 0);
        sub_0204b64c(3, 0, 0);
        break;
    case 7:
        sub_0204f4dc();
        sub_0204fbbc();
        sub_0204b6bc(1, 1, 1, 1, 1);
        sub_0204b738(1, 0, 1, 1, 1);
        func_arm9_02030218(0);
        sub_02001fcc(1);
        sub_020016d8(4);
        sub_02001e60(2);
        sub_0200165c(8);
        sub_02000e3c(1, 0, 0);
        sub_02000e20(0);
        func_arm9_02030234(0x200010);
        func_arm9_02030254(0x200010);
        sub_02049bc8(0x1f);
        sub_02049c0c(0x1f);
        sub_02049d94(0, 1, 2, 3);
        sub_02049e24(0, 1, 2, 3);
        func_arm9_02030278(0);
        func_arm9_02030290(0);
        sub_02001d4c(0x10);
        sub_02001c94(0x20);
        sub_020015d0(0x80);
        sub_02001544(0x100);
        func_arm9_020302A8(1, 0, 0, 1);
        func_arm9_020302D4(1, 0, 2, 2);
        func_arm9_02030300(1, 0, 4, 3, 0);
        func_arm9_02030334(1, 0, 6, 4, 0);
        func_arm9_02030368(1, 0, 0, 1);
        func_arm9_020303C8(1, 0, 2, 2);
        func_arm9_02030394(1, 0, 4, 3, 0);
        func_arm9_020303F4(1, 0, 6, 4, 0);
        break;
    case 8:
        sub_0204f4dc();
        sub_0204fbbc();
        sub_0204b6bc(1, 0, 1, 1, 1);
        sub_0204b738(1, 0, 1, 1, 1);
        func_arm9_02030218(0);
        sub_02001fcc(1);
        sub_020016d8(4);
        sub_02001e60(2);
        sub_0200165c(8);
        sub_02000e3c(1, 3, 0);
        sub_02000e20(3);
        func_arm9_02030234(0x200010);
        func_arm9_02030254(0x200010);
        sub_02049bc8(0x1f);
        sub_02049c0c(0x1f);
        sub_02049d94(3, 1, 0, 2);
        sub_02049e24(3, 2, 1, 0);
        func_arm9_02030278(0);
        func_arm9_02030290(0);
        sub_02001d4c(0x10);
        sub_02001c94(0x20);
        sub_020015d0(0x80);
        sub_02001544(0x100);
        func_arm9_02030334(1, 0, 0, 1, 0);
        func_arm9_02030300(1, 0, 2, 2, 0);
        func_arm9_020302D4(1, 0, 4, 3);
        func_arm9_02030428(1, 0, 6, 5);
        func_arm9_020303F4(1, 0, 0, 1, 0);
        func_arm9_02030394(1, 0, 2, 2, 0);
        func_arm9_02030454(1, 0, 4, 3);
        func_arm9_020303C8(1, 0, 6, 4);
        break;
    case 9:
        sub_0204f4dc();
        sub_0204fbbc();
        sub_0204b6bc(1, 0, 1, 1, 1);
        sub_0204b738(1, 0, 1, 1, 1);
        func_arm9_02030218(0);
        sub_02001fcc(1);
        sub_020016d8(4);
        sub_02001e60(2);
        sub_0200165c(8);
        sub_02000e3c(1, 0, 0);
        sub_02000e20(0);
        func_arm9_02030234(0x200010);
        func_arm9_02030254(0x200010);
        sub_02049bc8(0x1f);
        sub_02049c0c(0x1f);
        sub_02049d94(3, 2, 1, 0);
        sub_02049e24(3, 2, 1, 0);
        func_arm9_02030278(0);
        func_arm9_02030290(0);
        sub_02001d4c(0x10);
        sub_02001c94(0x20);
        sub_020015d0(0x80);
        sub_02001544(0x100);
        func_arm9_02030334(1, 0, 0, 1, 0);
        func_arm9_02030300(1, 0, 2, 2, 0);
        func_arm9_020302D4(1, 0, 4, 3);
        func_arm9_020302A8(1, 0, 6, 5);
        func_arm9_020303F4(1, 0, 0, 1, 0);
        func_arm9_02030394(1, 0, 2, 2, 0);
        func_arm9_020303C8(1, 0, 4, 3);
        func_arm9_02030368(1, 0, 6, 5);
        break;
    case 10:
        sub_0204f4dc();
        sub_0204fbbc();
        sub_0204b6bc(1, 0, 1, 1, 1);
        sub_0204b738(1, 0, 1, 1, 1);
        func_arm9_02030218(0);
        sub_02001fcc(1);
        sub_020016d8(4);
        sub_02001e60(2);
        sub_0200165c(8);
        sub_02000e3c(1, 0, 0);
        sub_02000e20(0);
        func_arm9_02030234(0x200010);
        func_arm9_02030254(0x200010);
        sub_02049bc8(0x1f);
        sub_02049c0c(0x1f);
        sub_02049d94(0, 2, 1, 3);
        sub_02049e24(3, 2, 1, 0);
        func_arm9_02030278(0);
        func_arm9_02030290(0);
        sub_02001d4c(0x10);
        sub_02001c94(0x20);
        sub_020015d0(0x80);
        sub_02001544(0x100);
        func_arm9_02030334(1, 0, 0, 1, 0);
        func_arm9_02030300(1, 0, 2, 2, 0);
        func_arm9_020302D4(1, 0, 4, 3);
        func_arm9_020302A8(1, 0, 6, 5);
        func_arm9_02030368(1, 0, 6, 5);
        func_arm9_02030394(1, 0, 2, 2, 0);
        func_arm9_020303C8(1, 0, 4, 3);
        func_arm9_020303F4(1, 0, 0, 1, 0);
        break;
    case 12:
        sub_0204b738(1, 1, 1, 1, 1);
        sub_020016d8(4);
        sub_0200165c(8);
        sub_02000e3c(1, 0, 0);
        sub_02000e20(0);
        func_arm9_02030254(0x200010);
        sub_02049c0c(0x1f);
        sub_02049e24(0, 1, 3, 2);
        func_arm9_02030278(0);
        func_arm9_02030290(0);
        sub_020015d0(0x80);
        sub_02001544(0x100);
        func_arm9_020302D4(1, 0, 0, 1);
        func_arm9_020302A8(1, 0, 2, 2);
        func_arm9_02030300(1, 0, 4, 3, 0);
        func_arm9_02030334(1, 0, 6, 5, 0);
        break;
    case 13:
        sub_0204f4dc();
        sub_0204fbbc();
        sub_0204b6bc(1, 1, 1, 1, 1);
        sub_0204b738(1, 1, 1, 1, 1);
        func_arm9_02030218(1);
        sub_02001fcc(1);
        sub_020016d8(4);
        sub_02001e60(2);
        sub_0200165c(8);
        sub_02000e3c(1, 0, 0);
        sub_02000e20(0);
        func_arm9_02030234(0x200010);
        func_arm9_02030254(0x200010);
        sub_02049bc8(0x1f);
        sub_02049c0c(0x1f);
        sub_02049d94(3, 2, 1, 0);
        sub_02049e24(3, 2, 1, 0);
        func_arm9_02030278(0);
        func_arm9_02030290(0);
        sub_02001d4c(0x10);
        sub_02001c94(0x20);
        sub_020015d0(0x80);
        sub_02001544(0x100);
        func_arm9_02030334(1, 0, 0, 1, 0);
        func_arm9_02030300(1, 0, 2, 3, 0);
        func_arm9_020302D4(1, 0, 4, 5);
        func_arm9_020302A8(1, 0, 6, 6);
        func_arm9_020303F4(1, 0, 0, 1, 0);
        func_arm9_02030394(1, 0, 2, 3, 0);
        func_arm9_020303C8(1, 0, 4, 5);
        func_arm9_02030368(1, 0, 6, 6);
        break;
    case 17:
        sub_0204b6bc(1, 1, 1, 1, 1);
        sub_02001fcc(1);
        sub_02001e60(2);
        sub_02000e3c(1, 0, 0);
        func_arm9_02030234(0x200010);
        sub_02049bc8(0x1f);
        sub_02049d94(0, 1, 3, 2);
        func_arm9_02030278(0);
        func_arm9_02030290(0);
        sub_02001d4c(0x10);
        sub_02001c94(0x20);
        func_arm9_020303C8(1, 0, 0, 1);
        func_arm9_02030368(1, 0, 2, 3);
        func_arm9_02030394(1, 0, 4, 4, 0);
        func_arm9_020303F4(1, 0, 6, 5, 0);
        sub_0204b62c(0, 0, 0);
        sub_0204b62c(1, 0, 0);
        sub_0204b62c(2, 0, 0);
        sub_0204b62c(3, 0, 0);
        break;
    case 19:
        sub_0204f4dc();
        sub_0204fbbc();
        func_arm9_02030218(0);
        sub_0204b6bc(1, 1, 1, 1, 1);
        sub_0204b738(1, 1, 1, 1, 1);
        sub_02001fcc(1);
        sub_020016d8(4);
        sub_02001e60(2);
        sub_0200165c(8);
        sub_02000e3c(1, 0, 0);
        sub_02000e20(0);
        func_arm9_02030234(0x200010);
        func_arm9_02030254(0x200010);
        sub_02049bc8(0x1f);
        sub_02049c0c(0x1f);
        sub_02049e24(0, 1, 2, 3);
        sub_0204e82c(0, 2);
        sub_02049d94(0, 3, 1, 2);
        sub_0204b62c(2, 0, 0);
        func_arm9_02030278(0);
        func_arm9_02030290(0);
        sub_02001d4c(0x10);
        sub_02001c94(0x20);
        sub_020015d0(0x80);
        sub_02001544(0x100);
        func_arm9_020303F4(1, 0, 0, 5, 0);
        func_arm9_02030394(1, 0, 2, 4, 0);
        func_arm9_020303C8(1, 0, 4, 1);
        func_arm9_02030368(0, 0, 6, 3);
        func_arm9_02030334(0, 0, 0, 5, 0);
        func_arm9_02030300(0, 0, 2, 4, 0);
        func_arm9_020302D4(0, 0, 4, 1);
        func_arm9_020302A8(0, 0, 6, 3);
        break;
    }
}

/* 0x02030218 */
void func_arm9_02030218(s16 p0)
{
    u16 *reg = (u16 *)REG_POWCNT_ADDR;
    *reg = (*reg & ~0x8000) | (p0 << 15);
}

/* 0x02030234 */
void func_arm9_02030234(u32 p0)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xFFCFFFEF) | p0;
}

/* 0x02030254 */
void func_arm9_02030254(u32 a) {
    volatile u32 *r = (volatile u32 *)REG_DB_DISPCNT_ADDR;
    *r = (*r & 0xFFCFFFEF) | a;
}

/* 0x02030278 */
void func_arm9_02030278(s32 a) {
    u32 *reg = (u32 *)REG_DISPCNT_ADDR;
    *reg = (*reg & ~0x38000000) | (a << 27);
}

/* 0x02030290 */
void func_arm9_02030290(s32 a) {
    u32 *reg = (u32 *)REG_DISPCNT_ADDR;
    *reg = (*reg & ~0x07000000) | (a << 24);
}

/* 0x020302A8 */
void func_arm9_020302A8(s16 param_1, s16 param_2, s16 param_3, s16 param_4)
{
    u16 *r = (u16 *)REG_DB_BG3CNT_ADDR;

    *r = (*r & 0x43) | param_1 << 14 | param_2 << 7 | param_3 << 8 | param_4 << 2;
}

/* 0x020302D4 */
void func_arm9_020302D4(s16 param_1, s16 param_2, s16 param_3, s16 param_4)
{
    u16 *r = (u16 *)REG_DB_BG2CNT_ADDR;

    *r = (*r & 0x43) | param_1 << 14 | param_2 << 7 | param_3 << 8 | param_4 << 2;
}

/* 0x02030300 */
void func_arm9_02030300(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    u16 *reg = (u16 *)REG_DB_BG1CNT_ADDR;
    *reg = (*reg & 0x43) | (a << 14) | (b << 7) | (c << 8) | (d << 2) | (e << 13);
}

/* 0x02030334 */
void func_arm9_02030334(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    u16 *reg = (u16 *)REG_DB_BG0CNT_ADDR;
    *reg = (*reg & 0x43) | (a << 14) | (b << 7) | (c << 8) | (d << 2) | (e << 13);
}

/* 0x02030368 */
void func_arm9_02030368(s16 param_1, s16 param_2, s16 param_3, s16 param_4)
{
    u16 *r = (u16 *)REG_BG3CNT_ADDR;

    *r = (*r & 0x43) | param_1 << 14 | param_2 << 7 | param_3 << 8 | param_4 << 2;
}

/* 0x02030394 */
void func_arm9_02030394(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    u16 *reg = (u16 *)REG_BG1CNT_ADDR;
    *reg = (*reg & 0x43) | (a << 14) | (b << 7) | (c << 8) | (d << 2) | (e << 13);
}

/* 0x020303C8 */
void func_arm9_020303C8(s16 param_1, s16 param_2, s16 param_3, s16 param_4)
{
    u16 *r = (u16 *)REG_BG2CNT_ADDR;

    *r = (*r & 0x43) | param_1 << 14 | param_2 << 7 | param_3 << 8 | param_4 << 2;
}

/* 0x020303F4 */
void func_arm9_020303F4(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    u16 *reg = (u16 *)REG_BG0CNT_ADDR;
    *reg = (*reg & 0x43) | (a << 14) | (b << 7) | (c << 8) | (d << 2) | (e << 13);
}

/* 0x02030428 */
void func_arm9_02030428(s16 param_1, s16 param_2, s16 param_3, s16 param_4)
{
    u16 *r = (u16 *)REG_DB_BG3CNT_ADDR;

    *r = (*r & 0x43) | param_1 << 14 | param_4 << 2 | param_3 << 8 | param_2 << 13;
}

/* 0x02030454 */
void func_arm9_02030454(s16 param_1, s16 param_2, s16 param_3, s16 param_4)
{
    u16 *r = (u16 *)REG_BG3CNT_ADDR;

    *r = (*r & 0x43) | param_1 << 14 | param_4 << 2 | param_3 << 8 | param_2 << 13;
}

/* 0x02030480 */
void func_arm9_02030480(s32 id, u16 *name)
{
    DigimonData *p = func_arm9_02032AE4(id);
    sub_0203d840(name, (u16 *)p->name);
}

/* 0x020304A0 */
void func_arm9_020304A0(DigimonData *o)
{
    u32 k;
    u8 *a;
    u8 *b;
    b = (u8 *)sub_0203d720(o->species);
    a = (u8 *)o->name;
    k = 9;
    do { u8 t0 = b[0], t1 = b[1]; b += 2; a[0] = t0; a[1] = t1; a += 2; } while (--k);
    o->name[8] = -1;
}

/* 0x020304EC */
u16 *func_arm9_020304EC(DigimonData *p)
{
    return (u16 *)p->name;
}

/* 0x020304F4 */
s32 func_arm9_020304F4(void)
{
    s32 i; s32 n; DigimonData *p; i = n = 0; do { p = func_arm9_02032B4C(i); i++; if (p->id != 0) { n++; } } while (i < 0x28); return n;
}

/* 0x02030528 */
s32 func_arm9_02030528(s32 a)
{
 s32 r1; void *r2;
 if (func_arm9_02032AE4(a) == 0) return 99;
 r1 = func_arm9_02030B2C(a); r2 = sub_020cd7fc(a);
if (r1 != -1) return 1; if (r2 != 0) return 0; return 2;
}

/* 0x02030574 */
s32 func_arm9_02030574(s32 v)
{
    s32 i;
    s32 n;
    n = 0;
    i = 0;
    do {
        DigimonData *p = func_arm9_02032B4C(i);
        if (p->id != 0 && p->species == v) {
            n++;
        }
        i++;
    } while (i < 0x28);
    return n;
}

/* 0x020305B8 */
s32 func_arm9_020305B8(u8 v)
{
    s32 i;
    s32 n;
    n = 0;
    i = 0;
    do {
        DigimonData *p = func_arm9_02032B4C(i);
        if (p->id != 0 && p->unk1D == v) {
            n++;
        }
        i++;
    } while (i < 0x28);
    return n;
}

/* 0x020305FC */
s32 func_arm9_020305FC(u8 v)
{
    s32 i;
    s32 n;
    n = 0;
    i = 0;
    do {
        DigimonData *p = func_arm9_02032B4C(i);
        if (p->id != 0 && p->unk1A == v) {
            n++;
        }
        i++;
    } while (i < 0x28);
    return n;
}

/* 0x02030640 */
s32 func_arm9_02030640(u8 t)
{
    s32 i;
    s32 n;
    if (t == 5) {
        t = 3;
    }
    i = n = 0;
    do {
        DigimonData *p = func_arm9_02032B4C(i);
        u32 k = p->stage;
        if (k == 5) {
            k = 3;
        }
        if (p->id != 0 && k == t) {
            n++;
        }
        i++;
    } while (i < 0x28);
    return n;
}

/* 0x02030698 */
s32 func_arm9_02030698(s32 i)
{
    return D_020F8D08[i].unk4;
}

/* 0x020306A8 */
s32 func_arm9_020306A8(s32 v)
{
    s32 i = 0;
    do {
        if (v == D_020F8D08[i].unk4) {
            return i;
        }
        i++;
    } while (i < 0x3a4);
    return -1;
}

/* 0x020306DC */
s32 func_arm9_020306DC(s32 i)
{
    return D_020F8D08[i].unk8;
}

/* 0x020306EC */
u16 func_arm9_020306EC(s32 i)
{
    return D_020F8D08[i].unkC;
}

/* 0x02030700 */
u16 func_arm9_02030700(s32 i)
{
    return D_020F8D08[i].unkE;
}

/* 0x02030714 */
s32 func_arm9_02030714(s32 a)
{
    if (a >= 0x41 && a < 0x60) {
        return 0;
    }
    if (a >= 0x61 && a < 0xa7) {
        return 1;
    }
    if (a >= 0xa8 && a < 0x11f) {
        return 2;
    }
    if (a >= 0x120 && a < 0x190) {
        return 3;
    }
    if (a >= 0x191 && a < 0x191 + 100) {
        return 4;
    }
    return 0;
}

/* 0x02030794 */
s32 func_arm9_02030794(s32 p0)
{
    if (p0 >= 0 && p0 < 0x40) {
        return 5;
    }
    return func_arm9_02030714(p0);
}

/* 0x020307B4 */
u16 func_arm9_020307B4(u16 a)
{
    switch (a) {
    case 1:
        if (func_arm9_0202EAFC(0xbbf) != 0) {
            return 7;
        }
        return 6;
    case 0:
        if (func_arm9_0202EAFC(0xbbf) != 0) {
            return 3;
        }
        return 2;
    }
    return a;
}

/* 0x020307FC */
s32 func_arm9_020307FC(s32 a)
{
    switch (a) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: case 5: return 3;
    case 4: return 4;
    default: while (1) {}
    }
}

/* 0x02030850 */
s32 func_arm9_02030850(s32 idx) {
    if (idx < 0 || idx >= 0x309) return -1;
    return func_arm9_02032BA4(idx)->unk3;
}

/* 0x02030880 */
void func_arm9_02030880(SaveData *p) {
    s32 i = 0;
    DigimonData *q = p->digimon;
    do {
        i = i + 1;
        q->species = -1;
        q = q + 1;
    } while (i < 0x28);
}

/* 0x020308A4 */
void func_arm9_020308A4(SaveData *base)
{
    s32 i;
    BagStack *q;
    u16 *r;
    ItemSlot *p;
    q = base->stacks;
    r = base->unk46F8;
    p = base->bag;
    for (i = 0; i < 99; i++) {
        p->kind = 0xffff;
        p++;
    }
    for (i = 0; i < 0x39; i++) {
        q[i].id = 0xffff;
    }
    for (i = 0; i < 0x83; i++) {
        r[i] = 0xffff;
    }
}

/* 0x02030918 */
u8 func_arm9_02030918(u32 mask)
{
    u8 list[8];
    u16 n = 0;
    s32 i;
    for (i = 0; i < 8; i++) {
        if ((mask & (1 << i)) != 0) {
            list[n] = i;
            n++;
        }
    }
    return list[(u8)(sub_02082090(0xffff) % n)];
}

/* 0x0203097C */
void func_arm9_0203097C(void) {
    s32 i;
    for (i = 0; i < 10; i++) {
        g_021357C8.unk260[i] = 0;
    }
}

/* 0x020309A4 */
void func_arm9_020309A4(s32 i, s32 v)
{
    g_021357C8.unk260[i] = v;
}

/* 0x020309B4 */
s32 func_arm9_020309B4(s32 id)
{
    s32 *T = g_021357C8.unk260;
    s32 i;
    s32 n;
    s32 j;
    s32 m;

    for (i = 0; i < 10; i++) {
        if (id == T[i]) {
            T[i] = 0;
            break;
        }
    }
    if (i == 10) return -1;
    sub_0205f204(id, 2);
    sub_0205f204(id, 1);
    sub_0205f204(id, 0);
    if (i < 5) {
        n = 0;
        for (m = 0; m < 5; m++) {
            if (T[m] != 0) n++;
        }
        if (n < 3) {
            for (j = 0; j < 5; j++) {
                if (T[j + 5] != 0) {
                    m = 0;
                    while (T[m] != 0) m++;
                    T[m] = T[j + 5];
                    T[j + 5] = 0;
                    break;
                }
            }
        }
    }
    if (i == 10) i = -1;
    return i;
}

/* 0x02030AB0 */
s32 func_arm9_02030AB0(s32 h)
{
    s32 *T = g_021357C8.unk260;
    s32 i = 0;
    do {
        if (h == T[i]) {
            T[i] = 0;
            break;
        }
        i++;
    } while (i < 10);
    if (i == 10) {
        return -1;
    }
    sub_0205f204(h, 2);
    sub_0205f204(h, 1);
    sub_0205f204(h, 0);
    return i;
}

/* 0x02030B1C */
s32 func_arm9_02030B1C(s32 i)
{
    return g_021357C8.unk260[i];
}

/* 0x02030B2C */
s32 func_arm9_02030B2C(s32 a)
{
    s32 i;
    i = 0;
    do {
        if (a == g_021357C8.unk260[i]) {
            break;
        }
        i++;
    } while (i < 10);
    if (i == 10) {
        i = -1;
    }
    return i;
}

/* 0x02030B64 */
void func_arm9_02030B64(s32 id, u16 m)
{
    DigimonData *r = func_arm9_02032AE4(id);
    func_arm9_02030B7C(r, m);
}

/* 0x02030B7C */
void func_arm9_02030B7C(DigimonData *p, u16 m)
{
    if (p == 0) {
        return;
    }
    p->flags = p->flags | m;
}

/* 0x02030B98 */
void func_arm9_02030B98(s32 id, u16 m)
{
    DigimonData *r = func_arm9_02032AE4(id);
    func_arm9_02030BB0(r, m);
}

/* 0x02030BB0 */
void func_arm9_02030BB0(DigimonData *p, u16 m)
{
    if (p == 0) {
        s32 i;
        for (i = 0; i < 0x28; i++) {
            if (g_021357C8.digimon[i].id != 0) {
                g_021357C8.digimon[i].flags &= ~m;
            }
        }
        return;
    }
    p->flags &= ~m;
}

/* 0x02030C10 */
u16 func_arm9_02030C10(s32 id)
{
    return func_arm9_02030C20(func_arm9_02032AE4(id));
}

/* 0x02030C20 */
u16 func_arm9_02030C20(DigimonData *p)
{
    if (p != NULL) {
        return p->flags;
    }
    return 0;
}

/* 0x02030C34 */
s32 func_arm9_02030C34(void) {
    s32 i = 0;
    s32 n = 0;
    do {
        s32 v = g_021357C8.unk260[i];
        i++;
        if (v != 0) {
            n++;
        }
    } while (i < 10);
    return n;
}

/* 0x02030C64 */
s32 func_arm9_02030C64(s32 a)
{
    s32 i;
    DigimonData *o;
    DigimonData *tbl = g_021357C8.digimon;

    for (i = 0; i < 0x28; i++) {
        if (tbl[i].id == 0) {
            o = &tbl[i];
            sub_02007528(o, 0, 0x164);
            tbl[i].id = func_arm9_0202E9D0();
            func_arm9_02030D44(a, o);
            tbl[i].equip[1] = 0xffff;
            tbl[i].equip[2] = 0xffff;
            tbl[i].equip[3] = 0xffff;
            tbl[i].unk9C = sub_02055848(tbl[i].id, tbl[i].level);
            func_arm9_020330B8(a);
            func_arm9_020341A4(&o->lineage);
            func_arm9_02033D74();
            return i;
        }
    }
    return -1;
}

/* 0x02030D14 */
void func_arm9_02030D14(s32 id) {
    DigimonData *q = func_arm9_02032AE4(id);
    if (q == 0) {
        return;
    }
    func_arm9_020309B4(id);
    sub_020cd744(id);
    q->id = 0;
}

/* 0x02030D44 */
void func_arm9_02030D44(s32 id, DigimonData *o)
{
    Species *s;
    u16 *t;
    s32 i;
    s32 j;
    s32 k;

    s = func_arm9_02032BA4(id);
    t = sub_0203d720(id);
    o->species = id;
    {
        u32 k2;
        u8 *b;
        u8 *a;
        a = (u8 *)o->name;
        b = (u8 *)t;
        k2 = 8;
        do {
            u8 t0 = b[0];
            u8 t1 = b[1];
            b += 2;
            a[0] = t0;
            a[1] = t1;
            a += 2;
        } while (--k2);
    }
    o->name[8] = -1;
    o->unk1A = s->unk3;
    o->unk1B = s->unk3C;
    o->growth = s->growth;
    o->unk1D = func_arm9_02030918(s->unk27);
    o->stage = func_arm9_02030714(id);
    o->skill[0] = s->skill[0];
    o->skill[1] = s->skill[1];
    o->skill[2] = s->skill[2];
    o->skill[3] = s->skill[3];
    i = 0;
    do {
        if (o->skill[i] == 0xff) {
            o->skill[i] = -1;
        }
        i = i + 1;
    } while (i < 4);
    o->unk2C[0] = id;
    o->unk2C[1] = -1;
    o->unk2C[2] = -1;
    o->unk2C[3] = -1;
    o->equip[0] = s->equip[0];
    o->equip[1] = s->equip[1];
    o->equip[2] = s->equip[2];
    o->equip[3] = s->equip[3];
    o->equip[4] = 0xffff;
    o->equip[5] = 0xffff;
    o->equip[6] = 0xffff;
    o->unk62[0] = 0xffff;
    o->unk62[1] = 0xffff;
    o->unk62[2] = 0xffff;
    o->unk62[3] = 0xffff;
    o->unk62[4] = 0xffff;
    o->unk62[5] = 0xffff;
    o->unk62[6] = 0xffff;
    o->resist[0] = s->resist[0];
    o->resist[1] = s->resist[1];
    o->resist[2] = s->resist[2];
    o->resist[3] = s->resist[3];
    o->resist[4] = s->resist[4];
    o->resist[5] = s->resist[5];
    o->resist[6] = s->resist[6];
    o->resist[7] = s->resist[7];
    o->hp = s->hp;
    o->hpMax = s->hp;
    o->mp = s->mp;
    o->mpMax = s->mp;
    o->stat[0] = s->stat[0];
    o->stat[1] = s->stat[1];
    o->stat[2] = s->stat[2];
    o->stat[3] = s->stat[3];
    o->unk50 = s->unk12;
    o->unk52 = s->unk14;
    o->unk70 = 0x21;
    o->unk72 = 0;
    o->level = s->level;
    o->unk9C = sub_02055810(o, o->level);
    o->unk124 = 0;
    o->flags = 0;
    j = 0;
    do {
        o->unk78[j] = 0;
        j = j + 1;
    } while (j < 9);
    k = 0;
    do {
        o->unkA0[k] = 0;
        k = k + 1;
    } while (k < 8);
    func_arm9_02030F78(&o->line, id);
}

/* 0x02030F78 */
void func_arm9_02030F78(EvoLine *a, s32 b)
{
    s32 n;
    s32 k;
    s32 i;
    EvoData *p;

    k = func_arm9_02030714(b);
    a->stages = 0;
    switch (k) {
    case 0:
        a->stages = a->stages | 0x1c;
        a->stage = 0;
        n = 1;
        break;
    case 1:
        a->stages = a->stages | 0x18;
        a->stage = 1;
        n = 2;
        break;
    case 2:
        a->stages = a->stages | 0x10;
        a->stage = 2;
        n = 3;
        break;
    case 3:
    case 5:
        a->stage = 3;
        n = 4;
        break;
    case 4:
        a->stage = 4;
        n = 5;
        break;
    }
    sub_0202bd2c(b, a->seen);
    sub_0201a154(a->species, -1, 0x14);
    p = func_arm9_02032DB8(b);
    i = n - 1;
    a->species[i] = b;
    for (; i >= 1; i--) {
        if (p->from == -1) {
            return;
        }
        sub_0202bd2c(p->from, a->seen);
        a->species[i - 1] = p->from;
        p = func_arm9_02032DB8(p->from);
    }
}

/* 0x0203109C */
s32 func_arm9_0203109C(DigimonData *mon, s32 id, s16 *skill)
{
    EvoLine *line;
    Species *base;
    DigimonData *next;
    const GrowthRate *growth;
    u8 from;
    u8 to;
    s32 slot;
    s32 i;
    s32 q;

    *skill = -1;
    if (id < 0x41 || id >= 0x1f5) {
        return 0;
    }

    line = &mon->line;
    from = func_arm9_02030714(mon->species);
    to = func_arm9_02030714(id);
    slot = 0;
    switch (from) {
    case 0:
        if (to != 1) {
            return 0;
        }
        slot = 1;
        break;
    case 1:
        if (to != 2) {
            return 0;
        }
        slot = 2;
        break;
    case 2:
        if (to != 3 && to != 5) {
            return 0;
        }
        slot = 3;
        break;
    case 3:
    case 5:
        if (to != 4) {
            return 0;
        }
        slot = 4;
        break;
    case 4:
        return 0;
    }

    switch (line->stage) {
    case 0:
        line->stage = to;
        line->stages = 0x18;
        break;
    case 1:
        line->stage = to;
        line->stages = 0x10;
        break;
    case 2:
        line->stage = to;
        line->stages = 0;
        break;
    case 3:
    case 5:
        line->stage = to;
        line->stages = 0;
        break;
    case 4:
        break;
    }
    if (slot == 0) {
        return 0;
    }

    sub_0202bd2c(id, line->seen);
    line->species[slot] = id;
    base = func_arm9_02032BA4(id);
    next = sub_0204a05c(sizeof(DigimonData));
    sub_0201a0e8(next, mon, sizeof(DigimonData));
    next->species = id;
    next->unk1A = base->unk3;
    next->unk1B = base->unk3C;
    next->growth = base->growth;
    next->unk1D = func_arm9_02030918(base->unk27);
    next->stage = func_arm9_02030714(id);
    next->skill[0] = base->skill[0];
    next->skill[1] = base->skill[1];
    next->skill[2] = base->skill[2];
    next->skill[3] = base->skill[3];
    for (i = 0; i < 4; i++) {
        if (next->skill[i] == 0xff) {
            next->skill[i] = -1;
        }
    }
    *skill = base->skill[0];
    next->equip[0] = mon->equip[0];
    next->equip[1] = mon->equip[1];
    next->equip[2] = mon->equip[2];
    next->equip[3] = mon->equip[3];
    next->equip[4] = 0xffff;
    next->equip[5] = 0xffff;
    next->equip[6] = 0xffff;
    next->unk62[0] = 0xffff;
    next->unk62[1] = 0xffff;
    next->unk62[2] = 0xffff;
    next->unk62[3] = 0xffff;
    next->unk62[4] = 0xffff;
    next->unk62[5] = 0xffff;
    next->unk62[6] = 0xffff;
    next->resist[0] = base->resist[0];
    next->resist[1] = base->resist[1];
    next->resist[2] = base->resist[2];
    next->resist[3] = base->resist[3];
    next->resist[4] = base->resist[4];
    next->resist[5] = base->resist[5];
    next->resist[6] = base->resist[6];
    next->resist[7] = base->resist[7];
    next->hp = base->hp;
    next->hpMax = base->hp;
    next->mp = base->mp;
    next->mpMax = base->mp;
    next->stat[0] = base->stat[0];
    next->stat[1] = base->stat[1];
    next->stat[2] = base->stat[2];
    next->stat[3] = base->stat[3];
    next->unk50 = base->unk12;
    next->unk52 = base->unk14;
    next->unk72 = 0;
    next->level = base->level;

    growth = &D_020EF1B0[next->growth];

    q = mon->stat[0] * growth->stat[0] / 100;
    if (q <= 0) {
        q = 1;
    } else if (q > 999) {
        q = 999;
    }
    next->stat[0] = q;

    q = mon->stat[1] * growth->stat[1] / 100;
    if (q <= 0) {
        q = 1;
    } else if (q > 999) {
        q = 999;
    }
    next->stat[1] = q;

    q = mon->stat[2] * growth->stat[2] / 100;
    if (q <= 0) {
        q = 1;
    } else if (q > 999) {
        q = 999;
    }
    next->stat[2] = q;

    q = mon->stat[3] * growth->stat[3] / 100;
    if (q <= 0) {
        q = 1;
    } else if (q > 999) {
        q = 999;
    }
    next->stat[3] = q;

    q = mon->hpMax * growth->hp / 100;
    if (q <= 0) {
        q = 1;
    } else if (q > 9999) {
        q = 9999;
    }
    next->hpMax = (s16)q;
    next->hp = (s16)q;

    q = mon->mpMax * growth->mp / 100;
    if (q <= 0) {
        q = 1;
    } else if (q > 9999) {
        q = 9999;
    }
    next->mpMax = q;
    next->mp = next->mpMax;

    if (mon->unk52 > next->unk52) {
        next->unk52 = mon->unk52;
    }
    next->unk9C = sub_02055810(next, next->level);
    sub_0201a0e8(mon, next, sizeof(DigimonData));
    return 0;
}

/* the larger of the old and the new form's value, raised by the bonus */
static inline long RaiseLarger(const long next, const long old, const long bonus)
{
    if (old < next) {
        return next + bonus;
    }
    return old + bonus;
}

/* 0x0203154C */
s32 func_arm9_0203154C(DigimonData *ctx, s32 sbv, s16 *out)
{
    Species *r4p;
    DigimonData *r5;
    EvoLine *line;
    const GrowthRate *ent;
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

    line = &ctx->line;
    a7 = (u8)func_arm9_02030714(ctx->species);
    a6 = (u8)func_arm9_02030714(sbv);
    s0 = func_arm9_020307FC(a7);
    fpv = func_arm9_020307FC(a6);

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

    line->species[idx] = sbv;
    for (idx++; idx < 5; idx++) {
        line->species[idx] = -1;
    }

    r4p = func_arm9_02032BA4(sbv);
    r5 = sub_0204a05c(0x164);
    sub_0201a0e8(r5, ctx, 0x164);
    r5->species = sbv;
    r5->unk1A = r4p->unk3;
    r5->unk1B = r4p->unk3C;
    r5->growth = r4p->growth;
    r5->unk1D = func_arm9_02030918(r4p->unk27);
    r5->stage = (u8)func_arm9_02030714(sbv);
    r5->skill[0] = r4p->skill[0];
    r5->skill[1] = r4p->skill[1];
    r5->skill[2] = r4p->skill[2];
    r5->skill[3] = r4p->skill[3];
    for (i = 0; i < 4; i++) {
        if (r5->skill[i] == 0xff) {
            r5->skill[i] = -1;
        }
    }
    *out = r4p->skill[0];
    r5->equip[0] = ctx->equip[0];
    r5->equip[1] = ctx->equip[1];
    r5->equip[2] = ctx->equip[2];
    r5->equip[3] = ctx->equip[3];
    r5->equip[4] = 0xffff;
    r5->equip[5] = 0xffff;
    r5->equip[6] = 0xffff;
    r5->unk62[0] = 0xffff;
    r5->unk62[1] = 0xffff;
    r5->unk62[2] = 0xffff;
    r5->unk62[3] = 0xffff;
    r5->unk62[4] = 0xffff;
    r5->unk62[5] = 0xffff;
    r5->unk62[6] = 0xffff;
    r5->resist[0] = r4p->resist[0];
    r5->resist[1] = r4p->resist[1];
    r5->resist[2] = r4p->resist[2];
    r5->resist[3] = r4p->resist[3];
    r5->resist[4] = r4p->resist[4];
    r5->resist[5] = r4p->resist[5];
    r5->resist[6] = r4p->resist[6];
    r5->resist[7] = r4p->resist[7];
    r5->hp = r4p->hp;
    r5->hpMax = r4p->hp;
    r5->mp = r4p->mp;
    r5->mpMax = r4p->mp;
    r5->stat[0] = r4p->stat[0];
    r5->stat[1] = r4p->stat[1];
    r5->stat[2] = r4p->stat[2];
    r5->stat[3] = r4p->stat[3];
    r5->unk50 = r4p->unk12;
    r5->unk52 = r4p->unk14;
    r5->unk72 = 0;
    r5->level = r4p->level;

    ent = &D_020EF204[r5->growth];

    tv = D_020EF194[func_arm9_020307FC(a7)][func_arm9_020307FC(a6)];

    q = ((ent->stat[0] - (s0 - fpv - 1) * 10) * ctx->stat[0]) / 100;
    if (q < 1) {
        q = 1;
    } else if (q > 0x3e7) {
        q = 0x3e7;
    }
    r5->stat[0] = q;

    q = ((ent->stat[1] - (s0 - fpv - 1) * 10) * ctx->stat[1]) / 100;
    if (q < 1) {
        q = 1;
    } else if (q > 0x3e7) {
        q = 0x3e7;
    }
    r5->stat[1] = q;

    q = ((ent->stat[2] - (s0 - fpv - 1) * 10) * ctx->stat[2]) / 100;
    if (q < 1) {
        q = 1;
    } else if (q > 0x3e7) {
        q = 0x3e7;
    }
    r5->stat[2] = q;

    q = ((ent->stat[3] - (s0 - fpv - 1) * 10) * ctx->stat[3]) / 100;
    if (q < 1) {
        q = 1;
    } else if (q > 0x3e7) {
        q = 0x3e7;
    }
    r5->stat[3] = q;

    q = ((ent->hp - (s0 - fpv - 1) * 10) * ctx->hpMax) / 100;
    if (q < 1) {
        q = 1;
    } else if (q > 0x270f) {
        q = 0x270f;
    }
    r5->hpMax = (long)(s16)q;
    r5->hp = (long)(s16)q;

    q = ((ent->mp - (s0 - fpv - 1) * 10) * ctx->mpMax) / 100;
    if (q < 1) {
        q = 1;
    } else if (q > 0x270f) {
        q = 0x270f;
    }
    r5->mpMax = q;
    r5->mp = r5->mpMax;

    r5->unk52 = RaiseLarger(r5->unk52, ctx->unk52, tv);
    v = r5->unk52;
    if (v < 1) {
        r5->unk52 = 1;
    } else if (v > 0x63) {
        r5->unk52 = 0x63;
    }

    r5->unk9C = sub_02055810(r5, r5->level);
    sub_0201a0e8(ctx, r5, 0x164);
    return 0;
}

/* 0x02031A14 */
s32 func_arm9_02031A14(DigimonData *p, s32 id, s16 *out)
{
    Species *r;
    DigimonData *b;
    const GrowthRate *t;
    s32 j;
    s32 v;

    *out = -1;
    if (id < 0x41 || id >= 501) {
        return 0;
    }
    func_arm9_02030714(p->species);
    func_arm9_02030714(id);
    sub_0205f204(p->id, 2);
    sub_0205f204(p->id, 1);
    sub_0205f204(p->id, 0);
    func_arm9_02030F78(&p->line, id);
    r = func_arm9_02032BA4(id);
    b = sub_0204a05c(0x164);
    sub_0201a0e8(b, p, 0x164);
    b->species = id;
    b->unk1A = r->unk3;
    b->unk1B = r->unk3C;
    b->growth = r->growth;
    b->unk1D = func_arm9_02030918(r->unk27);
    b->stage = func_arm9_02030714(id);
    b->skill[0] = r->skill[0];
    b->skill[1] = r->skill[1];
    b->skill[2] = r->skill[2];
    b->skill[3] = r->skill[3];
    j = 0;
    do {
        if (b->skill[j] == 0xff) {
            b->skill[j] = -1;
        }
        j = j + 1;
    } while (j < 4);
    *out = r->skill[0];
    j = 0;
    do {
        b->equip[j] = p->equip[j];
        j = j + 1;
    } while (j < 4);
    j = 4;
    do {
        b->equip[j] = 0xffff;
        j = j + 1;
    } while (j < 7);
    j = 0;
    do {
        b->unk62[j] = 0xffff;
        j = j + 1;
    } while (j < 7);
    j = 0;
    do {
        b->resist[j] = r->resist[j];
        j = j + 1;
    } while (j < 8);
    b->hp = r->hp;
    b->hpMax = r->hp;
    b->mp = r->mp;
    b->mpMax = r->mp;
    b->stat[0] = r->stat[0];
    b->stat[1] = r->stat[1];
    b->stat[2] = r->stat[2];
    b->stat[3] = r->stat[3];
    b->unk50 = r->unk12;
    b->unk52 = r->unk14;
    b->unk72 = 0;
    b->level = r->level;
    t = &D_020EF1B0[b->growth];
    v = (p->stat[0] * t->stat[0]) / 100;
    if (v <= 0) {
        v = 1;
    } else if (v > 999) {
        v = 999;
    }
    b->stat[0] = v;
    v = (p->stat[1] * t->stat[1]) / 100;
    if (v <= 0) {
        v = 1;
    } else if (v > 999) {
        v = 999;
    }
    b->stat[1] = v;
    v = (p->stat[2] * t->stat[2]) / 100;
    if (v <= 0) {
        v = 1;
    } else if (v > 999) {
        v = 999;
    }
    b->stat[2] = v;
    v = (p->stat[3] * t->stat[3]) / 100;
    if (v <= 0) {
        v = 1;
    } else if (v > 999) {
        v = 999;
    }
    b->stat[3] = v;
    v = (p->hpMax * t->hp) / 100;
    if (v <= 0) {
        v = 1;
    } else if (v > 9999) {
        v = 9999;
    }
    b->hp = b->hpMax = (s16)v;
    v = (p->mpMax * t->mp) / 100;
    if (v <= 0) {
        v = 1;
    } else if (v > 9999) {
        v = 9999;
    }
    b->mpMax = v;
    b->mp = b->mpMax;
    if (p->unk52 > b->unk52) {
        b->unk52 = p->unk52;
    }
    b->unk9C = sub_02055810(b, b->level);
    sub_0201a0e8(p, b, 0x164);
    return 0;
}

/* Scales a stat by a percentage and keeps it in 1..max. */
static inline s16 ScaleStat(s32 value, s32 percent, s32 max)
{
    s32 n = value * percent / 100;

    if (n < 1) {
        n = 1;
    } else if (n > max) {
        n = max;
    }
    return n;
}

/* 0x02031DCC */
/* Changes the monster into another species; *firstSkill gets the new species' first skill. */
s32 func_arm9_02031DCC(DigimonData *mon, s32 species, s16 *firstSkill)
{
    s32 oldLevel;
    s32 newLevel;
    Species *info;
    DigimonData *work;
    s32 newStage;
    s32 oldStage;
    const GrowthRate *growth;
    s32 from;
    s32 bonus;
    s32 level;
    s32 i;

    oldStage = (u8)func_arm9_02030714(mon->species);
    newStage = (u8)func_arm9_02030714(species);
    oldLevel = func_arm9_020307FC(oldStage);
    newLevel = func_arm9_020307FC(newStage);
    *firstSkill = -1;
    if (species < 0x41 || species >= 0x1f5) {
        return 0;
    }

    sub_0205f204(mon->id, 2);
    sub_0205f204(mon->id, 1);
    sub_0205f204(mon->id, 0);
    func_arm9_02030F78(&mon->line, species);
    info = func_arm9_02032BA4(species);
    work = sub_0204a05c(sizeof(DigimonData));
    sub_0201a0e8(work, mon, sizeof(DigimonData));
    work->species = species;
    work->unk1A = info->unk3;
    work->unk1B = info->unk3C;
    work->growth = info->growth;
    work->unk1D = func_arm9_02030918(info->unk27);
    work->stage = func_arm9_02030714(species);
    work->skill[0] = info->skill[0];
    work->skill[1] = info->skill[1];
    work->skill[2] = info->skill[2];
    work->skill[3] = info->skill[3];
    for (i = 0; i < 4; i++) {
        if (work->skill[i] == 0xff) {
            work->skill[i] = -1;
        }
    }
    *firstSkill = info->skill[0];
    for (i = 0; i < 4; i++) {
        work->equip[i] = mon->equip[i];
    }
    for (i = 4; i < 7; i++) {
        work->equip[i] = 0xffff;
    }
    for (i = 0; i < 7; i++) {
        work->unk62[i] = 0xffff;
    }
    for (i = 0; i < 8; i++) {
        work->resist[i] = info->resist[i];
    }
    work->hp = info->hp;
    work->hpMax = info->hp;
    work->mp = info->mp;
    work->mpMax = info->mp;
    work->stat[0] = info->stat[0];
    work->stat[1] = info->stat[1];
    work->stat[2] = info->stat[2];
    work->stat[3] = info->stat[3];
    work->unk50 = info->unk12;
    work->unk52 = info->unk14;
    work->unk72 = 0;
    work->level = info->level;

    growth = &D_020EF204[work->growth];
    from = func_arm9_020307FC(oldStage);
    bonus = D_020EF194[from][func_arm9_020307FC(newStage)];
    work->stat[0] = ScaleStat(mon->stat[0], growth->stat[0] - (oldLevel - newLevel - 1) * 10, 999);
    work->stat[1] = ScaleStat(mon->stat[1], growth->stat[1] - (oldLevel - newLevel - 1) * 10, 999);
    work->stat[2] = ScaleStat(mon->stat[2], growth->stat[2] - (oldLevel - newLevel - 1) * 10, 999);
    work->stat[3] = ScaleStat(mon->stat[3], growth->stat[3] - (oldLevel - newLevel - 1) * 10, 999);
    work->hp = work->hpMax = ScaleStat(mon->hpMax, growth->hp - (oldLevel - newLevel - 1) * 10, 9999);
    work->mpMax = ScaleStat(mon->mpMax, growth->mp - (oldLevel - newLevel - 1) * 10, 9999);
    work->mp = work->mpMax;

    level = mon->unk52;
    if (level < work->unk52) {
        work->unk52 = work->unk52 + bonus;
    } else {
        work->unk52 = level + bonus;
    }
    if (work->unk52 < 1) {
        work->unk52 = 1;
    } else if (work->unk52 > 99) {
        work->unk52 = 99;
    }

    work->unk9C = sub_02055810(work, work->level);
    sub_0201a0e8(mon, work, sizeof(DigimonData));
    return 0;
}

#define SCALE(dst, mul, coef, hi) \
    v = k * (coef) + 100000; \
    v = (s16)((mul) * v / 100000); \
    if (v < 1) { \
        v = 1; \
    } else if (v > (hi)) { \
        v = (hi); \
    } \
    dst = v;
/* 0x02032220 */
void func_arm9_02032220(DigimonData *o, s32 lvl)
{
    const GrowthBonus *r;
    s32 k;
    s32 v;

    if (lvl < 0x41) {
        return;
    }
    if (lvl >= 0x1f5) {
        return;
    }
    func_arm9_02030D44(lvl, o);
    r = &D_020EF2B8[(s16)o->growth];
    k = func_arm9_02033B88(o->species, 0);
    SCALE(o->stat[0], o->stat[0], r->stat[0], 0x3e7)
    SCALE(o->stat[1], o->stat[1], r->stat[1], 0x3e7)
    SCALE(o->stat[2], o->stat[2], r->stat[2], 0x3e7)
    SCALE(o->stat[3], o->stat[3], r->stat[3], 0x3e7)
    v = k * r->hp + 100000;
    v = (s16)(o->hpMax * v / 100000);
    if (v < 1) {
        v = 1;
    } else if (v > 0x270f) {
        v = 0x270f;
    }
    o->hpMax = (s16)v;
    o->hp = (s16)v;
    SCALE(o->mpMax, o->mpMax, r->mp, 0x270f)
    o->mp = o->mpMax;
    SCALE(o->unk52, o->unk52, r->unkC, 99)
    o->unk9C = sub_02055810(o, o->level);
    func_arm9_02030B7C(o, 0x40);
    func_arm9_02034194(o);
    o->equip[1] = 0xffff;
    o->equip[2] = 0xffff;
    o->equip[3] = 0xffff;
}

/* 0x020324DC */
s32 func_arm9_020324DC(DigimonData *p, s32 key, s32 slot)
{
    s32 i;
    EvoData *t;
    t = func_arm9_02032DB8(p->species);
    for (i = 0; i < 3; i++) {
        if (key == t->to[i]) {
            if (func_arm9_020326C0(p, &t->toCond[i][slot]) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

/* 0x02032540 */
s32 func_arm9_02032540(DigimonData *a)
{
    EvoData *d;
    s32 ids[3];
    u8 ok[4];
    s32 n;
    s32 i;
    s32 j;
    EvoCond *e;
    u8 *q;
    EvoCond *p;
    s32 r;

    d = func_arm9_02032DB8(a->species);
    i = 0;
    do {
        ids[i] = -1;
        i = i + 1;
    } while (i < 3);
    n = 0;
    if (d->to[0] == -1 && d->to[1] == -1 && d->to[2] == -1) {
        return 0x3a4;
    }
    i = 0;
    e = d->toCond[0];
    do {
        if (d->to[i] != -1) {
            p = e;
            j = 0;
            q = ok;
            do {
                *q = 0;
                if (func_arm9_020326C0(a, p) != 0) {
                    *q = 1;
                }
                j = j + 1;
                q = q + 1;
                p = p + 1;
            } while (j < 3);
            if (ok[0] != 0 && ok[1] != 0 && ok[2] != 0) {
                ids[n] = d->to[i];
                n = n + 1;
            }
        }
        i = i + 1;
        e = e + 3;
    } while (i < 3);
    if (n == 0) {
        return -1;
    }
    if (n == 1) {
        return ids[0];
    }
    r = sub_02082090(n * 100);
    return ids[r / 100];
}

/* 0x020326C0 */
u8 func_arm9_020326C0(DigimonData *p, EvoCond *q)
{
    s32 i;
    u32 sum;
    s32 t;

    if (q == 0) {
        return 0;
    }
    switch (q->kind) {
    case 0:
        return 1;
    case 1:
        return p->level >= q->value;
    case 2:
        return p->unk78[2] >= q->value;
    case 3:
        return p->unk78[3] >= q->value;
    case 4:
        return p->unk78[6] >= q->value;
    case 5:
        return p->unk78[4] >= q->value;
    case 6:
        return p->unk78[7] >= q->value;
    case 7:
        return p->unk78[5] >= q->value;
    case 8:
        return p->unk78[1] >= q->value;
    case 9:
        return p->unk78[0] >= q->value;
    case 10:
        sum = 0;
        i = 0;
        do {
            sum = sum + p->unk78[i];
            i = i + 1;
        } while (i < 9);
        return sum >= (u32)q->value;
    case 0xb:
        return p->stat[0] >= q->value;
    case 0xc:
        return p->stat[1] >= q->value;
    case 0xe:
        return p->stat[2] >= q->value;
    case 0xf:
        return p->unk52 >= q->value;
    case 0x10:
        return 1;
    case 0x11:
        return 1;
    case 0x12:
        return p->unk70 >= q->value;
    case 0x13:
        return p->unk70 <= q->value;
    case 0x14:
        return sub_0205ef5c(q->value) != 0;
    case 0x15:
        return func_arm9_02030574(q->value) > 0;
    case 0x16:
        return func_arm9_020330F0(q->value) != 0;
    case 0x17:
        return 1;
    case 0x18:
        func_arm9_02033F00(&t, 0, 0);
        return q->value <= t;
    case 0xd:
        return p->stat[3] >= q->value;
    default:
        return 0;
    }
}

/* 0x02032A5C */
s32 func_arm9_02032A5C(DigimonData *a, s32 b, s32 c)
{
    EvoData *p = func_arm9_02032DB8(a->species);
    if (p->from == b && func_arm9_020326C0(a, &p->fromCond[c]) != 0) {
        return 1;
    }
    return 0;
}

/* 0x02032AA4 */
s32 func_arm9_02032AA4(s32 h)
{
    s32 i;
    if (h == 0) {
        return -1;
    }
    for (i = 0; i < 0x28; i++) {
        if (h == g_021357C8.digimon[i].id) {
            return i;
        }
    }
    return -1;
}

/* 0x02032AE4 */
DigimonData *func_arm9_02032AE4(s32 id)
{
    s32 i;
    if (id == -2) {
        return D_ov06_02298A54;
    }
    if (id == 0) {
        return 0;
    }
    for (i = 0; i < 0x28; i++) {
        if (id == g_021357C8.digimon[i].id) {
            return &g_021357C8.digimon[i];
        }
    }
    return 0;
}

/* 0x02032B4C */
DigimonData *func_arm9_02032B4C(s32 i) {
    if (i < 0) return 0;
    if (i >= 0x28) return 0;
    return &g_021357C8.digimon[i];
}

/* 0x02032B74 */
s32 func_arm9_02032B74(void) {
    s32 i;
    for (i = 0; i < 0x28; i++) {
        if (g_021357C8.digimon[i].id == 0) {
            return i;
        }
    }
    return -1;
}

/* 0x02032BA4 */
Species *func_arm9_02032BA4(s32 v)
{
    char b[0xc];
    char a[0x18];
    s32 idx = v / 8;
    s32 r = v % 8;

    if (idx != D_02134BEA) {
        sub_02004934(b, "%d", idx);
        sub_0207df58(a, "/dat/dm/", b);
        if (sub_0207dcd0(a, D_02134BF8) == 0) {
            sub_02006fdc();
        }
        D_02134BEA = idx;
    }
    return (Species *)((u8 *)D_02134BF8 + D_02134BF8[r]);
}

/* 0x02032C38 */
void *func_arm9_02032C38(s32 v)
{
    char b[0xc];
    char a[0x18];
    s32 idx = v / 8;
    s32 r = v % 8;

    if (idx != D_02134BE8) {
        sub_02004934(b, "%d", idx);
        sub_0207df58(a, "/dat/en/", b);
        if (sub_0207dcd0(a, D_021350A0) == 0) {
            sub_02006fdc();
        }
        D_02134BE8 = idx;
    }
    return (u8 *)D_021350A0 + D_021350A0[r];
}

/* 0x02032CCC */
void *func_arm9_02032CCC(u32 x)
{
    char a[0xc];
    char b[0x18];
    s32 i;
    s32 q;
    s32 r;

    if (x < 0x8f || x >= 0x121) {
        return 0;
    }
    i = x - 0x8f;
    q = i / 8;
    r = i % 8;
    if (q != D_02134BE6) {
        sub_02004934(a, "%d", q);
        sub_0207df58(b, "/dat/eq/", a);
        if (sub_0207dcd0(b, D_02134E3C) == 0) {
            sub_02006fdc();
        }
        D_02134BE6 = q;
    }
    return (u8 *)D_02134E3C + D_02134E3C[r];
}

/* 0x02032D88 */
const ItemRow *func_arm9_02032D88(u16 idx) {
    if (idx < 0x56 || idx >= 0x8f) return 0;
    return &D_020EF3A8[idx - 0x56];
}

/* 0x02032DB8 */
EvoData *func_arm9_02032DB8(s32 v)
{
    char b[0xc];
    char a[0x18];
    s32 idx = v / 8;
    s32 r = v % 8;

    if (idx != D_02134BE2) {
        sub_02004934(b, "%d", idx);
        sub_0207df58(a, "/dat/sk/", b);
        if (sub_0207dcd0(a, D_02135424) == 0) {
            sub_02006fdc();
        }
        D_02134BE2 = idx;
    }
    return (EvoData *)((u8 *)D_02135424 + D_02135424[r]);
}

/* 0x02032E4C */
const MoveRow *func_arm9_02032E4C(u16 idx) {
    if (idx >= 0x205) return 0;
    return &D_020F547C[idx];
}

/* 0x02032E70 */
const TraitRow *func_arm9_02032E70(u16 i) { if (i >= 0xB1) return 0; return &D_020F01F0[i]; }

/* 0x02032E88 */
const s32 *func_arm9_02032E88(void)
{
    return D_020F0778;
}

/* 0x02032E94 */
s32 func_arm9_02032E94(void)
{
    return sub_0202a560();
}

/* 0x02032EA0 */
void *func_arm9_02032EA0(void)
{
    return g_021357C8.unk260;
}

/* 0x02032EAC */
u32 func_arm9_02032EAC(s32 idx)
{
    s32 i;
    s32 k;
    if (idx > 2) return 0;
    i = 0;
    k = 0;
    do {
        u32 v = g_021357C8.unk260[i];
        if (v != 0) {
            if (idx == k) return v;
            k++;
        }
        i++;
    } while (i < 5);
    return 0;
}

/* 0x02032EFC */
u32 func_arm9_02032EFC(s32 idx)
{
    s32 i;
    s32 k;
    if (idx > 2) return 0;
    i = 5;
    k = 0;
    do {
        u32 v = g_021357C8.unk260[i];
        if (v != 0) {
            if (idx == k) return v;
            k++;
        }
        i++;
    } while (i < 8);
    return 0;
}

/* 0x02032F4C */
void func_arm9_02032F4C(const s32 *src) {
    s32 i;
    for (i = 0; i < 10; i++) {
        g_021357C8.unk260[i] = src[i];
    }
}

/* 0x02032F74 */
s32 func_arm9_02032F74(void)
{
    s32 i;
    s32 n;

    n = i = 0;
    for (; i < 5; i++) {
        if (g_021357C8.unk260[i] != 0) {
            n++;
        }
    }
    if (n >= 3) {
        for (; i < 8; i++) {
            if (g_021357C8.unk260[i] == 0) {
                return i;
            }
        }
    } else {
        for (i = 0; i < 5; i++) {
            if (g_021357C8.unk260[i] == 0) {
                return i;
            }
        }
    }
    return -1;
}

/* 0x02033000 */
s32 func_arm9_02033000(s32 v) {
    s32 i = func_arm9_02032F74();
    if (i == -1) {
        return -1;
    }
    g_021357C8.unk260[i] = v;
    return i;
}

/* 0x02033028 */
void func_arm9_02033028(s32 a, s32 b)
{
    s32 ta;
    s32 tb;
    if (a < 0) {
        return;
    }
    if (a > 7) {
        return;
    }
    if (b < 0) {
        return;
    }
    if (b > 7) {
        return;
    }
    ta = g_021357C8.unk260[a];
    tb = g_021357C8.unk260[b];
    g_021357C8.unk260[a] = tb;
    g_021357C8.unk260[b] = ta;
}

/* 0x02033064 */
s16 func_arm9_02033064(void)
{
    s32 i;
    s32 sum;
    sum = 0;
    i = 0x41;
    do {
        Species *p = func_arm9_02032BA4(i);
        if (p->level != 0 && p->unk3B != 0) {
            sum += func_arm9_020330F0(i);
        }
        i++;
    } while (i < 0x1f5);
    return sum;
}

/* 0x020330B8 */
void func_arm9_020330B8(s32 a)
{
    if (a < 0x41) {
        return;
    }
    if (a >= 0x1f5) {
        return;
    }
    func_arm9_0202EA00(a + 0x78f);
    func_arm9_0203315C(a);
}

/* 0x020330F0 */
s32 func_arm9_020330F0(s32 v)
{
    if (v >= 0x41 && v < 0x1f5) {
        return func_arm9_0202EAFC(v + 0x78f);
    }
    return 0;
}

/* 0x02033124 */
s16 func_arm9_02033124(void)
{
    s32 bound;
    s32 i;
    s32 sum;
    bound = 0x1f5;
    i = 0x41;
    sum = 0;
    do {
        sum += func_arm9_020331D4(i);
        i++;
    } while (i < bound);
    return sum;
}

/* 0x0203315C */
void func_arm9_0203315C(s32 a)
{
    if (a >= 0x41 && a < 0x1f5) {
        if (func_arm9_02032BA4(a)->unk3B != 0) {
            func_arm9_0202EA00(a + 0x983);
        }
    }
    if (func_arm9_02033124() == 0x18c) {
        func_arm9_0202EA00(0xd59);
    }
    if (func_arm9_02033124() != 0x18d) {
        return;
    }
    func_arm9_0202EA00(0xd58);
}

/* 0x020331D4 */
s32 func_arm9_020331D4(s32 v)
{
    if (v >= 0x41 && v < 0x1f5) {
        return func_arm9_0202EAFC(v + 0x983);
    }
    return 0;
}

/* 0x02033208 */
void func_arm9_02033208(s32 a)
{
    if (a < 0x41) {
        return;
    }
    if (a >= 0x1f5) {
        return;
    }
    if (func_arm9_020330F0(a) != 0) {
        return;
    }
    func_arm9_0202EA00(a + 0x59b);
}

/* 0x02033244 */
s32 func_arm9_02033244(s32 a)
{
    return func_arm9_0202EAFC(a + 0x59b);
}

/* 0x02033258 */
u8 func_arm9_02033258(void)
{
    return g_021357C8.unk3A28;
}

/* 0x02033268 */
void func_arm9_02033268(void)
{
    switch (g_021357C8.unk3A28) {
    case 0:
        g_021357C8.unk3A28 = 1;
        break;
    case 1:
        g_021357C8.unk3A28 = 2;
        break;
    case 2:
        g_021357C8.unk3A28 = 3;
        break;
    case 3:
        g_021357C8.unk3A28 = 4;
        break;
    case 4:
        g_021357C8.unk3A28 = 5;
        break;
    case 5:
        break;
    }
}

/* 0x020332D4 */
s32 func_arm9_020332D4(u32 a, s16 b, s16 c, u16 d, u16 e)
{
    s32 r;
    if (a >= 8) {
        return -1;
    }
    if (e == 0xffff) {
        r = sub_0207a944(D_02100F14[a], b, c, d, 0);
    } else {
        sub_0207a6a4(D_02100F14[a], b, c, d, 0, e);
        r = e;
    }
    return r;
}

/* 0x0203334C */
s32 func_arm9_0203334C(u32 a, s16 b, s16 c, u16 d, u16 e)
{
    s32 r;
    if (a >= 8) {
        return -1;
    }
    if (e == 0xffff) {
        r = sub_0207aaa8(D_02100F14[a], b, c, d, 0);
    } else {
        sub_0207a7f0(D_02100F14[a], b, c, d, 0, e);
        r = e;
    }
    return r;
}

/* 0x020333C4 */
s32 func_arm9_020333C4(u16 idx, s32 b, s32 c, u16 d, u16 e)
{
    s32 h;
    if (idx >= 9)
        return -1;
    h = e;
    if (h == 0xffff) {
        h = sub_0207a944(0x93, b, c, d, 0);
    } else {
        sub_0207a6a4(0x93, b, c, d, 0, h);
    }
    sub_0207c034(h, D_02100F24[idx], -1);
    return h;
}

/* 0x02033448 */
s32 func_arm9_02033448(u16 idx, s32 b, s32 c, s32 d, u16 e)
{
    s32 h;
    if (idx >= 9)
        return -1;
    h = e;
    if (h == 0xffff) {
        h = sub_0207aaa8(0x93, b, c, d, 0);
    } else {
        sub_0207a7f0(0x93, b, c, d, 0, h);
    }
    sub_0207c078(h, D_02100F24[idx], -1);
    return h;
}

/* 0x020334CC */
void func_arm9_020334CC(u32 param_1, u16 param_2)
{
    if (param_1 >= 9) {
        return;
    }
    sub_0207c034(param_2, D_02100F24[param_1], -1);
}

/* 0x020334F8 */
void func_arm9_020334F8(u32 param_1, u16 param_2)
{
    if (param_1 >= 9) {
        return;
    }
    sub_0207c078(param_2, D_02100F24[param_1], -1);
}

/* 0x02033524 */
s32 func_arm9_02033524(s32 a, s32 b, s32 c, u16 d, u16 e)
{
    s32 k;
    s32 i;
    i = func_arm9_02030794(a);
    k = e;
    if (k == 0xffff) {
        k = sub_0207a944(0x93, b, c, d, 0);
    } else {
        sub_0207a6a4(0x93, b, c, d, 0, k);
    }
    sub_0207c034(k, D_02100F08[i], -1);
    return k;
}

/* 0x020335C0 */
s32 func_arm9_020335C0(s32 a, s32 b, s32 c, u16 d, u16 e)
{
    s32 k;
    s32 i;
    i = func_arm9_02030794(a);
    k = e;
    if (k == 0xffff) {
        k = sub_0207aaa8(0x93, b, c, d, 0);
    } else {
        sub_0207a7f0(0x93, b, c, d, 0, k);
    }
    sub_0207c078(k, D_02100F08[i], -1);
    return k;
}

/* 0x0203365C */
void func_arm9_0203365C(s32 param_1, u16 param_2)
{
    s32 iVar1;

    iVar1 = func_arm9_02030794(param_1);
    sub_0207c034(param_2, D_02100F08[iVar1], -1);
}

/* 0x02033688 */
void func_arm9_02033688(s32 param_1, u16 param_2)
{
    s32 iVar1;

    iVar1 = func_arm9_02030794(param_1);
    sub_0207c078(param_2, D_02100F08[iVar1], -1);
}

/* 0x020336B4 */
s32 func_arm9_020336B4(u32 a, s16 b, s16 c, u16 d, u16 e)
{
    s32 r = e;
    if (a >= 9) {
        a = 9;
    }
    if (r == 0xffff) {
        r = sub_0207a944(D_02100F36[a], b, c, d, 0);
    } else {
        sub_0207a6a4(D_02100F36[a], b, c, d, 0, r);
    }
    return r;
}

/* 0x02033724 */
s32 func_arm9_02033724(u32 a, s16 b, s16 c, u16 d, u16 e)
{
    s32 r = e;
    if (a >= 9) {
        a = 9;
    }
    if (r == 0xffff) {
        r = sub_0207aaa8(D_02100F36[a], b, c, d, 0);
    } else {
        sub_0207a7f0(D_02100F36[a], b, c, d, 0, r);
    }
    return r;
}

/* 0x02033794 */
void func_arm9_02033794(u32 a, u16 b)
{
    u8 *p = sub_0207c2f4(b);
    if (a >= 9) a = 9;
    sub_0207a6a4(D_02100F36[a], *(s16 *)(p + 2), *(s16 *)(p + 6), p[0x28], 0, b);
}

/* 0x020337E8 */
void func_arm9_020337E8(u32 a, u16 b)
{
    u8 *p = sub_0207c338(b);
    if (a >= 9) a = 9;
    sub_0207a7f0(D_02100F36[a], *(s16 *)(p + 2), *(s16 *)(p + 6), p[0x28], 0, b);
}

/* 0x0203383C */
s16 func_arm9_0203383C(s32 id, s32 b)
{
    DigimonData *p;
    p = func_arm9_02032AE4(id);
    sub_020cef34(5, p, b, -1, 0, 0);
    return p->unk70;
}

/* 0x0203387C */
s32 func_arm9_0203387C(s32 id, s32 b)
{
    DigimonData *p = func_arm9_02032AE4(id);
    sub_020cef34(5, p, (s16)-b, -1, 0, 0);
    return p->unk70;
}

/* 0x020338C4 */
s32 func_arm9_020338C4(s32 add)
{
    g_021357C8.unk3A2C += add;
    if (g_021357C8.unk3A2C > 999999) {
        g_021357C8.unk3A2C = 999999;
    }
    if (g_021357C8.unk3A2C < 0) {
        g_021357C8.unk3A2C = 0;
    }
    return g_021357C8.unk3A2C;
}

/* 0x02033908 */
s32 func_arm9_02033908(void)
{
    return g_021357C8.unk3A2C;
}

/* 0x02033918 */
u32 func_arm9_02033918(s32 add) {
    u32 v = g_021357C8.money + add;
    g_021357C8.money = v;
    if (v > 0xf423f) {
        g_021357C8.money = 0xf423f;
    }
    return g_021357C8.money;
}

/* 0x02033948 */
s32 func_arm9_02033948(void)
{
    return g_021357C8.money;
}

/* 0x02033958 */
s32 func_arm9_02033958(s16 v)
{
    g_021357C8.unk258 = v;
    if (g_021357C8.unk258 < 0) {
        g_021357C8.unk258 = 0;
    } else if (g_021357C8.unk258 > 0x3e7) {
        g_021357C8.unk258 = 0x3e7;
    }
    return g_021357C8.unk258;
}

/* 0x02033994 */
s32 func_arm9_02033994(s16 d)
{
    g_021357C8.unk258 += d;
    if (g_021357C8.unk258 < 0) {
        g_021357C8.unk258 = 0;
    } else if (g_021357C8.unk258 > 999) {
        g_021357C8.unk258 = 999;
    }
    sub_0202e6c8(0x1780);
    return g_021357C8.unk258;
}

/* 0x020339E4 */
void func_arm9_020339E4(s32 a) {
    if (a != 0) {
        func_arm9_0202EA00(0xBBF);
    } else {
        func_arm9_0202EA98(0xBBF);
    }
}

/* 0x02033A08 */
s32 func_arm9_02033A08(s32 id, s32 d)
{
    SpeciesCount *p;
    s16 v;
    if (func_arm9_02032BA4(id)->unk3B == 0) {
        id = func_arm9_020306A8(func_arm9_02030698(id));
    }
    p = func_arm9_02033C34(id);
    v = p->a + d;
    if (v > 999)
        v = 999;
    else if (v < 0)
        v = 0;
    p->a = v;
    return p->a;
}

/* 0x02033A94 */
s32 func_arm9_02033A94(s32 id, s32 d)
{
    SpeciesCount *p;
    s16 v;
    if (func_arm9_02032BA4(id)->unk3B == 0) {
        id = func_arm9_020306A8(func_arm9_02030698(id));
    }
    p = func_arm9_02033C34(id);
    v = p->b + d;
    if (v > 999)
        v = 999;
    if (v < 0)
        v = 0;
    p->b = v;
    return p->b;
}

/* 0x02033B1C */
s32 func_arm9_02033B1C(void)
{
    s32 i;
    s32 sum;
    sum = 0;
    i = 0x41;
    do {
        Species *p = func_arm9_02032BA4(i);
        if (p->unk3B != 0) {
            sum += func_arm9_02033A94(i, 0);
        }
        i++;
    } while (i < 0x1f5);
    if (sum > 99999) {
        sum = 99999;
    } else if (sum < 0) {
        sum = 0;
    }
    return sum;
}

/* 0x02033B88 */
s32 func_arm9_02033B88(s32 id, s32 d)
{
    SpeciesCount *p;
    s16 v;
    if (func_arm9_02032BA4(id)->unk3B == 0) {
        return 0;
    }
    p = func_arm9_02033C34(id);
    v = p->c + d;
    if (v > 999)
        v = 999;
    else if (v < 0)
        v = 0;
    if (v >= 100)
        func_arm9_020330B8(id);
    p->c = v;
    return p->c;
}

/* 0x02033C1C */
u32 func_arm9_02033C1C(s32 id) {
    return func_arm9_02033C34(id)->c;
}

/* 0x02033C34 */
SpeciesCount *func_arm9_02033C34(s32 idx) {
    if (idx < 0x41 || idx >= 0x1f5) { return &g_021357C8.species[0]; }
    return &g_021357C8.species[idx];
}

/* 0x02033C64 */
s32 func_arm9_02033C64(s32 a)
{
    if (g_021357C8.unk408A < a) {
        g_021357C8.unk408A = a;
    }
    if (g_021357C8.unk408A > 0x270f) {
        g_021357C8.unk408A = 0x270f;
    } else if (g_021357C8.unk408A < 0) {
        g_021357C8.unk408A = 0;
    }
    return g_021357C8.unk408A;
}

/* 0x02033CAC */
void func_arm9_02033CAC(void) {
    s32 i = 0;
    do {
        func_arm9_02033CDC(func_arm9_02032EAC(i));
        func_arm9_02033CDC(func_arm9_02032EFC(i));
        i++;
    } while (i < 3);
}

/* 0x02033CDC */
void func_arm9_02033CDC(s32 id)
{
    DigimonData *q;
    if (id == 0) return;
    if (id == -1) return;
    q = func_arm9_02032AE4(id);
    if (q == NULL) return;
    q->hp = q->hpMax;
    q->mp = q->mpMax;
}

/* 0x02033D10 */
void func_arm9_02033D10(void)
{
    s32 i = 0;
    do {
        DigimonData *p = func_arm9_02032B4C(i);
        if (p->id != 0 && (p->flags & 2) == 0) {
            if (g_021357C8.unk4086 < p->level) {
                g_021357C8.unk4086 = p->level;
            }
        }
        i++;
    } while (i < 0x28);
}

/* 0x02033D64 */
s32 func_arm9_02033D64(void)
{
    return g_021357C8.unk4086;
}

/* 0x02033D74 */
void func_arm9_02033D74(void)
{
    s32 i;
    s32 n;
    n = 0;
    i = 0;
    do {
        DigimonData *p = func_arm9_02032B4C(i);
        i++;
        if (p->id != 0) {
            n++;
        }
    } while (i < 0x28);
    if (g_021357C8.unk4088 < n) {
        g_021357C8.unk4088 = n;
    }
}

/* 0x02033DB8 */
void func_arm9_02033DB8(s32 v)
{
    g_021357C8.unk4080 = v;
}

/* 0x02033DC8 */
void func_arm9_02033DC8(void)
{
    g_021357C8.unk4080 = 0;
}

/* 0x02033DDC */
s32 func_arm9_02033DDC(void)
{
    return g_021357C8.unk4080;
}

/* 0x02033DEC */
void func_arm9_02033DEC(void)
{
    TimerTask *o;
    if (D_02134BEC != 0) {
        return;
    }
    o = sub_02082320(func_arm9_02033E30, 0x128);
    o->state = 0;
    o->unk1E = 0;
    D_02134BEC = sub_020824b8(o);
}

/* 0x02033E30 */
void func_arm9_02033E30(void)
{
    TimerTask *p = sub_0208245c();

    switch (p->state) {
    case 0:
        p->state = 0x258;
        break;
    case 0x1f4:
        g_021357C8.unk24C++;
        if (g_021357C8.unk24C > 0xdbb9fc0) {
            g_021357C8.unk24C = 0xdbb9fc0;
        }
        break;
    case 0x258:
        break;
    }
    if (func_arm9_0202EAFC(0xc4f) != 0) {
        return;
    }
    if (func_arm9_0202EAFC(0xbb9) != 0) {
        return;
    }
    func_arm9_0202EA98(0xc27);
}

/* 0x02033EBC */
void func_arm9_02033EBC(s32 a, s32 b, s32 c)
{
    if (a > 999) {
        a = 999;
    }
    if (b > 0x3b) {
        b = 0x3b;
    }
    if (c > 0x3b) {
        c = 0x3b;
    }
    g_021357C8.unk24C = a * 0x38400 + b * 0xf00 + c * 0x40;
}

/* 0x02033F00 */
s32 func_arm9_02033F00(s32 *a, s32 *b, s32 *c)
{
    s32 t = g_021357C8.unk24C;

    if (c != 0) {
        *c = (t % 3840) / 64;
    }
    if (b != 0) {
        *b = (t % 230400) / 3840;
    }
    if (a != 0) {
        *a = t / 230400;
    }
    return t;
}

/* 0x02033FB8 */
void func_arm9_02033FB8(u32 v, u32 *h, u32 *m, u32 *s)
{
    if (s != 0) {
        *s = (v % 0xf00) / 64;
    }
    if (m != 0) {
        *m = (v % 0x38400) / 0xf00;
    }
    if (h != 0) {
        *h = v / 0x38400;
    }
}

/* 0x02034038 */
void func_arm9_02034038(void) {
    if (D_02134BEC == 0) {
        return;
    }
    {
        TimerTask *p = sub_02082478(D_02134BEC);
        p->state = 500;
    }
}

/* 0x02034060 */
u16 func_arm9_02034060(DigimonData *p)
{
    u16 r = 0;
    u16 f;
    if (p == 0) {
        r |= 1;
    }
    f = p->flags;
    if (f & 2) {
        r |= 2;
    }
    if (f & 4) {
        r |= 4;
    }
    if (f & 8) {
        r |= 8;
    }
    if (f & 0x10) {
        r |= 0x10;
    }
    if (func_arm9_02030B2C(p->id) >= 0) {
        r |= 0x20;
    }
    return r;
}

/* 0x020340E0 */
s32 func_arm9_020340E0(void)
{
    s32 n = 0;
    s32 i = 0;
    DigimonData *p = g_021357C8.digimon;
    do {
        s32 k = p->id;
        if (k != 0 && k != -1) {
            u16 f = p->flags;
            if ((f & 2) != 0 || (f & 4) != 0) {
                n++;
            }
        }
        i++;
        p++;
    } while (i < 0x28);
    return n;
}

/* 0x02034134 */
u16 func_arm9_02034134(s16 add) {
    u16 *p = g_021357C8.unk5248;
    p[2] = (u16)(p[2] + add);
    if (p[2] > 0x3e7) {
        p[2] = 0x3e7;
    }
    return p[2];
}

/* 0x02034164 */
u16 func_arm9_02034164(s16 add) {
    u16 *p = g_021357C8.unk5248;
    p[3] = (u16)(p[3] + add);
    if (p[3] > 0x3e7) {
        p[3] = 0x3e7;
    }
    return p[3];
}

/* 0x02034194 */
void func_arm9_02034194(DigimonData *p)
{
    func_arm9_020341A4(&p->lineage);
}

/* 0x020341A4 */
void func_arm9_020341A4(Lineage *p)
{
    p->links[0].species = -1;
    p->links[0].name[0] = 0xff;
    p->links[1].species = -1;
    p->links[1].name[0] = 0xff;
    p->links[2].species = -1;
    p->links[2].name[0] = 0xff;
    p->links[3].species = -1;
    p->links[3].name[0] = 0xff;
    p->links[4].species = -1;
    p->links[4].name[0] = 0xff;
    p->links[5].species = -1;
    p->links[5].name[0] = 0xff;
    func_arm9_020342E4(p->owner, (u16 *)g_021357C8.name);
}

/* 0x020341F4 */
void func_arm9_020341F4(DigimonData *p, const DigimonData *a, u16 *nameA, const DigimonData *b, u16 *nameB)
{
    p->lineage.links[0].species = a->species;
    func_arm9_020342E4(p->lineage.links[0].name, nameA);
    p->lineage.links[1].species = b->species;
    func_arm9_020342E4(p->lineage.links[1].name, nameB);
    p->lineage.links[2] = a->lineage.links[0];
    p->lineage.links[3] = a->lineage.links[1];
    p->lineage.links[4] = b->lineage.links[0];
    p->lineage.links[5] = b->lineage.links[1];
    func_arm9_020342E4(p->lineage.owner, (u16 *)g_021357C8.name);
}

/* 0x020342DC */
Lineage *func_arm9_020342DC(DigimonData *p)
{
    return &p->lineage;
}

/* 0x020342E4 */
void func_arm9_020342E4(u8 *d, u16 *s) {
    s32 i = 0;
    for (;;) {
        d[i] = (u8)s[i];
        if (s[i] == 0xffff) {
            return;
        }
        i++;
    }
}

/* 0x02034314 */
void func_arm9_02034314(u16 *dst, const u8 *src)
{
    u32 i = 0;
    while (1) {
        dst[i] = src[i];
        if (src[i] == 0xff) {
            dst[i] = 0xffff;
            return;
        }
        i++;
    }
}

/* 0x02034348 */
void func_arm9_02034348(Lineage *p)
{
    u16 *r;

    if (p == 0) {
        return;
    }
    func_arm9_020342E4(p->owner, (u16 *)g_021357C8.name);
    r = sub_0203df14(0x57);
    if (p->links[1].species != -1) {
        func_arm9_020342E4(p->links[1].name, r);
    }
    if (p->links[0].species != -1) {
        func_arm9_020342E4(p->links[0].name, r);
    }
    if (p->links[5].species != -1) {
        func_arm9_020342E4(p->links[5].name, r);
    }
    if (p->links[4].species != -1) {
        func_arm9_020342E4(p->links[4].name, r);
    }
    if (p->links[3].species != -1) {
        func_arm9_020342E4(p->links[3].name, r);
    }
    if (p->links[2].species != -1) {
        func_arm9_020342E4(p->links[2].name, r);
    }
}

/* 0x0203441C */
u16 *func_arm9_0203441C(s32 p0)
{
    return sub_0203de9c(D_02100F4C[p0 - 0xec]);
}
