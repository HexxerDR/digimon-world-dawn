#include "types.h"
#include "ov02_a.h"

extern u16 data_02254452[];

/* 0x0223A62C: draw the command icons of both sides. Partial: base and y swap registers (r8/sb); the
   declaration order of the other locals fixes the rest. */
void func_ov02_0223A62C(void) {
    Sprite *anchor;
    u16 pal;
    s32 side;
    s32 i;
    u8 n;
    s16 y;
    s32 base;

    anchor = func_02058E64(func_0205A34C());
    if (anchor == NULL) {
        return;
    }
    for (side = 0; side < 2; side++) {
        if (side == 0) {
            base = 0x2C;
            y = anchor->y - 0x30;
        } else {
            base = 0x2E;
            y = anchor->y + 0x10;
        }
        n = 0;
        pal = side;
        for (i = 0; i < 5; i++) {
            u8 id = g_Battle->icons[i][side].id;
            if (id != 0) {
                func_02058B9C(data_02254452[id - 1], (s16)((i + side) * 0x30 + 8), y, 3, 0, base + n);
                func_020590CC(base + n, pal);
                func_02058EB8(base + n);
                n++;
            }
        }
    }
}
