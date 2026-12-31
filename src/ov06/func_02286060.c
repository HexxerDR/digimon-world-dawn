#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x28]; s32 f28; } S02082478;
extern s32 sub_020537c8(s32);
extern S02082478 *sub_02082478(void *);
extern void *g_02134bd8;

void func_ov06_02286060(s32 a)
{
    if (sub_020537c8(10) == 0) {
        return;
    }
    sub_02082478(g_02134bd8)->f28 = a;
}
