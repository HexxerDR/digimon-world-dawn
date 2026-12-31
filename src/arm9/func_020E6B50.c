#include "types.h"

typedef struct {
    s32 text;
    u8 kind;
    u8 width;
    u8 height;
    u8 selectable;
    s32 name;
} MenuItem020E6B50; /* 0xc bytes */

typedef struct {
    s32 used;
    s32 species;
    u8 pad8[0x164 - 8];
} Monster020E6B50;

typedef struct {
    u8 pad0[0x238];
    u8 tamerName[0x50];
    Monster020E6B50 party[0x28];
} Save020E6B50;

extern Save020E6B50 g_arm9_021357C8;

extern s32 sub_020307b4(s32);
extern s32 sub_02030698(s32);
extern s32 sub_0203d720(s16);
extern u16 sub_02030c20(Monster020E6B50 *);
extern s32 sub_020304ec(Monster020E6B50 *);

s32 func_arm9_020E6B50(MenuItem020E6B50 *items)
{
    s32 i;
    s32 count = 0;
    MenuItem020E6B50 *item;

    items[count].text = sub_020307b4(1);
    items[count].kind = 0xd;
    items[count].width = 0x10;
    items[count].height = 0x1a;
    items[count].selectable = 0;
    items[count].name = (s32)g_arm9_021357C8.tamerName;
    count++;
    if (g_arm9_021357C8.party[0].used == 0) {
        for (i = 0; i < 0x29; i++) {
            item = &items[count++];
            item->text = sub_02030698(i + 0x61);
            item->kind = 0xf;
            item->width = 0x10;
            item->height = 0x11;
            item->selectable = 1;
            item->name = sub_0203d720(i + 0x61);
            if (count >= 0x29) {
                break;
            }
        }
        return count;
    }
    for (i = 0; i < 0x28; i++) {
        if (g_arm9_021357C8.party[i].used != 0) {
            item = &items[count++];
            item->text = sub_02030698(g_arm9_021357C8.party[i].species);
            item->kind = 0xf;
            item->width = 0x10;
            item->height = 0x11;
            if (sub_02030c20(&g_arm9_021357C8.party[i]) & 0x10) {
                item->kind = 0;
                item->width = 0;
                item->height = 0;
            }
            item->selectable = 1;
            item->name = sub_020304ec(&g_arm9_021357C8.party[i]);
            if (count >= 0x29) {
                break;
            }
        }
    }
    return count;
}