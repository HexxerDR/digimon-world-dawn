#include "types.h"

typedef struct ShopLine022A905C {
    s32 item;               /* 0x00 */
    u16 text;               /* 0x04 */
    u8 pad6[0xe];
} ShopLine022A905C;

typedef struct Shop022A905C {
    u8 pad0[0x92];
    u8 window[0x10];        /* 0x92 */
    u16 flags;              /* 0xA2 */
    u8 padA4[2];
    u8 top;                 /* 0xA6 */
    u8 count;               /* 0xA7 */
} Shop022A905C;

extern ShopLine022A905C data_022ABA08[];
extern ShopLine022A905C data_022ABA6C[];

void sub_0204fe74(u8, s32, s32, s32, s32, s32);
s32 sub_0203defc(u16);
void sub_02051a04(u8, s32, s16, s32, s32, s32, u16, s32, s32, s32, s32);
void sub_02051724(u8, s32, s32, s32, s32, s32, u16, s32, s32);
void sub_020cc7e0(u16, s32);
void sub_020cc7b4(u16, u16);
s32 sub_020cda0c(s32);
void sub_020cc81c(u16, s16, s16);

void func_ov13_022A905C(Shop022A905C *p, s32 page)
{
    s32 win;
    u32 i;
    s32 line;
    s32 x;

    if (page == 0) {
        if (!(p->flags & 4)) {
            return;
        }
        win = 2;
    } else {
        if (!(p->flags & 8)) {
            return;
        }
        win = 3;
    }
    sub_0204fe74(p->window[win], -1, -1, -1, -1, 0xffff);

    x = 0;
    if (page == 0) {
        for (i = 0; i < 5; i++) {
            line = i * 2 + 1;
            x = line * 0xe + 3;
            if (data_022ABA08[i].item != 0) {
                sub_02051a04(p->window[win], 3, line, 9, 2, sub_0203defc((s16)data_022ABA08[i].text), x * 2, 0, 0xc, 2, 0);
                sub_020cc7e0(i + 7, 1);
                if (sub_020cda0c(data_022ABA08[i].item) != 0) {
                    sub_020cc7b4(i + 7, 1);
                } else {
                    sub_020cc7b4(i + 7, 0);
                }
            } else {
                sub_020cc7e0(i + 7, 0);
            }
        }
    } else {
        for (i = 0; i < 6; i++) {
            if (data_022ABA6C[i + p->top].item != 0) {
                sub_02051724(p->window[win], 3, i * 2 + 1, 0xa, 2, sub_0203defc((s16)data_022ABA6C[i + p->top].text), x * 2, 2, 0x80);
                x += 0xa;
                sub_020cc7e0(i + 0xc, 1);
                if (sub_020cda0c(data_022ABA6C[i + p->top].item) != 0) {
                    sub_020cc7b4(i + 0xc, 1);
                } else {
                    sub_020cc7b4(i + 0xc, 0);
                }
            } else {
                sub_020cc7e0(i + 0xc, 0);
            }
        }
        if (p->count != 0) {
            sub_020cc7e0(6, 1);
            sub_020cc81c(6, 0xf0, 100 / (u16)(p->count + 1) * p->top + 0x2c);
        }
        sub_020cc7e0(0x12, 1);
        sub_020cc7b4(0x12, 2);
    }
}
