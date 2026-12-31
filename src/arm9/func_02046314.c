#include "types.h"
#include "arm9_j.h"

extern u32 g_arm9_0214AFF8[];
void func_arm9_0203EC50(s32 a);

void func_arm9_02046314(s32 *p) {
    if ((((u16 *)g_arm9_0214AFF8)[4] & 2) == 0) {
        return;
    }
    p[6] = p[6] - 2;
    func_arm9_0203EC50((s32)p);
}
