#include "types.h"

extern u8 *func_arm9_02082478(s32);
extern void sub_02036de8(void);
extern void sub_0204b934(u8, u16);
extern void sub_0204b99c(u8, u16);
extern void sub_0204d030(s32);
extern void sub_0204d044(s32);
extern void sub_02061c68(void);
extern void sub_02061c88(void);
extern void sub_020604e8(void);
extern void sub_02060524(void);
extern void func_arm9_020823D8(u8 *);
extern void sub_020537b4(s32);
extern s32 g_arm9_0213D900[];

void func_arm9_02035E64(void)
{
    u8 *p = func_arm9_02082478(g_arm9_0213D900[0]);
    sub_02036de8();
    sub_0204b934(3, *(u16 *)(p + 0x22));
    sub_0204b99c(3, *(u16 *)(p + 0x24));
    sub_0204d030(*(s8 *)(p + 0x20));
    sub_0204d044(*(s8 *)(p + 0x21));
    sub_02061c68();
    sub_02061c88();
    sub_020604e8();
    sub_02060524();
    func_arm9_020823D8(p);
    g_arm9_0213D900[0] = 0;
    sub_020537b4(0xf);
}
