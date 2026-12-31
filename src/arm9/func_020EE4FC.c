#include "types.h"

extern u16 g_arm9_0214C324;

void func_arm9_0200D5A4(s32);
void func_arm9_0204BF60(void);
void func_arm9_02080A80(void);
void func_arm9_02080A9C(s32);
void func_arm9_02081110(void);
void func_arm9_0208112C(s32);

void func_arm9_020EE4FC(void)
{
    func_arm9_0200D5A4(1);
    func_arm9_0204BF60();
    func_arm9_02080A80();
    func_arm9_02080A9C(0);
    func_arm9_02081110();
    func_arm9_0208112C(0);
    g_arm9_0214C324 = g_arm9_0214C324 & ~8;
}
