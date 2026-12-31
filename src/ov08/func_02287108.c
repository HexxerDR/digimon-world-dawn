#include "types.h"
#include "ov08_x.h"

void func_0202EB88(s32);
void func_02049D94(s32, s32, s32, s32);
void func_02049E24(s32, s32, s32, s32);
void func_0204B62C(s32, s16, s16);
void func_0204B64C(s32, s16, s16);
u8 func_0204EF08(s32, s32, s8);
u8 func_0204EDBC(s32, s32, s8);
void func_0204E848(s32, s32);
void func_0204E82C(s32, s32);

void func_ov08_02287108(u8 *p)
{
    switch (p[0xD6]) {
    case 0:
        func_0202EB88(0xD);
        func_02049D94(0, 1, 2, 3);
        func_02049E24(0, 1, 2, 3);
        g_02296D70.flags1 = 0;
        func_0204B62C(0, 0, 0);
        func_0204B62C(1, 0, 0);
        func_0204B62C(2, 0, 0);
        func_0204B62C(3, 0, 0);
        func_0204B64C(0, 0, 0);
        func_0204B64C(1, 0, 0);
        func_0204B64C(2, 0, 0);
        func_0204B64C(3, 0, 0);
        p[0x94] = func_0204EF08(2, -1, 0);
        p[0x97] = func_0204EF08(5, -1, 0);
        p[0x98] = func_0204EF08(1, -1, 0);
        p[0x95] = func_0204EF08(0, -1, 1);
        p[0x96] = func_0204EF08(4, -1, 2);
        p[0x99] = func_0204EDBC(2, -1, 0);
        p[0x9C] = func_0204EDBC(5, -1, 0);
        p[0x9D] = func_0204EDBC(1, -1, 0);
        p[0x9A] = func_0204EDBC(0, -1, 1);
        p[0x9B] = func_0204EDBC(4, -1, 2);
        func_0204E848(0, 1);
        func_0204E82C(0, 1);
        p[0xD5] = 0;
        p[0xD4] = 0;
        p[0xD3] = 0;
        p[0xD2] = 0;
        p[0xD9] = 0;
        p[0xD8] = 0;
        p[0xD7] = 0;
        p[0xD6] = 1;
        p[0xE3] = 0;
        break;
    case 1:
        p[0xD8] = 1;
        p[0xD6] = 0;
        break;
    }
}
