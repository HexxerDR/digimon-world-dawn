#include "types.h"

extern u8 g_arm9_0214C480[];
extern s32 func_arm9_0204CFA0(s32 a, u8 *b);

void func_arm9_0204CF8C(s32 a) {
    func_arm9_0204CFA0(a, g_arm9_0214C480);
}
