#include "types.h"
#include "ov00_t.h"

extern void func_ov00_021FF908(s32, u16);
extern void func_ov00_021FFAC0(s32);
extern void func_ov00_021FFB4C(s32, u16);

void func_ov00_021FEED8(s32 a, s32 b)
{
    s32 t = b + 0x30;
    func_ov00_021FF908(a, t);
    func_ov00_021FFAC0(a);
    func_ov00_021FFB4C(a, t);
}
