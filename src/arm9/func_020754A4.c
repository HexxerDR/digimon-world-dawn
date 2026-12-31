#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u32 a;
    u32 b;
} Ent020754A4;

typedef struct {
    u32 y : 8;
    u32 pad : 8;
    u32 x : 9;
    u32 rest : 7;
    u32 w1;
} Spr020754A4;

extern s8 g_arm9_02181004[4];
extern u16 g_arm9_02181308[0x80];
extern Spr020754A4 g_arm9_02181408[0x80];
extern void sub_0207582c(void);

void func_arm9_020754A4(Spr020754A4 *p, u16 val, s32 w, s32 h)
{
    s32 idx;
    u32 key;

    idx = g_arm9_02181004[1];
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
    g_arm9_02181308[idx] = val;
    g_arm9_02181408[idx] = *p;
    g_arm9_02181004[1]--;
    sub_0207582c();
}
