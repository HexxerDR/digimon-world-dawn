#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s32 pad[6];
    void (*f18)(void *);
} S020DBB4C;

extern u8 g_arm9_021F8DA0[];
extern u8 g_arm9_021F8380[];
extern S020DBB4C g_arm9_021F81E0;
extern u8 g_arm9_0212F7E0[];
extern s32 sub_02012b70(u8 *, s32, u8 *);

s32 func_arm9_020DBB4C(s32 a)
{
    s32 r = sub_02012b70(g_arm9_021F8DA0, a, g_arm9_021F8380);
    if (r == 7) return 1;
    if (r == 5) {
        if (g_arm9_021F81E0.f18 != 0) {
            g_arm9_021F81E0.f18(g_arm9_0212F7E0);
        }
        sub_020da2f8(r);
        return 0;
    }
    if (r == 0) return 1;
    sub_020da2f8(r);
    return 0;
}
