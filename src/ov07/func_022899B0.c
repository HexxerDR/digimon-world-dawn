#include "types.h"
#include "ov07_u.h"

void func_020074A4(s32, s32, s32);
void func_020014F8(void);
void func_020014E4(void);
void func_020014C0(void);
void func_0200149C(void);

void func_ov07_022899B0(void)
{
    func_020074A4(0, 0x6000000, 0x80000);
    func_020074A4(0, 0x6400000, 0x40000);
    func_020074A4(0, 0x7000000, 0x400);
    func_020014F8();
    func_020014E4();
    func_020014C0();
    func_0200149C();
    *(volatile u16 *)0x4000050 = 0;
}
