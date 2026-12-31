#include "types.h"
#include "ov07_u.h"

extern u8 g_022A4784[];
void func_0207AD14(s32);
void func_0207AC54(s32);

void func_ov07_0228FA64(s16 idx)
{
    u8 *e;
    if (*(u8 **)(g_022A4784 + 4) == NULL) {
        return;
    }
    e = *(u8 **)(*(u8 **)(g_022A4784 + 4) + 0x1c) + 0x6a4 + idx * 0xf0;
    if ((e[1] & 1) == 0) {
        return;
    }
    if (*(u16 *)(e + 0x24) & 1) {
        func_0207AD14(*(s32 *)(e + 0x18));
        return;
    }
    func_0207AC54(*(s32 *)(e + 0x18));
}
