#include "types.h"

extern u8 g_arm9_02130848[];
extern void func_arm9_02001304(u8 *p);

void func_arm9_02001280(void) {
    func_arm9_02001304(g_arm9_02130848 + 8);
}
