#include "types.h"

extern u8 data_02139FC8[];
extern s32 func_arm9_0202EAFC(s32);
extern void func_arm9_0202BD68(s32, u8 *);

void func_arm9_0202EA98(s32 id)
{
    if (((id >= 0xcb2 && id <= 0xcb2 + 0x14) || (id >= 0xcc7 && id <= 0xcc7 + 0x14))
        && func_arm9_0202EAFC(id + 0x3f) != 0) {
        return;
    }
    func_arm9_0202BD68(id, data_02139FC8);
}
