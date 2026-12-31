#include "types.h"
#include "arm9_d.h"

typedef struct {
    u16 id;
    s16 x;
    s16 y;
    u16 h6;
    u16 h8;
    u16 ha;
    u16 hc;
    u16 sub;
} Item020CC61C;

typedef struct {
    u8 b0;
    u8 ready;
    u8 pad2[6];
    u32 count;
    Item020CC61C *list;
    u8 pad10[0xBC - 0x10];
} Table020CC61C;

typedef struct {
    s32 spr;
    u16 flags;
    u16 h6;
    u16 h8;
} Slot020CC61C;

extern Table020CC61C g_arm9_021F7C24;
extern Slot020CC61C g_arm9_021F7CE0[];
extern void sub_0207c284(s32, s32);
extern void sub_0207c2bc(s32, s32);
extern void sub_0207c21c(s32, s32);
extern void sub_0207c250(s32, s32);
extern void sub_0207c034(s32, u16, s32);
extern void sub_0207c078(s32, u16, s32);

void func_arm9_020CC61C(void)
{
    u16 i;

    if (g_arm9_021F7C24.list == NULL || g_arm9_021F7C24.count == 0) {
        return;
    }
    for (i = 0; i < g_arm9_021F7C24.count; i++) {
        if (g_arm9_021F7CE0[i].flags & 1) {
            if (g_arm9_021F7C24.list[i].sub == 0) {
                sub_0207c284(g_arm9_021F7CE0[i].spr, 0x10);
            } else {
                sub_0207c2bc(g_arm9_021F7CE0[i].spr, 0x10);
            }
        } else {
            if (g_arm9_021F7C24.list[i].sub == 0) {
                sub_0207c21c(g_arm9_021F7CE0[i].spr, 0x10);
            } else {
                sub_0207c250(g_arm9_021F7CE0[i].spr, 0x10);
            }
        }
        if (g_arm9_021F7CE0[i].flags & 2) {
            g_arm9_021F7CE0[i].flags &= ~2;
            if (g_arm9_021F7C24.list[i].sub == 0) {
                sub_0207c034(g_arm9_021F7CE0[i].spr, g_arm9_021F7CE0[i].h6, -1);
            } else {
                sub_0207c078(g_arm9_021F7CE0[i].spr, g_arm9_021F7CE0[i].h6, -1);
            }
        }
    }
}

