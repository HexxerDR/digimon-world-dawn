#include "types.h"

s32 sub_02081d00(s32);
s32 sub_020c7b20(s32, s32);
void sub_020807cc(void);
void sub_020c6d28(s32, void *);
extern s32 g_arm9_0218EA0C[];

s32 func_arm9_02081FB8(s32 a, s32 b) {
    s32 x = sub_02081d00(b);
    if (x != 0) {
        if (sub_020c7b20(x, a) != 0) {
            return x;
        }
        if (x != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], (void *)x);
    }
    return 0;
}
