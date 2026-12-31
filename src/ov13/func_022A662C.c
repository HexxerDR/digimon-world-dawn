#include "types.h"

typedef struct Mon022A662C {
    u8 pad0[0x54];
    u16 moves[7];       /* 0x54 */
} Mon022A662C;

typedef struct Menu022A662C {
    u8 pad0[0x5C];
    Mon022A662C *mon;   /* 0x5C */
    u8 pad60[2];
    u16 state;          /* 0x62: 0 = left list, 1 = right list, 2 = swap */
    u8 pad64[2];
    u16 stock[21];      /* 0x66 */
    u8 left;            /* 0x90 */
    u8 right;           /* 0x91 */
    u8 pad92[0xA4 - 0x92];
    u8 leftCount;       /* 0xA4 */
    u8 rightCount;      /* 0xA5 */
} Menu022A662C;

extern u16 data_022AB1E0[8];    /* sprite of each row: left 0-3, right 4-7 */
extern s16 data_022AB200[16];   /* x, y of each row */
extern u8 data_022AB220[];
extern u8 data_022AB250[];

void sub_020cc7e0(u16 spr, s32 show);
void sub_020cc7b4(u16 spr, u16 anim);
void sub_020cc81c(u16 spr, s16 x, s16 y);
s32 sub_02055d70(void *rects, s32 n);
void sub_0204bfa4(s32 se);
u32 sub_02080abc(void);
u32 sub_02080aec(void);
void sub_022a5a24(Menu022A662C *menu, s32 a);
void sub_022a590c(Menu022A662C *menu, s32 a);
void sub_022a5808(Menu022A662C *menu, s32 move, s32 a);
void sub_022a5c1c(Menu022A662C *menu, s32 a);
void sub_022a5f00(Menu022A662C *menu, s32 move, s32 a);
void sub_022a5d94(Menu022A662C *menu, s32 a);
void sub_022a6284(Menu022A662C *menu, s32 a);

