#include "types.h"

extern u8 data_02251538[];
extern s32 data_02251530[];
extern u8 data_0225154C[];
extern void func_ov03_02228004(u8 *dst, s32 val, s32 extra);

// Thumb; clears two buffers, sets a flag word, and fills the record at 0x0225154C from the struct at p.
void func_ov03_02229744(u8 *p)
{
    func_ov03_02228004(data_02251538, 0, 8);
    data_02251530[0] = 1;
    func_ov03_02228004(data_0225154C, 0, 0x1c);
    *(s32 *)(data_0225154C + 0) = (s32)(p + 6);
    *(s32 *)(data_0225154C + 4) = *(u16 *)(p + 4);
    *(s32 *)(data_0225154C + 8) = *(u16 *)p & 0xf;
    data_0225154C[0x19] = p[2];
    *(s32 *)(data_0225154C + 0xc) = 0;
    *(s32 *)(data_0225154C + 0x10) = 0xc0a80b01;
    data_0225154C[0x18] = 0;
}
