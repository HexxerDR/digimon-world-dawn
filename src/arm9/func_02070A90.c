#include "types.h"

/* what the caller fills in */
typedef struct ListParam02070A90 {
    u8 bg;              /* 0x00: 0xFF = no window */
    u8 pad1;
    s16 x;              /* 0x02: tiles */
    s16 y;              /* 0x04 */
    u16 pal;            /* 0x06 */
    u16 palIcon[6];     /* 0x08 */
    u8 pad14[2];
    s16 objX;           /* 0x16 */
    s16 objY;           /* 0x18 */
    u16 unk1A;          /* 0x1A */
    u16 flags;          /* 0x1C: bit 0 = sub screen */
    s16 first;          /* 0x1E */
} ListParam02070A90;

typedef struct ListPanel02070A90 {
    u8 bg;              /* 0x000 */
    u8 state;           /* 0x001 */
    s16 x;              /* 0x002 */
    s16 y;              /* 0x004 */
    s16 count;          /* 0x006 */
    s32 sprRow[6];      /* 0x008 */
    u16 pal;            /* 0x020 */
    u8 pad22[2];
    s32 sprIcon[6];     /* 0x024 */
    u16 palIcon[6];     /* 0x03C */
    s16 objX;           /* 0x048 */
    s16 objY;           /* 0x04A */
    u16 unk4C;          /* 0x04C */
    u16 flags;          /* 0x04E */
    u16 unk50;          /* 0x050 */
    s16 first;          /* 0x052 */
    u8 nameBuf[0xF0];   /* 0x054 */
    u8 valueBuf[0x118]; /* 0x144 */
    s32 names[57];      /* 0x25C */
    s16 items[58];      /* 0x340 */
    s32 values[6];      /* 0x3B4 */
    s16 rows[6];        /* 0x3CC */
    s32 nameMenu;       /* 0x3D8 */
    s32 valueMenu;      /* 0x3DC */
} ListPanel02070A90;    /* 0x3E0 */

typedef struct BgPos02070A90 {
    u8 pad0[0xE];
    s16 x;              /* 0x0E */
    s16 y;              /* 0x10 */
} BgPos02070A90;

typedef struct MenuParam02070A90 {
    s32 *texts;         /* 0x00 */
    s16 *order;         /* 0x04 */
    u8 x;               /* 0x08 */
    u8 w;               /* 0x09 */
    s16 y;              /* 0x0A */
    u16 unkC;           /* 0x0C */
    s16 unkE;           /* 0x0E */
    s16 visible;        /* 0x10 */
    s16 total;          /* 0x12 */
    u8 *style;          /* 0x14 */
    u16 flags;          /* 0x18 */
    u16 unk1A;          /* 0x1A */
    s16 first;          /* 0x1C */
    u8 *buffer;         /* 0x20 */
    u8 bg;              /* 0x24 */
    u8 slots[8];        /* 0x25 */
} MenuParam02070A90;

extern ListPanel02070A90 g_arm9_0217F5C0[];
extern u16 data_02139CF8[][4];
extern u8 data_021251D0[];
extern u8 data_02125200[];

s32 sub_0203d528(s16 id);
s16 sub_0205f678(s16 *dst, void *list);
s32 sub_020734d8(s16 id);
BgPos02070A90 *sub_0204fbdc(u8 bg);
s32 sub_0207aaa8(u16 res, s32 x, s32 y, u16 pal, u16 a);
s32 sub_0207a944(u16 res, s32 x, s32 y, u16 pal, u16 a);
s32 sub_0205fb14(MenuParam02070A90 *param);

