#include "types.h"
#include "nitro_hwreg.h"
extern void func_arm9_02049ACC(void);
extern void sub_02049A70(void);
extern void sub_0202a610(s32);
extern void sub_020dbf34(s32, s32);
extern void sub_020dc018(s32, s32);
extern void sub_02003a04(s32);
extern void sub_02000f44(s32);
extern void sub_02006b70(s32, u16);
extern void sub_02049a58(void);
extern void sub_02049a88(void);
void func_arm9_0207D7B4(void)
{
    u16 ime;
    func_arm9_02049ACC();
    sub_02049A70();
    sub_0202a610(5);
    sub_020dbf34(2, 4);
    sub_020dc018(6, 0);
    sub_020dbf34(0, 0);
    sub_02003a04(1);
    sub_02000f44(1);
    ime = reg_OS_IME;
    reg_OS_IME = 1;
    sub_02006b70(1, ime);
    sub_02049a58();
    sub_02049a88();
}
