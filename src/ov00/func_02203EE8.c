#include "types.h"
#include "ov00_t.h"

extern u16 D_02217374[];
extern void func_ov00_021FEED8(u16, s32);

void func_ov00_02203EE8(s32 i, u16 v)
{
    D_02217374[i] = v;
    func_ov00_021FEED8(v, i);
    func_ov00_021FEED8(v + 1, i);
}
