#include "types.h"

typedef struct {
    u16 a[8];
    u32 r[8];
    u16 x[8];
    u16 y[8];
} G73B6C;

extern G73B6C g_arm9_0217EC5C;
extern s16 g_02119200[];

u32 sub_02032eac(s32);
u32 sub_02032efc(s32);
u32 *sub_02032ea0(void);
u8 *sub_02032ae4(u32);
void sub_02229304(s8, s32, s16, s16);
void sub_022292c8(s8);
void sub_022292d4(s8, s16, s16);

void func_arm9_02073B6C(u32 a, s32 x, s32 y)
{
    G73B6C *g;
    s32 posY;
    s32 posX;
    u32 id;
    u32 *tab;
    u8 *obj;
    s32 i;

    g = &g_arm9_0217EC5C;
    if (a < 3) {
        id = sub_02032eac(a);
    } else {
        id = sub_02032efc(a - 3);
    }
    if (id == 0) {
        return;
    }
    tab = sub_02032ea0();
    for (i = 0; i < 8; i++) {
        if (tab[i] == id) {
            break;
        }
    }
    if (i == 8) {
        return;
    }
    g->a[i] = a;
    posX = x + g_02119200[2 * i];
    posY = y + g_02119200[2 * i + 1];
    g->x[i] = posX;
    g->y[i] = posY;
    g->r[i] = id;
    obj = sub_02032ae4(id);
    sub_02229304((s8)a, id, (s16)*(s32 *)(obj + 0x3c), *(s16 *)(obj + 0x44));
    sub_022292c8((s8)a);
    sub_022292d4((s8)a, (s16)posX, (s16)posY);
}
