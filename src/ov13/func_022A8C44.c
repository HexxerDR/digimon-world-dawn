#include "types.h"

typedef struct Str022A8C44 {
    u16 ch[2];
} Str022A8C44;

typedef struct Info022A8C44 {
    u16 type;
    u8 pad2[8];
    s16 power;          /* 0x0A */
} Info022A8C44;

typedef struct Menu022A8C44 {
    u8 pad0[0x92];
    u8 win[0x10];       /* 0x92 */
    u16 flags;          /* 0xA2 */
} Menu022A8C44;

extern u8 data_022AA55C[] __attribute__((aligned(4)));

void sub_0204fe74(u8 win, s32 x, s32 y, s32 w, s32 h, u16 color);
void sub_0204ff40(u8 win);
u16 *sub_0203defc(u16 id);
void sub_02051724(u8 win, s32 x, s32 y, s32 w, s32 h, u16 *str, u16 tile, s32 a, s32 b);
u16 *sub_0203d714(u8 *text, s32 idx);
void sub_0203d86c(s32 value, s32 digits, u16 *dst, s32 a);
s32 sub_020ce994(s16 id);
s32 sub_020ce964(s16 id);
Info022A8C44 *sub_020ce9f4(s32 id);
u16 *sub_0203deb4(u16 id);

void func_ov13_022A8C44(Menu022A8C44 *menu, s32 id, s32 second)
{
    u16 num[8];
    u16 names[5][2] = {
        {0x32, 0xffff}, {0x20, 0xffff}, {0x21, 0xffff}, {0x22, 0xffff}, {0x23, 0xffff}
    };
    Str022A8C44 unit[] = {{0x26, 0xffff}};
    s32 slot;
    s32 col;
    Info022A8C44 *info;
    u16 type;
    u16 msg;

    if (second == 0) {
        if (!(menu->flags & 1)) {
            return;
        }
        slot = 0;
    } else {
        if (!(menu->flags & 2)) {
            return;
        }
        slot = 1;
    }
    sub_0204fe74(menu->win[slot], -1, -1, -1, -1, 0xffff);
    if (id == 0xffff) {
        sub_0204ff40(menu->win[slot]);
        return;
    }

    col = 0;
    sub_02051724(menu->win[slot], 3, 1, 10, 2, sub_0203defc((s16)id), col * 2, 2, 0x80);
    col += 10;
    sub_02051724(menu->win[slot], 2, 5, 7, 2, sub_0203d714(data_022AA55C, 0x25), col * 2, 2, 0x80);
    col += 7;
    sub_02051724(menu->win[slot], 2, 7, 7, 2, sub_0203d714(data_022AA55C, 0x26), col * 2, 2, 0x80);
    col += 7;
    sub_02051724(menu->win[slot], 2, 9, 4, 2, sub_0203d714(data_022AA55C, 0x27), col * 2, 2, 0x80);
    col += 4;
    sub_02051724(menu->win[slot], 2, 11, 8, 2, sub_0203d714(data_022AA55C, 0x28), col * 2, 2, 0x80);
    col += 8;
    sub_02051724(menu->win[slot], 12, 5, 2, 2, names[sub_020ce994(id)], col * 2, 2, 0x80);
    col += 2;
    sub_0203d86c(sub_020ce964(id), 2, num, 0);
    __memcpy(&num[2], unit, sizeof(unit));
    sub_02051724(menu->win[slot], 10, 7, 5, 2, num, col * 2, 2, 0x80);
    col += 5;

    info = sub_020ce9f4(id);
    type = info->type & 0xff;
    if (type != 0) {
        if (type + 0x123 == 0x134) {
            msg = 0x142;
        } else {
            msg = type + 0x123;
        }
        sub_02051724(menu->win[slot], 6, 9, 7, 2, sub_0203deb4(msg), col * 2, 2, 0x88);
        col += 7;
    }
    if (info->power < 0) {
        num[0] = 0x18;
        num[1] = 0x18;
        num[2] = 0x18;
        num[3] = 0x18;
        num[4] = 0xffff;
    } else {
        sub_0203d86c(info->power, 4, num, 0);
    }
    sub_02051724(menu->win[slot], 9, 11, 4, 2, num, col * 2, 2, 0x88);
}