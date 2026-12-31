#include "types.h"
#include "ov00_t.h"

extern struct { u8 pad[0x58]; u16 w; } D_0213ABC8;
extern void sub_022036f4(void);
extern s32 sub_0203e5b4(u16);
extern void sub_0203e5c8(s32, s32);

void func_ov00_02203778(s32 a)
{
    sub_022036f4();
    sub_0203e5c8(a, sub_0203e5b4(D_0213ABC8.w));
}
