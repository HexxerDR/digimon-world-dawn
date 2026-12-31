#include "types.h"

typedef union Fx021FE724 {
    s32 all;
    struct {
        u16 frac;
        s16 whole;
    } part;
} Fx021FE724;

typedef struct ScrollTask021FE724 {
    u8 pad0[0x1c];
    s32 state;          /* 0x1C */
    u16 timer;          /* 0x20 */
    u16 flags;          /* 0x22 */
    s32 sprite;         /* 0x24 */
    s16 startX;         /* 0x28 */
    s16 startY;         /* 0x2A */
    s16 baseX;          /* 0x2C */
    s16 baseY;          /* 0x2E */
    s16 grabX;          /* 0x30 */
    s16 grabY;          /* 0x32 */
    s16 x;              /* 0x34 */
    s16 y;              /* 0x36 */
    s16 distance;       /* 0x38 */
    s16 released;       /* 0x3A */
} ScrollTask021FE724;

ScrollTask021FE724 *sub_0208245c(void);
s32 sub_0208113c(void);
s32 sub_02080aac(void);
s32 sub_0208118c(void);
s32 sub_0208119c(void);
void sub_0207edac(Fx021FE724 *x, Fx021FE724 *y, s16 *w, s16 *h);
s32 func_0202EAFC(s16 flag);
s32 sub_0203e908(s32 a);
void sub_0202ea00(s32 flag);
s32 sub_0202e4f8(s32 id, s32 x, s32 y, s32 a, s32 b, s32 c, s32 d, s32 e);
void sub_0207c078(s32 sprite, s32 a, s32 b);
void sub_02061c38(s32 a, s32 b);
void sub_022039ec(s16 x, s16 y, s32 a);
void sub_02061b58(s32 a, s32 b);
void sub_0207ad14(s32 sprite);
void sub_0207c3c8(s32 sprite, u16 x, u16 y);
void sub_0204bfa4(s32 sound);
void sub_0202ea98(s32 flag);

void func_ov00_021FE724(void)
{
    Fx021FE724 scrollX;
    Fx021FE724 scrollY;
    s16 mapW;
    s16 mapH;
    ScrollTask021FE724 *task;
    s32 keys;
    s16 penX;
    s16 penY;
    s32 touch;
    s16 dx;
    s16 dy;
    s16 x;
    s16 y;

    task = sub_0208245c();
    touch = sub_0208113c();
    keys = sub_02080aac();
    penX = sub_0208118c();
    penY = sub_0208119c();
    sub_0207edac(&scrollX, &scrollY, &mapW, &mapH);
    if (task->timer != 0) {
        task->timer--;
        return;
    }

    switch (task->state) {
    case 0:
        task->distance = 0;
        task->released = 0;
        task->sprite = -1;
        task->flags = 0;
        task->state = 500;
        break;
    case 500:
        if (touch != 0) {
            return;
        }
        if ((keys & 0x2f0f) == 0) {
            task->state++;
        }
        break;
    case 501:
        if (func_0202EAFC(0xc2c) != 0) {
            return;
        }
        if (touch == 0) {
            return;
        }
        if (sub_0203e908(-0x7fee) != 2) {
            return;
        }
        task->flags &= ~1;
        sub_0202ea00(0xc2c);
        task->sprite = sub_0202e4f8(0x1c9, 999, 999, 0, 0, 0, 0, 0);
        sub_0207c078(task->sprite, 0, 1);
        task->startX = scrollX.part.whole;
        task->startY = scrollY.part.whole;
        task->baseX = scrollX.part.whole;
        task->baseY = scrollY.part.whole;
        task->grabX = penX;
        task->grabY = penY;
        task->x = penX;
        task->y = penY;
        sub_02061c38(0, 2);
        task->state = 600;
        /* fall through */
    case 600:
        if (sub_0203e908(-0x7fee) != 2 || func_0202EAFC(0xbb9) != 0) {
            sub_022039ec(task->startX, task->startY, -1);
            sub_02061b58(0, 2);
            sub_0207ad14(task->sprite);
            task->sprite = -1;
            task->state = 500;
            return;
        }
        if (touch == 0) {
            task->released++;
            if (task->released > 0) {
                sub_0207c3c8(task->sprite, 999, 999);
                task->state++;
                return;
            }
        } else {
            task->released = 0;
        }
        dx = (penX - task->x) / 2;
        dy = (penY - task->y) / 2;
        task->x += dx;
        task->y += dy;
        sub_0207c3c8(task->sprite, task->x, task->y);
        x = task->baseX - (task->x - task->grabX);
        y = task->baseY - (task->y - task->grabY);
        if (x < 0 || x > mapW * 8 - 0x100) {
            task->grabX = task->x;
            task->baseX = scrollX.part.whole;
        }
        if (y < 0 || y > mapH * 8 - 0xc0) {
            task->grabY = task->y;
            task->baseY = scrollY.part.whole;
        }
        sub_022039ec(x, y, -1);
        dx = dx * dx + dy * dy;
        if (dx > 0 && dx < 4) {
            dx = 4;
        }
        task->distance += dx;
        if (task->distance > 0x80) {
            sub_0204bfa4(3);
            task->distance = 0;
        }
        if ((task->flags & 1) == 0) {
            task->flags |= 1;
            sub_0204bfa4(1);
        }
        break;
    case 601:
        if (touch != 0) {
            return;
        }
        if ((keys & 0x2f0f) != 0) {
            return;
        }
        if ((task->flags & 1) != 0) {
            sub_0204bfa4(0xe);
        }
        task->state = 700;
        break;
    case 700:
        dx = (task->startX - scrollX.part.whole) * 80 / 100;
        dy = (task->startY - scrollY.part.whole) * 80 / 100;
        sub_022039ec(task->startX - dx, task->startY - dy, -1);
        if (dx != 0 || dy != 0) {
            return;
        }
        task->state++;
        break;
    case 701:
        sub_02061b58(0, 2);
        if (task->sprite != -1) {
            sub_0207ad14(task->sprite);
            task->sprite = -1;
        }
        sub_0202ea98(0xc2c);
        task->state = 500;
        break;
    case 10000:
        break;
    }
}