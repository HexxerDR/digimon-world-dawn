#include "types.h"
#include "ov07_u.h"

void func_020074A4(s32, s32, s32);
void func_020014F8(void);
void func_020014E4(void);
void func_020014C0(void);
void func_0200149C(void);
void sub_0200144c(void);
void sub_02001438(void);
void sub_02001410(void);
void sub_020013e8(void);

void func_ov07_0228990C(void)
{
    u16 *p;
    func_020074A4(0, 0x6000000, 0x80000);
    func_020074A4(0, 0x6400000, 0x40000);
    func_020074A4(0, 0x7000000, 0x400);
    func_020014F8();
    func_020014E4();
    func_020014C0();
    func_0200149C();
    func_020074A4(0, 0x6200000, 0x20000);
    func_020074A4(0, 0x6600000, 0x20000);
    func_020074A4(0, 0x7000400, 0x400);
    sub_0200144c();
    sub_02001438();
    sub_02001410();
    sub_020013e8();
    p = (u16 *)0x4000050;
    *p = 0;
    p[0x800] = 0;
}
