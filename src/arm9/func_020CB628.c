#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s16 a;
    s16 b;
    u8 pad[20];
} E020CB628;

typedef struct {
    s16 x;
    u8 pad[0x5a];
    u8 en[0x15];
} O020CB628;

typedef struct {
    s16 x;
    s16 y;
} Pos020CB628;

extern E020CB628 g_arm9_0211BE44[] __attribute__((aligned(4)));

s32 func_arm9_020CB628(O020CB628 *o, s32 x, s32 y)
{
    Pos020CB628 pt;
    s32 i;
    for (i = 0; i < 0x15; i++) {
        if (o->en[i] == 0) {
            continue;
        }
        pt.y = g_arm9_0211BE44[i].b << 3;
        pt.x = o->x + g_arm9_0211BE44[i].a * 8;
        if ((pt.x - x) * (pt.x - x) + (pt.y - y) * (pt.y - y) < 100) {
            return (s16)i;
        }
    }
    return -1;
}

