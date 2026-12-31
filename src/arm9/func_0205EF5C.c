#include "types.h"
#include "arm9_cb.h"

s32 sub_0205f06c(u32);

u8 func_arm9_0205EF5C(u32 id)
{
    if (id < 0x56) {
        return 1;
    }
    if (id >= 0x56 && id < 0x8f) {
        return sub_0205f2cc(id) != -1;
    }
    if (id >= 0x8f && id < 0x121) {
        return sub_0205f06c(id) != 0;
    }
    if (id >= 0x121 && id < 0x1a4) {
        return sub_0205f4f4(id) != -1;
    }
    return 0;
}
