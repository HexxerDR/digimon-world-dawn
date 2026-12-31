#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049800(void);
void func_arm9_0204BF00(void);
void func_arm9_0204BECC(void);

void func_arm9_0203EF74(void)
{
    if (func_arm9_02049800() == 0x270f) {
        func_arm9_0204BF00();
        return;
    }
    func_arm9_0204BECC();
}
