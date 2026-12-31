#include "types.h"
#include "arm9_cb.h"

void func_arm9_020E5C54(void)
{
    s32 i;
    for (i = 0xe74; i < 0xe74 + 0x94; i++) {
        if (func_arm9_0202EAFC(i) == 0) {
            func_arm9_0202EA98(i + 0xcb);
        }
    }
    for (i = 0xf08; i < 0xf08 + 0x35; i++) {
        if (func_arm9_0202EAFC(i) != 0) {
            func_arm9_0202EA00(i + 0xcb);
        }
    }
}
