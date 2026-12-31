#include "types.h"
#include "ov07_u.h"

void func_020824B8(s32);
s32 func_0202B868(void);
u32 func_02080ABC(void);
void func_021FD994(s32, s32, s32, s32);
s32 func_021FED14(s32, s32);

void func_ov07_022A2A40(s32 a, s32 b, s32 c, s32 d)
{
    func_020824B8(c);
    if (func_0202B868() != 0 || (func_02080ABC() & 0x800) != 0) {
        func_021FD994(0, 1, 1, 0);
    }
    if (func_021FED14(0, 0) == 0) {
        return;
    }
    func_021FD994(0, 0, -1, 0);
}
