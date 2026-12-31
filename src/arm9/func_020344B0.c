#include "types.h"
#include "arm9_j.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} ArmEntry16;

extern ArmEntry16 g_arm9_021397C4[];

ArmEntry16 *func_arm9_020344B0(s32 i)
{
    ArmEntry16 *e;
    if (i < 0 || i >= 8) {
        return NULL;
    }
    e = &g_arm9_021397C4[i];
    if (e->b == 0) {
        e = NULL;
    }
    return e;
}
