#include "types.h"

extern void *sub_0208245c(void);
extern void sub_0203ebc4(u8);
extern void func_arm9_020823D8(u8 *);
extern void func_arm9_0202EA98(s32);
extern void sub_020537b4(s32);
extern s32 g_arm9_021699FC;

void func_arm9_02042F18(void)
{
    u8 *p = (u8 *)sub_0208245c();
    if (g_arm9_021699FC != 0) {
        return;
    }
    sub_0203ebc4(*(s16 *)(p + 0x24));
    func_arm9_020823D8(p);
    func_arm9_0202EA98(0xc29);
    func_arm9_0202EA98(0xc28);
    func_arm9_0202EA98(0xc26);
    func_arm9_0202EA98(0xc2a);
    sub_020537b4(0x14);
}
