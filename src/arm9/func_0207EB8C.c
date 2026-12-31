#include "types.h"

extern u32 func_arm9_02082478(void);
extern s32 g_arm9_0218A490[];

u32 func_arm9_0207EB8C(s32 a)
{
    s32 i;
    if (a == -1) {
        return 0;
    }
    i = 0;
    do {
        if (a == g_arm9_0218A490[i]) {
            return func_arm9_02082478();
        }
        i = i + 1;
    } while (i < 4);
    return 0;
}
