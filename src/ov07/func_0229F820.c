#include "types.h"

typedef struct Pos0229F820 {
    s16 x;
    s16 pad2;
    s16 y;
} Pos0229F820;

typedef struct Ring0229F820 {
    u8 pad0[0x4C];
    s32 sprites[4];     /* 0x4C */
    s16 angle;          /* 0x5C */
} Ring0229F820;

typedef struct Fx0229F820 {
    s32 v;
} Fx0229F820;

extern Pos0229F820 g_022A4880;
extern s16 g_02100B08[];    /* sine */
extern s16 g_02100D08[];    /* cosine */

void sub_0207d260(s32 spr, u16 priority);
void sub_0207c37c(s32 spr, s16 x, s16 y);
void sub_0207c414(s32 spr, Fx0229F820 scaleX, Fx0229F820 scaleY);

/* Four ring sprites around the point; the same code as ov11 0x022A67C4. */
void func_ov07_0229F820(Ring0229F820 *ring)
{
    s16 a;
    s16 c;
    s16 x;
    s16 y;
    Fx0229F820 sx1;
    Fx0229F820 sy1;
    Fx0229F820 sy4;
    Fx0229F820 sy3;
    Fx0229F820 sy2;
    Fx0229F820 sx4;
    Fx0229F820 sx3;
    Fx0229F820 sx2;

    sub_0207d260(ring->sprites[0], 1);
    a = 0xe0 - ring->angle;
    if (a < 0) a += 0x100;
    a %= 256;
    x = (g_02100B08[a] * 0x58) / 256;
    y = (g_02100D08[a] * 0x58) / 256;
    x += g_022A4880.x + 100;
    y += g_022A4880.y + 100;
    sub_0207c37c(ring->sprites[0], x, y);
    c = 0x100 - ring->angle;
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

    sub_0207d260(ring->sprites[1], 1);
    a -= 0x40;
    if (a < 0) a += 0x100;
    a %= 256;
    x = (g_02100B08[a] * 0x58) / 256;
    y = (g_02100D08[a] * 0x58) / 256;
    x += g_022A4880.x + 100;
    y += g_022A4880.y + 100;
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

    sub_0207d260(ring->sprites[2], 1);
    a -= 0x40;
    if (a < 0) a += 0x100;
    a %= 256;
    x = (g_02100B08[a] * 0x58) / 256;
    y = (g_02100D08[a] * 0x58) / 256;
    x += g_022A4880.x + 100;
    y += g_022A4880.y + 100;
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

    sub_0207d260(ring->sprites[3], 1);
    a -= 0x40;
    if (a < 0) a += 0x100;
    a %= 256;
    x = (g_02100B08[a] * 0x58) / 256;
    y = (g_02100D08[a] * 0x58) / 256;
    x += g_022A4880.x + 100;
    y += g_022A4880.y + 100;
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
