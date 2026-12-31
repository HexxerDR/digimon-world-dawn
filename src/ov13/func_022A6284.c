#include "types.h"
#include "ov13_m.h"

void sub_0204fe74(u8, s32, s32, s32, s32, s32);
u32 sub_0203d77c(s16);
void sub_02051a04_b(u8, s32, s16, s32, s32, u32, u16, s32, s32, s32, s32);
void sub_02051724_b(u8, s32, s16, s32, s32, u32, u16, s32, s32);
void sub_020cc7e0(u16, s32);
void sub_020cc7b4(u16, u16);
extern u16 data_022AB1E0[2][4]; /* sprite of each row: left, right */

/* members as in the matched 0x022A662C */
typedef struct {
    u8 pad0[0x54];
    u16 slots[4];       /* 0x54 */
} Mon022A6284;

typedef struct {
    u8 pad0[0x5C];
    Mon022A6284 *mon;   /* 0x5C */
    u8 pad60[6];
    u16 stock[21];      /* 0x66 */
    u8 pad90[4];
    u8 leftWindow;      /* 0x94 */
    u8 rightWindow;     /* 0x95 */
} Work022A6284;

void func_ov13_022A6284(Work022A6284 *p, s32 mode)
{
    u16 i;
    u16 v;
    s32 sv;

    if (mode == 0) {
        sub_0204fe74(p->leftWindow, -1, -1, -1, -1, 0xffff);
        for (i = 0; i < 4; i++) {
            v = p->stock[i];
            if (v != 0xFFFF) {
                /* the text is looked up before the row position is computed (fn+0x6c, 0x78 and 0x140, 0x160) */
                u32 text = sub_0203d77c(v);

                sub_02051a04_b(p->leftWindow, 3, i * 2 + 1, 9, 2, text, ((i * 2 + 1) * 0xe + 3) * 2, 0, 0xc, 2, 0);
                sub_020cc7e0(data_022AB1E0[0][i], 1);
            } else {
                sub_020cc7e0(data_022AB1E0[0][i], 0);
            }
        }
        return;
    }
    sub_0204fe74(p->rightWindow, -1, -1, -1, -1, 0xffff);
    for (i = 0, sv = 0; i < 4; i++) {
        v = p->mon->slots[i];
        if (v != 0xFFFF) {
            u32 text = sub_0203d77c(v);

            sub_02051724_b(p->rightWindow, 3, i * 2 + 1, 9, 2, text, sv, 2, 0x80);
            sv += 0x14;
            sub_020cc7e0(data_022AB1E0[1][i], 1);
        } else {
            sub_020cc7e0(data_022AB1E0[1][i], 0);
        }
    }
    sub_020cc7e0(0x28, 1);
    sub_020cc7b4(0x28, 0);
}