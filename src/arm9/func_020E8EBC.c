#include "types.h"
#include "arm9_cb.h"

extern u32 g_arm9_021357C8[];
extern void sub_02034438(void);

void func_arm9_020E8EBC(void)
{
    s32 i;
    func_arm9_0202EA98(0xbbc);
    func_arm9_0202EA98(0xbb8);
    for (i = 0; i < 3; i++) {
        func_arm9_0202EA98(i + 0xbc2);
        func_arm9_0202EA98(i + 0xbc6);
        func_arm9_0202EA98(i + 0xbca);
    }
    sub_02034438();
    g_arm9_021357C8[0x250 / 4] = 0;
}
