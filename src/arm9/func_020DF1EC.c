#include "types.h"

typedef struct Flags020DF1EC {
    u8 b0 : 1;
    u8 isChild : 1;
    u8 rest : 6;
} Flags020DF1EC;

typedef struct Unit020DF1EC { /* 0xD0 bytes */
    u8 unk0[0x50];
    u8 name[0x20];   /* 0x50 */
    u8 data[0x40];   /* 0x70 */
    u8 unkB0[0x10];
    u8 timer;        /* 0xC0 */
    u8 unkC1[0xF];
} Unit020DF1EC;

typedef struct Sys020DF1EC {
    u8 unk0[0x32];
    u8 sel;                 /* 0x032 */
    u8 unk33[0x80 - 0x33];
    Unit020DF1EC units[4];  /* 0x080 */
    s32 changed;            /* 0x3C0 */
} Sys020DF1EC;

/* same object as in 0x020DE6F0 (ROM evidence for aligned there) */
extern Sys020DF1EC *g_arm9_021FA888 __attribute__((aligned(4)));

extern u8 *sub_020de570(s32 i);
extern void sub_020dd0f8(void *src, void *dst);
extern void sub_02007528(void *p, s32 v, s32 n);
extern void sub_020075bc(void *src, void *dst, s32 n);

static inline BOOL IsChild020DF1EC(Flags020DF1EC *f)
{
    return f->isChild == 1;
}

BOOL func_arm9_020DF1EC(Flags020DF1EC *f, s32 idx, u8 *dst)
{
    u32 ok = g_arm9_021FA888 ? TRUE : FALSE;

    if (!ok) {
        return FALSE;
    }
    g_arm9_021FA888->changed = 0;
    if (IsChild020DF1EC(f)) {
        u8 *entry;
        u8 sel = g_arm9_021FA888->sel;
        BOOL result = FALSE;

        if (sel == 0xff) {
            return result;
        }
        entry = sub_020de570(sel);
        if (dst != NULL) {
            sub_020dd0f8(entry + 0x20, dst);
            sub_02007528(dst + 0x10, 0, 0x40);
        }
        return TRUE;
    } else {
        u8 *entry;
        BOOL result = FALSE;

        if (g_arm9_021FA888->units[idx].timer == 0) {
            return result;
        }
        entry = g_arm9_021FA888->units[idx].name;
        if (entry) {
            if (dst) {
                sub_020dd0f8(entry, dst);
                sub_020075bc(entry + 0x20, dst + 0x10, 0x40);
            }
            return TRUE;
        }
        return TRUE;
    }
}