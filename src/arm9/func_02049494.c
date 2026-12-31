#include "types.h"

extern s32 func_arm9_02049800(s32);
extern s32 func_arm9_02049880(s32);
extern u8 g_arm9_0214AFF8[];

void func_arm9_02049494(void *p)
{
    s16 keys[0x40];
    s32 vals[0x40];
    s32 key;
    s32 def;
    s32 i;
    s32 n;

    n = func_arm9_02049800((s32)p);
    key = func_arm9_02049800((s32)p);
    def = func_arm9_02049880((s32)p);

    for (i = 0; i < n; i++) {
        keys[i] = func_arm9_02049800((s32)p);
        vals[i] = func_arm9_02049880((s32)p);
    }
    for (i = 0; i < n; i++) {
        if (key == keys[i]) {
            def = vals[i];
            break;
        }
    }
    *(s32 *)((u8 *)p + 0x18) = def + *(s32 *)(g_arm9_0214AFF8 + 0x1c);
}

