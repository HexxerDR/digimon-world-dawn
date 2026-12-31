#include "types.h"
#include "ov00_t.h"

extern s32 D_02213D84[];
extern u8 D_02217344[];
extern u8 D_022141A8[];
extern u8 D_02217350[];
extern u8 D_02217354[];
extern u8 D_022174D4[];
extern void sub_0207df58(void *, void *, s32);
extern void sub_0207dd30(void *, void *);
extern void sub_0201a154(void *, s32, s32);

void func_ov00_02203F28(s32 i)
{
    u8 buf[0x40];
    s32 v;
    *(s32 *)(D_02217344 + 0xc) = 0;
    v = D_02213D84[i];
    if (v != 0) {
        sub_0207df58(buf, D_022141A8, v);
        sub_0207dd30(D_02217350, buf);
    }
    sub_0201a154(D_02217354, -1, 0x20);
    sub_0201a154(D_022174D4, -1, 0x140);
    D_02217344[0] = 0;
}
