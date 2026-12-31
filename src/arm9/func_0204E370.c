#include "types.h"

extern s32 g_arm9_021699E4;
extern u8 *func_arm9_02082478(s32);
extern void func_021FD070(s32);
extern void func_021FD194(void);
extern void func_arm9_02069FC8(s32);
extern void func_arm9_02069DC8(s32);
extern void sub_02067c30(void);
extern void sub_0204d430(s32);
extern void sub_0204d444(s32);
extern void sub_0204b934(u8, u16);
extern void sub_0204b99c(u8, u16);
extern void sub_0204f99c(s32);
extern void sub_0204F4A4(u32);
extern void func_arm9_0204F208(s32);
extern void sub_0204f25c(s32);
extern void func_arm9_020823D8(u8 *);

void func_arm9_0204E370(void)
{
    u8 *p = func_arm9_02082478(g_arm9_021699E4);

    func_021FD070(0);
    func_021FD194();
    func_arm9_02069FC8(0);
    func_arm9_02069DC8(0);
    sub_02067c30();
    sub_0204d430(*(s8 *)(p + 0x31));
    sub_0204d444(*(s8 *)(p + 0x32));
    sub_0204b934(3, *(u16 *)(p + 0x28));
    sub_0204b99c(3, *(u16 *)(p + 0x2a));
    sub_0204f99c(p[0x2c]);
    sub_0204f99c(p[0x2d]);
    sub_0204f99c(p[0x2e]);
    sub_0204f99c(p[0x2f]);
    sub_0204f99c(p[0x30]);
    sub_0204F4A4(*(s8 *)(p + 0x24));
    sub_0204F4A4(*(s8 *)(p + 0x25));
    sub_0204F4A4(*(s8 *)(p + 0x26));
    func_arm9_0204F208(1);
    func_arm9_0204F208(2);
    func_arm9_0204F208(5);
    sub_0204f25c(1);
    sub_0204f25c(2);
    sub_0204f25c(5);
    func_arm9_020823D8(p);
    g_arm9_021699E4 = 0;
}
