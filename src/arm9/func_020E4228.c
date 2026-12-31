#include "types.h"
extern u8 *sub_0208245c(void);
extern void sub_020807cc(void);
extern void sub_020c6d28(s32, void *);
extern void sub_020d9a9c(void (*)(void));
extern void func_arm9_020D8ECC(void);
extern void sub_0204f25c(s32);
extern void sub_0202de40(void);
extern void sub_0202de5c(void);
extern s32 g_arm9_0218EA0C[];
extern s32 g_arm9_021FA8C4;
void func_arm9_020E4228(void)
{
    u8 *o = sub_0208245c();
    void *p = *(void **)(o + 0x24);
    if (p != 0) {
        if (p != 0) sub_020807cc();
        sub_020c6d28(g_arm9_0218EA0C[0], p);
        *(s32 *)(o + 0x24) = 0;
    }
    sub_020d9a9c(0);
    func_arm9_020D8ECC();
    sub_0204f25c(2);
    sub_0202de40();
    sub_0202de5c();
    g_arm9_021FA8C4 = 0;
}
