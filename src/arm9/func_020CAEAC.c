#include "types.h"

typedef struct Pt020CAEAC {
    s16 x;
    s16 y;
} Pt020CAEAC;

typedef struct MapNode020CAEAC {
    Pt020CAEAC pos;     /* in tiles */
    u8 pad4[0x14];
} MapNode020CAEAC;

typedef struct Map020CAEAC {
    s16 scroll;         /* 0x00 */
    s16 scrollMin;      /* 0x02 */
    s16 scrollMax;      /* 0x04 */
    u8 pad6[2];
    s32 nodeObj[21];    /* 0x08 */
    u8 nodeOn[21];      /* 0x5C */
    u8 pad71[3];
    s32 cursorObj;      /* 0x74 */
    Pt020CAEAC cursor;  /* 0x78 */
    s32 arrowObj[2];    /* 0x7C */
    s32 markObj[2];     /* 0x84 */
    u8 pad8C[4];
    s32 goalObj;        /* 0x90 */
    s16 goal;           /* 0x94 */
    s16 hover;          /* 0x96 */
    s16 snapped;        /* 0x98 */
    s16 moveTo;         /* 0x9A */
    s32 silent;         /* 0x9C */
} Map020CAEAC;

extern MapNode020CAEAC g_arm9_0211BE44[] __attribute__((aligned(4)));

s32 sub_020ccba0(s32 a);
s32 sub_0208113c(void);
s32 sub_0208118c(void);
s32 sub_0208119c(void);
s32 sub_0208114c(void);
s32 sub_020cb628(Map020CAEAC *map, s16 x, s16 y);
s32 sub_020cccd4(s32 a);
u32 sub_02080aac(void);
u32 sub_02080abc(void);
s32 sub_020cc8c4(void);
void sub_0204bfa4(s32 a);
void sub_020cb5e0(s32 obj, s32 a, s32 b);
void sub_0207d320(s32 obj, s32 a);
void sub_0207c1b4(s32 obj, s32 a);
void sub_0207c284(s32 obj, s32 a);
void sub_0207c37c(s32 obj, s32 x, s32 y);
void sub_0204b62c(s32 a, s16 x, s16 y);

