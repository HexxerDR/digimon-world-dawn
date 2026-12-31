#include "types.h"
#include "ov00_t.h"

extern s32 D_02213D84[];
extern u8 D_02217344[];
extern u8 D_022141B4[];
extern u8 D_0221734C[];
extern u8 D_02217374[];
extern u8 D_02217394[];
extern void sub_0207df58(void *, void *, s32);
extern void sub_0207dd30(void *, void *);
extern void sub_0201a154(void *, s32, s32);

void func_ov00_02203FB0(s32 i)
{
    u8 buf[0x40];
    s32 v;
    *(s32 *)(D_02217344 + 8) = 0;
    v = D_02213D84[i];
    if (v != 0) {
        sub_0207df58(buf, D_022141B4, v);
        sub_0207dd30(D_0221734C, buf);
    }
    sub_0201a154(D_02217374, 0xff, 0x20);
    sub_0201a154(D_02217394, 0xff, 0x140);
    D_02217344[1] = 0;
}
