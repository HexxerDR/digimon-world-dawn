#include "types.h"
#include "ov07_u.h"

extern s32 g_022A4960[8];
void func_0204F4A4(s32);
void func_0205FC44(s32);
void func_0207AC54(s32);

void func_ov07_022A1598(u8 *p)
{
    s32 i;
    func_0204F4A4(2);
    func_0205FC44(*(s32 *)(p + 0x2c));
    for (i = 0; i < 8; i++) {
        func_0207AC54(g_022A4960[i]);
        g_022A4960[i] = -1;
    }
    *(s32 *)(p + 0x2c) = -1;
}
