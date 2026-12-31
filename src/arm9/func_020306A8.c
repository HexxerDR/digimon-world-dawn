#include "types.h"
#include "arm9_j.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} ArmEntry16;

extern ArmEntry16 g_arm9_020F8D08[];

s32 func_arm9_020306A8(s32 v)
{
    s32 i = 0;
    do {
        if (v == g_arm9_020F8D08[i].b) {
            return i;
        }
        i++;
    } while (i < 0x3a4);
    return -1;
}
