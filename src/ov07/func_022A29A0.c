#include "types.h"
#include "ov07_u.h"

void func_022A2A40(void);
s32 func_0202A7C4(s32, s32, void (*)(void));
void func_0202B93C(s32, s32, s32, s32, s32, s32);
u8 *func_02082478(s32);

void func_ov07_022A29A0(u8 *p)
{
    u8 *q;
    *(s32 *)(p + 0x44) = func_0202A7C4(0x34, 0, func_022A2A40);
    func_0202B93C(0x20, 8, 0x52, 0x80, 0, *(s32 *)(p + 0x44));
    q = func_02082478(*(s32 *)(p + 0x44));
    *(s16 *)(q + 0x50) = 0;
    *(s16 *)(q + 0x5e) = 0;
}
