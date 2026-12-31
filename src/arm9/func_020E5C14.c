#include "types.h"
#include "arm9_cb.h"

void func_arm9_020E5C14(void)
{
    s32 i = 0;

    do {
        if (func_arm9_0202EAFC(i + 0xf3f) == 0) {
            func_arm9_0202EA98(i + 0xe74);
        } else {
            func_arm9_0202EA00(i + 0xe74);
        }
        i++;
    } while (i < 0xc9);
}
