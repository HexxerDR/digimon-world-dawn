#include "types.h"

typedef struct {
    u8 pad0[4];
    u16 h6;
    u8 pad8[0xc];
    s16 w;
    s16 h;
    u8 pad16[0xe];
    u16 *buf;
} P0204FE74;

extern P0204FE74 *sub_0204fbdc(u8);

void func_arm9_0204FE74(u8 id, s32 x, s32 y, s32 w, s16 h, s32 tile)
{
    P0204FE74 *p;
    s32 i;
    s32 j;



    p = sub_0204fbdc(id);
    if (p->buf == 0) {
        return;
    }
    if (x == -1) {
        x = 0;
    }
    if (y == -1) {
        y = 0;
    }
    if (w == -1) {
        w = p->w;
    }
    if (h == -1) {
        h = p->h;
    }
    if (tile == 0xffff) {
        tile = p->h6;
    }

    for (j = 0; j < h; j++) {
        for (i = 0; i < w; i++) {
            (p->buf + x)[p->w * y + i] = tile;
        }
        y++;
    }
}




