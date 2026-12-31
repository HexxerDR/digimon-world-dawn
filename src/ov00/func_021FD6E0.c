#include "types.h"

typedef struct Rect021FD6E0 {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect021FD6E0;

typedef struct Skill021FD6E0 {
    s16 level;          /* 0x00 */
    s16 name;           /* 0x02 */
    s16 flag;           /* 0x04 */
} Skill021FD6E0;

typedef struct Quest021FD6E0 {
    u8 pad0[5];
    s8 rank;            /* 0x05 */
    u8 pad6[2];
    s16 count;          /* 0x08 */
    u8 padA[2];
    Skill021FD6E0 *list;    /* 0x0C */
} Quest021FD6E0;

extern Rect021FD6E0 D_022066DC[];
extern const s16 D_0220671C[];

Quest021FD6E0 *func_ov00_021FA95C(s32 id);
s32 func_0202eafc(s16 flag);
u16 *sub_0203d440(s16 id);
u16 *sub_0203d4a0(s16 file, s32 id);
void sub_0204ff5c(u8 win, s32 bg, Rect021FD6E0 rect, s32 x, s32 y);
void sub_02050304(u8 win, s32 idx, s32 x, s32 y);
void sub_02051724(u8 win, s32 x, s32 y, s32 w, s32 h, u16 *str, s32 tile, s32 a, s32 b);
void sub_02050368(u8 win, s32 idx, s32 pal);

/* one line of the list: normal colour when the entry is cleared, grey otherwise, then its place */
static inline void SetLine021FD6E0(u8 win, const s32 line,s32 cleared, s32 y)
{
    if (cleared != 0) {
        sub_02050368(win, line, 2);
    } else {
        sub_02050368(win, line, 9);
    }
    sub_02050304(win, line, 0x30, y);
}

void func_ov00_021FD6E0(u8 win, s16 id)
{
    u16 blank[0x100];
    Rect021FD6E0 all = D_022066DC[2];
    Rect021FD6E0 row = D_022066DC[0];
    Quest021FD6E0 *quest;
    Skill021FD6E0 *list;
    s16 n;
    s32 level;
    s32 i;
    s16 y;

    for (i = 0; i < 20; i++) {
        blank[i] = 0x18;
    }
    blank[i] = 0xffff;

    sub_0204ff5c(win, -1, all, 0, 0);
    sub_02050304(win, 1, 0, 0);
    if (id != -1) {
        quest = func_ov00_021FA95C(id);
        list = quest->list;
        for (n = 0; n < quest->count; n++) {
            if (func_0202eafc(list[n].flag) == 0) {
                break;
            }
        }
        if (n < quest->count) {
            level = list[n].level;
        } else {
            level = list[n - 1].level;
        }
        for (n = quest->count - 1; list[n].level > level; n--) {
        }
        for (i = 3; i >= 0; i--) {
            if (i <= n) {
                y = i * 4 + 7;
                sub_0204ff5c(win, -1, row, 4, y);
                sub_02051724(win, 8, y, 0x13, 4, sub_0203d440(list[n].name), (u16)(i * 0x4c + 0x50), 2, 0x80);
                SetLine021FD6E0(win, i + 2, func_0202eafc(list[n].flag), (i * 4 + 9) * 8);
                n--;
            }
        }
        sub_02050304(win, 0, 0x27, 0x29);
        sub_02050368(win, 0, D_0220671C[quest->rank]);
        sub_02051724(win, 9, 1, 0x14, 4, sub_0203d4a0(0x16, id), 0, 2, 0x80);
    } else {
        sub_02051724(win, 9, 2, 0x14, 2, blank, 0, 2, 0x80);
        for (i = 0; i < 4; i++) {
            sub_0204ff5c(win, -1, row, 4, i * 4 + 7);
            sub_02051724(win, 8, i * 4 + 8, 0x10, 2, blank, i * 0x40 + 0x50, 2, 0x80);
        }
    }
}