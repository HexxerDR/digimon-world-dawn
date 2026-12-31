#include "types.h"

typedef struct {
    s32 dx;
    s32 dy;
    s32 dist2;
    s32 valid;
} Near0202AD38;

typedef struct {
    u8 pad0[0x22];
    u16 flags;          /* 0x22: 1 no wrap, 2 same row only, 4 same column only, 8 silent */
    u8 pad24[2];
    s16 result;         /* 0x26 */
    s16 cursor;         /* 0x28 */
} Menu0202AD38;

typedef struct {
    s16 count;
    s16 xy[64];         /* x0, y0, x1, y1, ... */
} Points0202AD38;

extern Points0202AD38 *sub_0202b2a4(Menu0202AD38 *menu);
extern u16 sub_02080aec(void);
extern void sub_0204bfa4(u16 se);

void func_arm9_0202AD38(Menu0202AD38 *menu)
{
    Near0202AD38 list[32];
    Points0202AD38 *pos;
    s32 cx;
    s32 cy;
    s32 count;
    s16 best = -1;
    s32 i;
    s32 limit;          /* nearest so far, then farthest so far when wrapping round */

    pos = sub_0202b2a4(menu);
    count = pos->count;
    if (count == 0) {
        menu->cursor = 0;
        menu->result = -1;
        return;
    }
    cx = pos->xy[menu->cursor * 2];
    cy = pos->xy[menu->cursor * 2 + 1];
    for (i = 0; i < count; i++) {
        if (pos->xy[i * 2] == -1) {
            list[i].valid = 0;
        } else {
            list[i].dx = pos->xy[i * 2] - cx;
            list[i].dy = pos->xy[i * 2 + 1] - cy;
            list[i].dist2 = list[i].dx * list[i].dx + list[i].dy * list[i].dy;
            list[i].valid = 1;
        }
    }

    if (sub_02080aec() & 0x10) {
        limit = 100000;
        best = -1;
        for (i = 0; i < count; i++) {
            if (list[i].valid != 0 && list[i].dx > 0 && (!(menu->flags & 2) || cy == pos->xy[i * 2 + 1])) {
                if (list[i].dist2 < limit) {
                    limit = list[i].dist2;
                    best = i;
                }
            }
        }
        if (best == -1 && !(menu->flags & 0x11)) {
            for (i = 0, limit = 0; i < count; i++) {
                if (list[i].valid != 0 && list[i].dx < 0 && (!(menu->flags & 2) || cy == pos->xy[i * 2 + 1])) {
                    if (list[i].dist2 > limit) {
                        limit = list[i].dist2;
                        best = i;
                    }
                }
            }
        }
    } else if (sub_02080aec() & 0x20) {
        limit = 100000;
        best = -1;
        for (i = 0; i < count; i++) {
            if (list[i].valid != 0 && list[i].dx < 0 && (!(menu->flags & 2) || cy == pos->xy[i * 2 + 1])) {
                if (list[i].dist2 < limit) {
                    limit = list[i].dist2;
                    best = i;
                }
            }
        }
        if (best == -1 && !(menu->flags & 0x11)) {
            for (i = 0, limit = 0; i < count; i++) {
                if (list[i].valid != 0 && list[i].dx > 0 && (!(menu->flags & 2) || cy == pos->xy[i * 2 + 1])) {
                    if (list[i].dist2 > limit) {
                        limit = list[i].dist2;
                        best = i;
                    }
                }
            }
        }
    } else if (sub_02080aec() & 0x80) {
        limit = 100000;
        best = -1;
        for (i = 0; i < count; i++) {
            if (list[i].valid != 0 && list[i].dy > 0) {
                s32 off = cx - pos->xy[i * 2];

                if (!(menu->flags & 4) || off == 0) {
                    if (list[i].dist2 < limit) {
                        limit = list[i].dist2;
                        best = i;
                    }
                }
            }
        }
        if (best == -1 && !(menu->flags & 0x21)) {
            for (i = 0, limit = 0; i < count; i++) {
                if (list[i].valid != 0 && list[i].dy < 0) {
                    s32 off = pos->xy[i * 2] - cx;

                    if (!(menu->flags & 4) || off == 0) {
                        if (list[i].dist2 > limit) {
                            limit = list[i].dist2;
                            best = i;
                        }
                    }
                }
            }
        }
    } else if (sub_02080aec() & 0x40) {
        limit = 100000;
        best = -1;
        for (i = 0; i < count; i++) {
            if (list[i].valid != 0 && list[i].dy < 0) {
                s32 off = pos->xy[i * 2] - cx;

                if (!(menu->flags & 4) || off == 0) {
                    if (list[i].dist2 < limit) {
                        limit = list[i].dist2;
                        best = i;
                    }
                }
            }
        }
        if (best == -1 && !(menu->flags & 0x21)) {
            for (i = 0, limit = 0; i < count; i++) {
                if (list[i].valid != 0 && list[i].dy > 0) {
                    s32 off = cx - pos->xy[i * 2];

                    if (!(menu->flags & 4) || off == 0) {
                        if (list[i].dist2 > limit) {
                            limit = list[i].dist2;
                            best = i;
                        }
                    }
                }
            }
        }
    }

    if (best == -1) {
        return;
    }
    if (menu->cursor != best && !(menu->flags & 8)) {
        sub_0204bfa4(0);
    }
    menu->cursor = best;
    menu->result = best;
}



