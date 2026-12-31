#include "types.h"
#include "ov00_t.h"

extern u8 D_0213AC20[];
extern u8 D_02217394[];
extern void func_0201A0E8(void *, void *, u32);

void func_ov00_02204AC8(void)
{
    func_0201A0E8((void *)((u32)D_0213AC20 + 0x2594), D_02217394, 0x140);
}
