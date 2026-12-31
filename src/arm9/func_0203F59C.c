#include "types.h"
#include "arm9_ca.h"

extern void sub_02061d5c(s32);
extern void func_022037A4(void);
extern void sub_02034038(void);
extern u32 g_arm9_02176A10[];
extern s32 g_arm9_0214B148[];

void func_arm9_0203F59C(void)
{
    s32 i;
    u32 *p;
    i = 0;
    p = g_arm9_02176A10;
    do {
        if ((p[9] & 0x100000) != 0 && g_arm9_0214B148[i] == 0) {
            sub_02061d5c(i);
        }
        i++;
        p += 0x4c;
    } while (i < 0x30);
    func_022037A4();
    func_arm9_0202EA98(0xc21);
    sub_02034038();
}