s32 func_arm9_020CAEAC(Map020CAEAC *map)
{
    s32 flags;
    s32 i;
    s16 next;
    s16 x;
    s16 y;
    Pt020CAEAC target;
    Pt020CAEAC cur;
    s32 ret;

    flags = 0;
    ret = 0;
    cur.x = map->cursor.x + map->scroll;
    cur.y = map->cursor.y;

    if (map->moveTo >= 0) {
        target.x = map->scroll + (g_arm9_0211BE44[map->moveTo].pos.x << 3);
        target.y = g_arm9_0211BE44[map->moveTo].pos.y << 3;
        flags |= 3;
    } else if (sub_020ccba0(1) != 1) {
        if (sub_0208113c()) {
            target.x = sub_0208118c();
            target.y = sub_0208119c();
            flags |= 1;
            if (sub_0208114c() == 0) {
                flags |= 2;
            } else {
                s32 hit = sub_020cb628(map, target.x, target.y);

                if (hit == map->hover) {
                    flags |= 4;
                }
            }
        } else {
            target.x = cur.x;
            target.y = cur.y;
            if (sub_020cccd4(2)) {
                flags |= 1;
                if (sub_02080aac() & 0x40) {
                    target.y -= 4;
                }
                if (sub_02080aac() & 0x80) {
                    target.y += 4;
                }
                if (sub_02080aac() & 0x20) {
                    target.x -= 4;
                    if (target.x < 0xe0) {
                        flags |= 2;
                    }
                }
                if (sub_02080aac() & 0x10) {
                    target.x += 4;
                    if (target.x > 0x20) {
                        flags |= 2;
                    }
                }
            } else if (sub_02080abc() & 1) {
                flags |= 4;
            } else if (sub_02080abc() & 2) {
                next = sub_020cc8c4() ? 1 : 0;
                if (map->hover != next) {
                    map->moveTo = next;
                    return 0;
                }
            }
        }
        if (target.x >= 0xf8) {
            target.x = 0xf8;
        } else if (target.x <= 8) {
            target.x = 8;
        }
        if (target.y >= 0xb8) {
            target.y = 0xb8;
        } else if (target.y <= 8) {
            target.y = 8;
        }
    }

    if ((flags & 4) && map->hover != -1 && map->moveTo == -1) {
        sub_0204bfa4(1);
        map->snapped = -1;
        ret = 1;
        map->silent = 1;
    }

    if (flags & 1) {
        Pt020CAEAC mid;
        Pt020CAEAC from;
        Pt020CAEAC to;

        from.x = map->cursor.x;
        from.y = map->cursor.y;
        to.x = target.x - map->scroll;
        to.y = target.y;
        mid.x = (from.x + to.x) / 2;
        mid.y = (from.y + to.y) / 2;
        if (map->snapped == -1 || map->moveTo != -1) {
            sub_0207c37c(map->cursorObj, (u16)(mid.x + map->scroll), (u16)mid.y);
        }
        map->cursor.x = mid.x;
        map->cursor.y = mid.y;
    }

    if (flags & 2) {
        if (cur.x <= 0x20) {
            map->scroll += 2;
            if (map->moveTo >= 0) {
                map->scroll += 2;
            }
        }
        if (cur.x >= 0xe0) {
            map->scroll -= 2;
            if (map->moveTo >= 0) {
                map->scroll -= 2;
            }
        }
    }

    if (map->scroll >= map->scrollMax) {
        map->scroll = map->scrollMax;
    } else if (map->scroll <= map->scrollMin) {
        map->scroll = map->scrollMin;
    }

    map->hover = sub_020cb628(map, map->cursor.x + map->scroll, map->cursor.y);

    if (map->moveTo >= 0 && map->cursor.x > -map->scroll + 0x20 && map->cursor.x < -map->scroll + 0xe0
        && map->moveTo == map->hover) {
        map->moveTo = -1;
        map->snapped = -1;
    }

    if (map->hover != -1) {
        if (map->nodeOn[map->hover] == 1 && map->snapped != map->hover) {
            map->cursor.x = g_arm9_0211BE44[map->hover].pos.x << 3;
            map->cursor.y = g_arm9_0211BE44[map->hover].pos.y << 3;
            sub_0207c37c(map->cursorObj, (u16)(map->cursor.x + map->scroll), (u16)map->cursor.y);
            map->snapped = map->hover;
            if (map->moveTo == -1 && map->silent == 0) {
                sub_0204bfa4(0);
            }
            map->silent = 0;
        }
    } else {
        map->snapped = -1;
    }

    if (map->hover == -1) {
        sub_020cb5e0(map->cursorObj, 0, 0);
        sub_0207d320(map->cursorObj, 0);
    } else {
        sub_020cb5e0(map->cursorObj, 1, 0);
        sub_0207d320(map->cursorObj, 2);
    }

    for (i = 0; i < 21; i++) {
        if (map->nodeOn[i]) {
            if (map->hover == i) {
                sub_0207c1b4(map->nodeObj[i], 0x40);
            } else {
                sub_0207c284(map->nodeObj[i], 0x40);
            }
        }
    }

    if (map->scroll >= map->scrollMax) {
        sub_0207c1b4(map->arrowObj[0], 0x40);
    } else {
        sub_0207c284(map->arrowObj[0], 0x40);
    }
    if (map->scroll <= map->scrollMin) {
        sub_0207c1b4(map->arrowObj[1], 0x40);
    } else {
        sub_0207c284(map->arrowObj[1], 0x40);
    }

    for (i = 0; i < 21; i++) {
        x = map->scroll + (g_arm9_0211BE44[i].pos.x << 3);
        y = g_arm9_0211BE44[i].pos.y << 3;
        sub_0207c37c(map->nodeObj[i], x, y);
        if (i == 5 && map->markObj[0] >= 0) {
            sub_0207c37c(map->markObj[0], x, y);
        }
        if (i == 20 && map->markObj[1] >= 0) {
            sub_0207c37c(map->markObj[1], x, y);
        }
    }

    if (map->goal >= 0) {
        sub_0207c37c(map->goalObj, (s16)(map->scroll + (g_arm9_0211BE44[map->goal].pos.x << 3)),
                     (s16)(g_arm9_0211BE44[map->goal].pos.y << 3));
    }
    sub_0204b62c(0, map->scroll * -1, 0);
    return ret;
}