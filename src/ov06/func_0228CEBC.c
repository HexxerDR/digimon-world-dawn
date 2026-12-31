#include "types.h"
#include "ov06_v.h"

typedef struct Obj0228CE64 Obj0228CE64;
extern void *sub_02082478(s32);
extern void sub_0228e680(void);
extern s32 g_02298ae8;

void func_ov06_0228CEBC(void)
{
    if (g_02298ae8 != 0) {
        sub_02082478(g_02298ae8);
        sub_0228e680();
    }
}
