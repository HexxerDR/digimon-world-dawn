#include "types.h"
typedef struct E5F5A0 { u32 a; u16 b; u16 c; } E5F5A0;
extern E5F5A0 data_02139CF8[];
s16 func_arm9_0205F5A0(void)
{
    s32 i = 0, n = 0; E5F5A0 *t = data_02139CF8;
    for (; i < 0x39; i++) { if (t[i].b != 0xffff && t[i].a != 0) n++; }
    return n;
}
