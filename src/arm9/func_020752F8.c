#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u32 a;
    u32 b;
} Ent020752F8;

typedef struct {
    u32 y : 8;
    u32 pad : 8;
    u32 x : 9;
    u32 rest : 7;
    u32 w1;
} Spr020752F8;

/* The next free sprite entries, four separate variables as in DWDS (data_021b3d74, *_OAM_AFFINE_NEXT). Defined here:
   the ROM reaches them from the one literal 0x02181004 (docs/RECIPES.md); they belong to this function's file. */
s8 g_arm9_02181006 = 0;     /* sub screen, affine sets */
s8 g_arm9_02181005 = 0;     /* sub screen, sprites */
s8 g_arm9_02181004 = 0;     /* main screen, affine sets */
s8 g_arm9_02181007 = 0;     /* main screen, sprites */
extern u16 g_arm9_02181008[0x80];
extern Spr020752F8 g_arm9_02181808[0x80];
extern void sub_0207578c(void);

void func_arm9_020752F8(Spr020752F8 *p, u16 val, s32 w, s32 h)
{
    s32 idx;
    u32 key;

    idx = g_arm9_02181007;
    if (idx < 0) {
        return;
    }
    key = *(u32 *)p & 0xc000c000;
    switch (key) {
    case 0xC0004000:
        w = 0x40;
        h = 0x20;
        break;
    case 0x00008000:
        w = 8;
        h = 0x10;
        break;
    case 0x40008000:
        w = 8;
        h = 0x20;
        break;
    case 0x80008000:
        w = 0x10;
        h = 0x20;
        break;
    case 0x00000000:
        w = 8;
        h = 8;
        break;
    case 0x00004000:
        w = 0x10;
        h = 8;
        break;
    case 0x40000000:
        w = 0x10;
        h = 0x10;
        break;
    case 0x40004000:
        w = 0x20;
        h = 8;
        break;
    case 0x80000000:
        w = 0x20;
        h = 0x20;
        break;
    case 0x80004000:
        w = 0x20;
        h = 0x10;
        break;
    case 0xC0000000:
        w = 0x40;
        h = 0x40;
        break;
    case 0xC0008000:
        w = 0x20;
        h = 0x40;
        break;
    }
    if (p->x >= 0x100 && p->x + w <= 0x200) {
        return;
    }
    if (p->y >= 0xc0 && p->y + h <= 0x100) {
        return;
    }
    g_arm9_02181008[idx] = val;
    g_arm9_02181808[idx] = *p;
    g_arm9_02181007--;
    sub_0207578c();
}
