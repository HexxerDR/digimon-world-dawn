#include "types.h"
#include "ov00_t.h"

extern u8 D_0213AC20[];
extern u8 D_0218A504[];
extern void func_0201A0E8(void *, void *, u32);
extern void func_ov00_02204AC8(void);

void func_ov00_022036C8(void)
{
    func_0201A0E8((void *)((u32)D_0213AC20 + 0x2530), D_0218A504, 0x64);
    func_ov00_02204AC8();
}