s32 func_ov13_022A662C(Menu022A662C *menu)
{
    if (menu->state == 0) {
        s32 touch;
        u32 low;
        u8 key;

        sub_020cc7e0(0x29, 0);
        touch = sub_02055d70(data_022AB220, 6);
        key = 0xff;
        if ((touch >> 8) != 0xff) {
            key = touch >> 8;
            if (key <= (u8)(menu->leftCount - 1)) {
                menu->left = key;
                key = 4;
            }
            if (key == 5) {
                menu->left = menu->leftCount;
            }
        } else if ((low = touch & 0xff) != 0xff) {
            key = low;
            if (key < menu->leftCount) {
                if (menu->left != key) {
                    sub_0204bfa4(0);
                }
                menu->left = key;
                key = 0xfe;
            } else if (key == 5) {
                if (menu->left != menu->leftCount) {
                    sub_0204bfa4(0);
                }
                menu->left = menu->leftCount;
                key = 0xfe;
            } else if (key == 4) {
                key = 0xff;
            }
        } else if (sub_02080abc() & 1) {
            key = 4;
        } else if (sub_02080abc() & 2) {
            key = 5;
        }

        if (key == 4) {
            if (menu->left < menu->leftCount) {
                sub_020cc7b4(0x24, 1);
                sub_020cc7b4(0x25, 3);
                sub_020cc7e0(0x26, 1);
                sub_020cc7e0(0x27, 1);
                sub_020cc7b4(0x26, 0);
                sub_020cc7b4(0x27, 2);
                sub_022a5a24(menu, 1);
                sub_022a590c(menu, 1);
                sub_022a5808(menu, menu->mon->moves[menu->right], 1);
                menu->state = 1;
                sub_020cc7e0(0x1b, 0);
                sub_020cc7e0(0x29, 1);
                sub_0204bfa4(1);
            } else if (menu->left == menu->leftCount) {
                sub_0204bfa4(1);
                return 1;
            }
        } else if (key == 5) {
            sub_0204bfa4(3);
            return 1;
        } else if (sub_02080aec() & 0x40) {
            if (menu->left == 0) {
                menu->left = menu->leftCount + 1;
            }
            menu->left--;
            sub_0204bfa4(0);
        } else if (sub_02080aec() & 0x80) {
            menu->left++;
            if (menu->left == menu->leftCount + 1) {
                menu->left = 0;
            }
            sub_0204bfa4(0);
        }

        if ((sub_02080aec() & 0x40) || (sub_02080aec() & 0x80) || key == 0xfe) {
            if (menu->left != menu->leftCount) {
                sub_022a5808(menu, menu->stock[menu->left], 0);
                sub_020cc7e0(0x24, 1);
                sub_020cc7e0(0x25, 1);
                sub_020cc7b4(0x1b, 0);
            } else {
                sub_022a5c1c(menu, 0);
                sub_020cc7e0(0x24, 0);
                sub_020cc7e0(0x25, 0);
                sub_020cc7b4(0x1b, 1);
            }
            if (menu->left < menu->leftCount) {
                sub_022a5f00(menu, menu->stock[menu->left], 0);
            }
        }
        sub_020cc81c(0x24, 0x10, menu->left * 16 + 0x30);
        sub_020cc81c(0x25, 0x70, menu->left * 16 + 0x30);
    } else if (menu->state == 1) {
        s32 touch;
        u32 low;
        u8 key;
        u8 row;

        touch = sub_02055d70(data_022AB250, 6);
        key = 0xff;
        if ((touch >> 8) != 0xff) {
            key = touch >> 8;
            if (key < menu->rightCount) {
                menu->right = key;
                key = 4;
            }
        } else if ((low = touch & 0xff) != 0xff) {
            row = low;
            if (row < menu->rightCount) {
                if (menu->right != row) {
                    sub_0204bfa4(0);
                }
                menu->right = row;
                key = 0xfe;
            }
        } else if (sub_02080abc() & 1) {
            key = 4;
        } else if (sub_02080abc() & 2) {
            key = 5;
        }

        if (key == 4) {
            sub_022a5a24(menu, 0);
            menu->state = 2;
            sub_0204bfa4(1);
        } else if (key == 5) {
            sub_020cc7e0(0x26, 0);
            sub_020cc7e0(0x27, 0);
            sub_020cc7b4(0x24, 0);
            sub_020cc7b4(0x25, 2);
            sub_020cc7e0(0x1b, 1);
            menu->state = 0;
            menu->right = 0;
            sub_022a5c1c(menu, 1);
            sub_022a5d94(menu, 1);
            sub_022a5f00(menu, menu->stock[menu->left], 0);
            sub_0204bfa4(3);
            return 0;
        } else if (sub_02080aec() & 0x40) {
            sub_0204bfa4(0);
            if (menu->right == 0) {
                menu->right = menu->rightCount;
            }
            menu->right--;
        } else if (sub_02080aec() & 0x80) {
            sub_0204bfa4(0);
            menu->right++;
            if (menu->right == menu->rightCount) {
                menu->right = 0;
            }
        }

        if ((sub_02080aec() & 0x40) || (sub_02080aec() & 0x80) || key == 0xfe) {
            sub_022a5f00(menu, menu->mon->moves[menu->right], 1);
        }
        sub_020cc81c(0x26, 0x88, menu->right * 16 + 0x30);
        sub_020cc81c(0x27, 0xe8, menu->right * 16 + 0x30);
    } else if (menu->state == 2) {
        u16 tmp;
        u16 i;

        tmp = menu->mon->moves[menu->right];
        menu->mon->moves[menu->right] = menu->stock[menu->left];
        menu->stock[menu->left] = tmp;

        tmp = data_022AB1E0[menu->left];
        data_022AB1E0[menu->left] = data_022AB1E0[menu->right + 4];
        data_022AB1E0[menu->right + 4] = tmp;

        for (i = 0; i < 8; i++) {
            sub_020cc81c(data_022AB1E0[i], data_022AB200[i * 2], data_022AB200[i * 2 + 1]);
        }

        sub_022a6284(menu, 0);
        sub_022a6284(menu, 1);
        sub_020cc7e0(0x24, 1);
        sub_020cc7e0(0x25, 1);
        sub_020cc7e0(0x26, 0);
        sub_020cc7e0(0x27, 0);
        sub_020cc7b4(0x24, 0);
        sub_020cc7b4(0x25, 2);
        menu->state = 0;
        sub_020cc7e0(0x1b, 1);
        sub_022a5f00(menu, menu->stock[menu->left], 0);
        sub_022a5c1c(menu, 1);
        sub_022a5d94(menu, 1);
    }
    return 0;
}