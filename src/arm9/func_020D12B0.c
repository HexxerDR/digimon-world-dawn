#include "types.h"
#include "arm9_ha.h"

void func_02203E20(void);
void func_02203E60(void);

void func_arm9_020D12B0(s32 p)
{
    if (p != 0) {
        func_02203E20();
        return;
    }
    func_02203E60();
}
