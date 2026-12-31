#include "types.h"

/* what the caller fills in */
typedef struct TypeParam0206F0DC {
    u8 bg;              /* 0x00: 0xFF = no window */
    u8 pad1;
    s16 x;              /* 0x02: tiles */
    s16 y;              /* 0x04 */
    u8 pad6[2];
    s32 mon;            /* 0x08 */
    u16 pal;            /* 0x0C */
    u16 unkE;           /* 0x0E */
    s16 unk10;          /* 0x10 */
    s16 unk12;          /* 0x12 */
    u16 unk14;          /* 0x14 */
    u16 flags;          /* 0x16: bit 0 = sub screen */
} TypeParam0206F0DC;

typedef struct TypePanel0206F0DC {
    u8 bg;              /* 0x00 */
    u8 state;           /* 0x01 */
    s16 x;              /* 0x02 */
    s16 y;              /* 0x04 */
    u8 pad6[2];
    s32 mon;            /* 0x08 */
    s32 sprTitle;       /* 0x0C */
    u16 pal;            /* 0x10 */
    u8 pad12[2];
    s32 sprIcon[3];     /* 0x14 */
    s32 sprValue[3];    /* 0x20 */
    u16 unk2C;          /* 0x2C */
    s16 unk2E;          /* 0x2E */
    s16 unk30;          /* 0x30 */
    u16 unk32;          /* 0x32 */
    u16 flags;          /* 0x34 */
    u16 unk36;          /* 0x36 */
    u8 pad38[0x128 - 0x38];
} TypePanel0206F0DC;    /* 0x128 */

typedef struct BgPos0206F0DC {
    u8 pad0[0xE];
    s16 x;              /* 0x0E */
    s16 y;              /* 0x10 */
} BgPos0206F0DC;

extern TypePanel0206F0DC data_0217EFC0[];

BgPos0206F0DC *sub_0204fbdc(u8 bg);
s32 sub_0207aaa8(u16 res, s32 x, s32 y, u16 pal, u16 a);
s32 sub_0207a944(u16 res, s32 x, s32 y, u16 pal, u16 a);
void sub_0207c078(s32 spr, s32 anim, s32 a);
void sub_0207c034(s32 spr, s32 anim, s32 a);
s32 sub_0206ea6c(s32 mon, s32 idx);

void func_arm9_0206F0DC(s16 idx, TypeParam0206F0DC *param)
{
    s32 i;
    TypePanel0206F0DC *panel = &data_0217EFC0[idx];
    BgPos0206F0DC *pos;

    if (panel->state & 1) {
        return;
    }
    panel->bg = param->bg;
    panel->state = 3;
    panel->x = param->x;
    panel->y = param->y;
    panel->mon = param->mon;
    panel->pal = param->pal;
    panel->unk2C = param->unkE;
    panel->unk2E = param->unk10;
    panel->unk30 = param->unk12;
    panel->unk32 = param->unk14;
    panel->flags = param->flags;
    panel->unk36 = 0x4e;

    if (panel->bg != 0xff) {
        pos = sub_0204fbdc(panel->bg);
        if (panel->flags & 1) {
            panel->sprTitle = sub_0207aaa8(0x1f6, (pos->x + (panel->x + 9)) * 8, (pos->y + (panel->y - 1)) * 8, panel->pal, 0);
            sub_0207c078(panel->sprTitle, 1, -1);
            for (i = 0; i < 3; i++) {
                panel->sprIcon[i] = sub_0207aaa8(0x200, (pos->x + (panel->x + 1)) * 8, (pos->y + (panel->y + 1 + i * 2)) * 8, panel->pal, 0);
                sub_0207c078(panel->sprIcon[i], sub_0206ea6c(panel->mon, i), -1);
                panel->sprValue[i] = sub_0207aaa8(0x200, (pos->x + (panel->x + 1)) * 8, (pos->y + (panel->y + 1 + i * 2)) * 8, panel->pal, 0);
                sub_0207c078(panel->sprValue[i], 6, -1);
            }
        } else {
            panel->sprTitle = sub_0207a944(0x1f6, (pos->x + (panel->x + 9)) * 8, (pos->y + (panel->y - 1)) * 8, panel->pal, 0);
            sub_0207c034(panel->sprTitle, 1, -1);
            for (i = 0; i < 3; i++) {
                panel->sprIcon[i] = sub_0207a944(0x200, (pos->x + (panel->x + 1)) * 8, (pos->y + (panel->y + 1 + i * 2)) * 8, panel->pal, 0);
                sub_0207c034(panel->sprIcon[i], sub_0206ea6c(panel->mon, i), -1);
                panel->sprValue[i] = sub_0207a944(0x200, (pos->x + (panel->x + 1)) * 8, (pos->y + (panel->y + 1 + i * 2)) * 8, panel->pal, 0);
                sub_0207c034(panel->sprValue[i], 6, -1);
            }
        }
    } else {
        if (panel->flags & 1) {
            panel->sprTitle = sub_0207aaa8(0x1f6, (panel->x + 9) * 8, (panel->y - 1) * 8, panel->pal, 0);
            sub_0207c078(panel->sprTitle, 1, -1);
            for (i = 0; i < 3; i++) {
                panel->sprIcon[i] = sub_0207aaa8(0x200, (panel->x + 1) * 8, (panel->y + 1 + i * 2) * 8, panel->pal, 0);
                sub_0207c078(panel->sprIcon[i], sub_0206ea6c(panel->mon, i), -1);
                panel->sprValue[i] = sub_0207aaa8(0x200, (panel->x + 1) * 8, (panel->y + 1 + i * 2) * 8, panel->pal, 0);
                sub_0207c078(panel->sprValue[i], 6, -1);
            }
        } else {
            panel->sprTitle = sub_0207a944(0x1f6, (panel->x + 9) * 8, (panel->y - 1) * 8, panel->pal, 0);
            sub_0207c034(panel->sprTitle, 1, -1);
            for (i = 0; i < 3; i++) {
                panel->sprIcon[i] = sub_0207a944(0x200, (panel->x + 1) * 8, (panel->y + 1 + i * 2) * 8, panel->pal, 0);
                sub_0207c034(panel->sprIcon[i], sub_0206ea6c(panel->mon, i), -1);
                panel->sprValue[i] = sub_0207a944(0x200, (panel->x + 1) * 8, (panel->y + 1 + i * 2) * 8, panel->pal, 0);
                sub_0207c034(panel->sprValue[i], 6, -1);
            }
        }
    }
}