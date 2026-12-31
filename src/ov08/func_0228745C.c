#include "types.h"
#include "ov08_x.h"

void func_0204CCA4(s32, s32, s32, s32, s32);
void func_0204CD00(s32, s32, s32, s32, s32);

void func_ov08_0228745C(s32 a, s32 b, s32 c)
{
    if (a == 0) {
        func_0204CCA4(0, 0x100, c, 0, b);
        func_0204CCA4(0x900, 0x100, c, 0, b);
        func_0204CCA4(0x100, 0x7FD, c, 0, b);
        func_0204CCA4(0xA00, 0x7FD, c, 0, b);
        return;
    }
    func_0204CD00(0, 0x100, c, 0, b);
    func_0204CD00(0x900, 0x100, c, 0, b);
    func_0204CD00(0x100, 0x7FD, c, 0, b);
    func_0204CD00(0xA00, 0x7FD, c, 0, b);
}
