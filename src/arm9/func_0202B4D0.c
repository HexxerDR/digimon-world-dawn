#include "types.h"
#include "arm9_aa.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect4D0;

typedef struct {
    u16 a0;
    u16 a1;
    u16 a2;
} Oam4D0;

typedef struct {
    u16 n;
    u16 pad;
    Oam4D0 *list;
} Blk4D0;

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad4[2];
    s16 h6;
    u8 pad8[0x40];
    Blk4D0 **w48;
} Obj4D0;

extern u16 g_arm9_02100A40[4][4];
extern u16 g_arm9_02100A28[4][4];

Rect4D0 func_arm9_0202B4D0(Obj4D0 *o)
{
    Rect4D0 r;
    Blk4D0 *b;
    s32 minx;
    s32 i;
    s32 miny;
    s32 maxx;
    s32 maxy;

    b = o->w48[1];
    minx = 9999;
    miny = 9999;
    maxx = 0;
    maxy = 0;
    for (i = 0; i < b->n; i++) {
        s32 a0;
        s32 a1;
        long x; /* changed in place, as in 0202C084 */
        long y;
        s32 sh;
        s32 sz;
        s32 w;
        s32 h;

        a0 = b->list[i].a0;
        a1 = b->list[i].a1;
        y = a0 & 0xff;
        if (y & 0xff80) {
            y |= ~0x7f;
        }
        y += o->h6;
        x = a1 & 0x1ff;
        if (x & 0xff00) {
            x |= ~0xff;
        }
        x += o->h2;
        sh = a0 >> 14;
        sz = a1 >> 14;
        w = g_arm9_02100A40[sh][sz];
        h = g_arm9_02100A28[sh][sz];
        if (x < minx) {
            minx = x;
        }
        if (y < miny) {
            miny = y;
        }
        if (x + w > minx + maxx) {
            maxx = x + w;
        }
        if (y + h > miny + maxy) {
            maxy = y + h;
        }
    }
    r.x = minx;
    r.y = miny;
    r.w = maxx - minx;
    r.h = maxy - miny;
    return r;
}