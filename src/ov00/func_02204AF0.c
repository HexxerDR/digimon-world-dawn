#include "types.h"
#include "ov00_t.h"

extern u8 D_0213AC20[];
extern u8 D_02217394[];
extern void func_0201A0E8(void *, void *, u32);

void func_ov00_02204AF0(void)
{
    func_0201A0E8(D_02217394, (void *)((u32)D_0213AC20 + 0x2594), 0x140);
}
