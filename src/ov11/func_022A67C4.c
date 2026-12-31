#include "types.h"

typedef struct Point022A67C4 {
    s16 x;
    s16 y;
    u8 pad4[4];
    s16 angle;          /* 0x08 */
} Point022A67C4;

typedef struct Ring022A67C4 {
    u8 pad0[0x2C];
    Point022A67C4 *point;   /* 0x2C */
    u8 pad30[0x48];
    s32 sprites[4];     /* 0x78 */
} Ring022A67C4;

typedef struct Fx022A67C4 {
    s32 v;
} Fx022A67C4;

extern s16 data_02100B08[];    /* sine */
extern s16 data_02100D08[];    /* cosine */

void sub_0207d260(s32 spr, u16 priority);
void sub_0207c37c(s32 spr, s16 x, s16 y);
void sub_0207c414(s32 spr, Fx022A67C4 scaleX, Fx022A67C4 scaleY);

/* Four ring sprites around the point; the same code as ov07 0x0229F820. */
void func_ov11_022A67C4(Ring022A67C4 *ring)
{
    s16 a;
    s16 c;
    s16 x;
    s16 y;
    Fx022A67C4 sx1;
    Fx022A67C4 sy1;
    Fx022A67C4 sy4;
    Fx022A67C4 sy3;
    Fx022A67C4 sy2;
    Fx022A67C4 sx4;
    Fx022A67C4 sx3;
    Fx022A67C4 sx2;

    sub_0207d260(ring->sprites[0], 2);
    a = 0xe0 - ring->point->angle;
    if (a < 0) a += 0x100;
    a %= 256;
    x = (data_02100B08[a] * 0x58) / 256;
    y = (data_02100D08[a] * 0x58) / 256;
    x += ring->point->x + 100;
    y += ring->point->y + 100;
    sub_0207c37c(ring->sprites[0], x, y);
    c = 0x100 - ring->point->angle;
    if (c < 0) c += 0x100;
    c %= 256;
    if (c > 0xc0) {
        sx1.v = sy1.v = ((c - 0xc0) * 0x400) / 2 + 0x8000;
    } else if (c < 0x40) {
        sx1.v = sy1.v = ((0x40 - c) * 0x400) / 2 + 0x8000;
    } else {
        sx1.v = sy1.v = 0x8000;
    }
    sub_0207c414(ring->sprites[0], sx1, sy1);

    sub_0207d260(ring->sprites[1], 2);
    a -= 0x40;
    if (a < 0) a += 0x100;
    a %= 256;
    x = (data_02100B08[a] * 0x58) / 256;
    y = (data_02100D08[a] * 0x58) / 256;
    x += ring->point->x + 100;
    y += ring->point->y + 100;
    sub_0207c37c(ring->sprites[1], x, y);
    c -= 0x40;
    if (c < 0) c += 0x100;
    c %= 256;
    if (c > 0xc0) {
        sx2.v = sy2.v = ((c - 0xc0) * 0x400) / 2 + 0x8000;
    } else if (c < 0x40) {
        sx2.v = sy2.v = ((0x40 - c) * 0x400) / 2 + 0x8000;
    } else {
        sx2.v = sy2.v = 0x8000;
    }
    sub_0207c414(ring->sprites[1], sx2, sy2);

    sub_0207d260(ring->sprites[2], 2);
    a -= 0x40;
    if (a < 0) a += 0x100;
    a %= 256;
    x = (data_02100B08[a] * 0x58) / 256;
    y = (data_02100D08[a] * 0x58) / 256;
    x += ring->point->x + 100;
    y += ring->point->y + 100;
    sub_0207c37c(ring->sprites[2], x, y);
    c -= 0x40;
    if (c < 0) c += 0x100;
    c %= 256;
    if (c > 0xc0) {
        sx3.v = sy3.v = ((c - 0xc0) * 0x400) / 2 + 0x8000;
    } else if (c < 0x40) {
        sx3.v = sy3.v = ((0x40 - c) * 0x400) / 2 + 0x8000;
    } else {
        sx3.v = sy3.v = 0x8000;
    }
    sub_0207c414(ring->sprites[2], sx3, sy3);

    sub_0207d260(ring->sprites[3], 2);
    a -= 0x40;
    if (a < 0) a += 0x100;
    a %= 256;
    x = (data_02100B08[a] * 0x58) / 256;
    y = (data_02100D08[a] * 0x58) / 256;
    x += ring->point->x + 100;
    y += ring->point->y + 100;
    sub_0207c37c(ring->sprites[3], x, y);
    c -= 0x40;
    if (c < 0) c += 0x100;
    c %= 256;
    if (c > 0xc0) {
        sx4.v = sy4.v = ((c - 0xc0) * 0x400) / 2 + 0x8000;
    } else if (c < 0x40) {
        sx4.v = sy4.v = ((0x40 - c) * 0x400) / 2 + 0x8000;
    } else {
        sx4.v = sy4.v = 0x8000;
    }
    sub_0207c414(ring->sprites[3], sx4, sy4);
}