void func_arm9_02070A90(s16 idx, ListParam02070A90 *param)
{
    s32 i;
    ListPanel02070A90 *panel = &g_arm9_0217F5C0[idx];
    BgPos02070A90 *pos;
    MenuParam02070A90 menu;
    s32 visible;

    if (panel->state & 1) {
        return;
    }
    panel->bg = param->bg;
    panel->state = 3;
    panel->x = param->x;
    panel->y = param->y;
    panel->pal = param->pal;
    for (i = 0; i < 6; i++) {
        panel->palIcon[i] = param->palIcon[i];
    }
    panel->objX = param->objX;
    panel->objY = param->objY;
    panel->unk4C = param->unk1A;
    panel->flags = param->flags;
    panel->unk50 = 0x84;
    panel->first = param->first;

    for (i = 0; i < 57; i++) {
        panel->names[i] = sub_0203d528(i + 0x56);
    }
    panel->count = sub_0205f678(panel->items, data_02139CF8);
    visible = 6;
    if (panel->count < 6) {
        visible = panel->count;
    }
    for (i = 0; i < visible; i++) {
        panel->values[i] = sub_020734d8(panel->items[panel->first + i] + 0x56);
        panel->rows[i] = i;
    }

    if (panel->bg != 0xff) {
        pos = sub_0204fbdc(panel->bg);
        if (panel->flags & 1) {
            for (i = 0; i < visible; i++) {
                panel->sprRow[i] = sub_0207aaa8(0x201, (pos->x + (panel->x + 2)) * 8, (pos->y + (panel->y + 1 + i * 2)) * 8, panel->pal, 0);
                panel->sprIcon[i] = sub_0207aaa8(0x1f2, (pos->x + (panel->x + 20)) * 8, (pos->y + (panel->y + 1 + i * 2)) * 8, panel->palIcon[i], 0);
            }
        } else {
            for (i = 0; i < visible; i++) {
                panel->sprRow[i] = sub_0207a944(0x201, (pos->x + (panel->x + 2)) * 8, (pos->y + (panel->y + 1 + i * 2)) * 8, panel->pal, 0);
                panel->sprIcon[i] = sub_0207a944(0x1f2, (pos->x + (panel->x + 20)) * 8, (pos->y + (panel->y + 1 + i * 2)) * 8, panel->palIcon[i], 0);
            }
        }
    } else {
        if (panel->flags & 1) {
            for (i = 0; i < visible; i++) {
                panel->sprRow[i] = sub_0207aaa8(0x201, (panel->x + 2) * 8, (panel->y + 1 + i * 2) * 8, panel->pal, 0);
                panel->sprIcon[i] = sub_0207aaa8(0x1f2, (panel->x + 20) * 8, (panel->y + 1 + i * 2) * 8, panel->palIcon[i], 0);
            }
        } else {
            /* the original calls the sub-screen function here too */
            for (i = 0; i < visible; i++) {
                panel->sprRow[i] = sub_0207aaa8(0x201, (panel->x + 2) * 8, (panel->y + 1 + i * 2) * 8, panel->pal, 0);
                panel->sprIcon[i] = sub_0207aaa8(0x1f2, (panel->x + 20) * 8, (panel->y + 1 + i * 2) * 8, panel->palIcon[i], 0);
            }
        }
    }

    menu.texts = panel->names;
    menu.order = panel->items;
    menu.x = panel->objX;
    menu.w = 11;
    menu.y = panel->objY;
    menu.unkC = panel->unk4C;
    menu.unkE = -1;
    menu.visible = visible;
    menu.total = 57;
    menu.style = data_021251D0;
    menu.flags = panel->flags;
    menu.unk1A = 1;
    menu.first = panel->first;
    menu.buffer = panel->nameBuf;
    menu.bg = param->bg;
    for (i = 0; i < 8; i++) {
        menu.slots[i] = 0;
    }
    panel->nameMenu = sub_0205fb14(&menu);

    menu.texts = panel->values;
    menu.order = panel->rows;
    menu.x = panel->objX;
    menu.w = 3;
    menu.y = panel->objY + 0x84;
    menu.unkC = panel->unk4C;
    menu.unkE = -1;
    menu.visible = visible;
    menu.total = (panel->count < 6) ? 6 : visible;
    menu.style = data_02125200;
    menu.flags = panel->flags | 2;
    menu.unk1A = 1;
    menu.first = 0;
    menu.buffer = panel->valueBuf;
    menu.bg = param->bg;
    for (i = 0; i < 8; i++) {
        menu.slots[i] = 0;
    }
    panel->valueMenu = sub_0205fb14(&menu);
}