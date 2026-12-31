#include "types.h"

extern u8 *sub_0208245c(void);
extern void sub_0203ebc4(u8);
extern void func_arm9_020823D8(u8 *);
extern void func_arm9_0202EA98(s32);
extern s32 g_arm9_021699F0;

void func_arm9_02042EB0(void)
{
    u8 *p = sub_0208245c();
    if (g_arm9_021699F0 != 0) {
        return;
    }
    sub_0203ebc4(*(s16 *)(p + 0x24));
    func_arm9_020823D8(p);
    func_arm9_0202EA98(0xc29);
    func_arm9_0202EA98(0xc28);
    func_arm9_0202EA98(0xc26);
    func_arm9_0202EA98(0xc2a);
}
