#include "types.h"

void func_0208A848(void);
void func_02004ED4(u8 *p);
void func_02004F3C(u8 *p);
void func_0208ABAC(s32 a);

extern u8 data_021F363C[];
extern u8 data_021F36FC[];
extern u32 data_021F34A4;
extern u32 data_021F34A8;
extern u32 data_021F34AC;

// Template: CPS_Cleanup (pokebw2 cps.c:356 and ntrtwl network.c:454 differ; follow the ROM listing)
void func_arm9_0208A7D8(void)
{
    func_0208A848();
    func_02004ED4(data_021F363C);
    func_02004F3C(data_021F36FC);
    data_021F34A4 = 0;
    func_0208ABAC(0);
    data_021F34A8 = 0;
    data_021F34AC = 0;
}
