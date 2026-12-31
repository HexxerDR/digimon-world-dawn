#include "types.h"
#include "arm9_j.h"

extern s32 g_arm9_02134BE0[];

u8 *func_arm9_02082478(void);

void func_arm9_02034038(void) {
    if (g_arm9_02134BE0[3] == 0) {
        return;
    }
    {
        u8 *p = func_arm9_02082478();
        *(u16 *)(p + 0x1C) = 500;
    }
}
