#include "types.h"

/* List screen: shows the details of entry `sel` in window `win` (sel == -1: clears the window). */

typedef struct EntryState02037F5C { /* 8 bytes, 0x0213AA20 */
    u8 known;   /* 0x0: bit n: mons[n] is shown */
    s8 rank;    /* 0x1 */
    u8 unk2[4];
    s16 time;   /* 0x6: shown as n / 10 and n % 10 */
} EntryState02037F5C;

typedef struct EntryDef02037F5C {
    u8 unk0[0x10];
    s16 mons[4]; /* 0x10 */
} EntryDef02037F5C;

typedef struct Win02037F5C {
    u8 unk0[0x2E];
    u8 icons[4]; /* 0x2E */
} Win02037F5C;

typedef struct Sprite02037F5C {
    u8 unk0[0x84];
    s16 unk84;
    s16 unk86;
} Sprite02037F5C;

extern EntryState02037F5C g_arm9_0213AA20[];
extern u32 g_arm9_02101110[];

extern void sub_0204fe74(u8 win, s32 x, s32 y, s32 w, s32 h, s32 tile);
extern void sub_02061ca8(s32 id);
extern Win02037F5C *sub_0204fbdc(u8 win);
extern void sub_0204fbf8(u8 win, s16 x, s16 y);
extern EntryDef02037F5C *sub_02034760(s32 id);
extern void func_arm9_0203DC1C(s32 a, s32 b, s32 c, s32 d);
extern s32 func_arm9_0203D714(void *tbl, s32 i);
extern void sub_02051724(u8 win, s32 x, s32 y, s32 w, s32 h, s32 str, s32 pos, s32 pal, s32 flags);
extern void sub_0203dbac(s32 slot, s32 value, s32 digits);
extern s32 sub_0203d720(s16 id);
extern void sub_0207c37c(u8 id, s32 x, s32 y);
extern s32 sub_02030850(s32 id);
extern void sub_0207c034(u8 id, s32 icon, s32 c);
extern s32 sub_02060560(u16 id, s32 x, s32 y, s32 d);
extern Sprite02037F5C *func_arm9_02062338(s32 id);
extern void sub_0203d354(s32 i);
extern s32 func_arm9_0203D40C(s32 i);
extern void sub_0203d3dc(void);

void func_arm9_02037F5C(u8 win, s32 sel, s32 *portrait)
{
    Win02037F5C *w;
    EntryState02037F5C *state;
    EntryDef02037F5C *def;
    s32 str;

    sub_0204fe74(win, -1, -1, -1, -1, 0xffff);
    if (*portrait != -1) {
        sub_02061ca8(*portrait);
        *portrait = -1;
    }
    w = sub_0204fbdc(win);
    if (sel > -1) {
        sub_0204fbf8(win, 0, 0);
        state = &g_arm9_0213AA20[sel];
        def = sub_02034760(sel);
        func_arm9_0203DC1C(0, sel + 1, 2, 1);
        sub_02051724(win, 0, 1, 5, 2, func_arm9_0203D714(g_arm9_02101110, 4), 0, 2, 0x88);
        sub_0203dbac(0, state->rank, 3);
        sub_02051724(win, 4, 0xf, 4, 2, func_arm9_0203D714(g_arm9_02101110, 5), 0x1a, 2, 8);
        sub_0203dbac(0, state->time / 10, 3);
        sub_0203dbac(1, state->time % 10, 1);
        sub_02051724(win, 2, 0x13, 7, 2, func_arm9_0203D714(g_arm9_02101110, 6), 0x22, 2, 8);
        if ((state->known & 1) && def->mons[0] != -1) {
            sub_02051724(win, 0x12, 0xf, 8, 2, sub_0203d720(def->mons[0]), 0xd0, 2, 0x80);
            sub_0207c37c(w->icons[0], 0x78, 0x88);
            sub_0207c034(w->icons[0], sub_02030850(def->mons[0]), -1);
        } else {
            sub_0207c37c(w->icons[0], 0x3e7, 0x3e7);
        }
        if ((state->known & 2) && def->mons[1] != -1) {
            sub_02051724(win, 0x12, 0x11, 8, 2, sub_0203d720(def->mons[1]), 0xe0, 2, 0x80);
            sub_0207c37c(w->icons[1], 0x78, 0x98);
            sub_0207c034(w->icons[1], sub_02030850(def->mons[1]), -1);
        } else {
            sub_0207c37c(w->icons[1], 0x3e7, 0x3e7);
        }
        if ((state->known & 4) && def->mons[2] != -1) {
            sub_02051724(win, 0x12, 0x13, 8, 2, sub_0203d720(def->mons[2]), 0xf0, 2, 0x80);
            sub_0207c37c(w->icons[2], 0x78, 0xa8);
            sub_0207c034(w->icons[2], sub_02030850(def->mons[2]), -1);
        } else {
            sub_0207c37c(w->icons[2], 0x3e7, 0x3e7);
        }
        if ((state->known & 8) && def->mons[3] != -1) {
            sub_02051724(win, 0x12, 0x15, 8, 2, sub_0203d720(def->mons[3]), 0x100, 2, 0x80);
            sub_0207c37c(w->icons[3], 0x78, 0xb8);
            sub_0207c034(w->icons[3], sub_02030850(def->mons[3]), -1);
        } else {
            sub_0207c37c(w->icons[3], 0x3e7, 0x3e7);
        }
        if (state->rank != 0) {
            Sprite02037F5C *spr;

            sub_02051724(win, 2, 3, 8, 2, sub_0203d720(sel), 0xa, 2, 0x80);
            *portrait = sub_02060560(sel + 0x256, 0x30, 0x58, 1);
            spr = func_arm9_02062338(*portrait);
            spr->unk86 = 1;
            spr->unk84 = 0;
            sub_0203d354(0xf);
            str = func_arm9_0203D40C(sel);
        } else {
            sub_0203d354(0xe);
            str = func_arm9_0203D40C(sel);
        }
        sub_02051724(win, 0xd, 3, 0x10, 0xa, str, 0x30, 2, 0x84);
        sub_0203d3dc();
    } else {
        sub_0204fbf8(win, 0, 0x18);
    }
}

