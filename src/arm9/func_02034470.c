#include "types.h"
#include "arm9_j.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    u8 d;
} ArmEntry16;

extern ArmEntry16 g_arm9_021397C4[];

void func_arm9_02034470(s32 a, s32 b, s32 c, u8 d)
{
    ArmEntry16 *base;
    s32 i;
    base = g_arm9_021397C4;
    for (i = 0; i < 8; i++) {
        if (base[i].b == 0) {
            base[i].a = a;
            base[i].b = b;
            base[i].c = c;
            base[i].d = d;
            return;
        }
    }
}
