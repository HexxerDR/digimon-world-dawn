#include "types.h"
#include "ov03_h.h"
extern u8 data_ov003_02253b88[];

void func_020124CC(void *, void *, s32);

void func_ov03_02247D24(s32 p)
{
    u8 *base = *(u8 **)data_ov003_02253b88;
    func_020124CC(base + 0x13E0, base + 0x1C00, p);
}
