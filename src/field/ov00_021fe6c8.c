/* ov00 0x021FE6C8-0x021FEC98: the drag-to-look-around task of the map. .bss 0x022141EC. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/overlays.h"
#include "shared/ov00.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/arm9_args.h"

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

/* .bss 0x022141EC: id of the scroll task 021FE724, 0 = none */
s32 D_022141EC;

/* 0x021FE6C8 */
void func_ov00_021FE6C8(void)
{
    D_022141EC = 0;
}

/* 0x021FE6DC */
void func_ov00_021FE6DC(void)
{
    if (D_022141EC == 0) {
        ScrollTask021FE724 *e = sub_02082320(func_ov00_021FE724, 0x12E);
        e->state = 0;
        e->timer = 0;
        D_022141EC = sub_020824b8(e);
    }
}

/* 0x021FE724 */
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
        if (sub_0202eafc(0xc2c) != 0) {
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
        if (sub_0203e908(-0x7fee) != 2 || sub_0202eafc(0xbb9) != 0) {
            func_ov00_022039EC(task->startX, task->startY, -1);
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
        sub_0207c3c8(task->sprite, (u16)task->x, (u16)task->y); /* K4: ROM +0x2E0 ldrh; wide caller 02036330 */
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
        func_ov00_022039EC(x, y, -1);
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
        func_ov00_022039EC(task->startX - dx, task->startY - dy, -1);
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

/* 0x021FEC4C */
void func_ov00_021FEC4C(void)
{
    s32 h;
    ScrollTask021FE724 *task;
    if (D_022141EC == 0) return;
    task = sub_0208245c();
    h = task->sprite;
    if (h != -1) {
        sub_0207ad14(h);
    }
    sub_020823e8(D_022141EC);
    D_022141EC = 0;
}
