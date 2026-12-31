#include "types.h"
#include "ov08_x.h"

void func_0207F990(void *);
void func_0204D430(s32);
void func_0204D444(s32);
void func_0204A8E0(u8, s32, s32, s32, s32, s32);
void func_0204A984(u8, s32, s32, s32, s32, s32);
void func_0207F158(void *, s32, s32, s32);
void func_0207F194(void *, s32, s32, s32);
s32 func_0204D1B0(s16, s16, s16, s32, s32);
s32 func_0204D180(s16, s16, s16, s32, s32);
void func_02049D94(s32, s32, s32, s32);
void func_02049E24(s32, s32, s32, s32);

void func_ov08_02286F10(u8 *p, s32 a)
{
    if (a == 0) {
        func_02049BC8(0);
        func_02049C0C(0);
        func_0207F990(p + 0x34);
        func_0207F990(p + 0x1C);
        func_0204D430(*(s32 *)(p + 0x8C));
        func_0204D444(*(s32 *)(p + 0x84));
        func_0204A8E0(2, 0, 0, 0x20, 0x18, 0);
        func_0204A8E0(3, 0, 0, 0x20, 0x18, 0);
        func_0204A984(2, 0, 0, 0x20, 0x18, 0);
        func_0204A984(3, 0, 0, 0x20, 0x18, 0);
        return;
    }
    func_02049BC8(0x1F);
    func_02049C0C(0x1F);
    func_0204A8E0(2, 0, 0, 0x20, 0x18, 0);
    func_0204A8E0(3, 0, 0, 0x20, 0x18, 0);
    func_0204A984(2, 0, 0, 0x20, 0x18, 0);
    func_0204A984(3, 0, 0, 0x20, 0x18, 0);
    func_0207F158(p + 0x1C, 0x7F, 3, 3);
    func_0207F194(p + 0x34, 0x7F, 3, 3);
    *(s32 *)(p + 0x84) = func_0204D1B0(0x32, 0xE, 3, 1, 0x2710);
    *(s32 *)(p + 0x8C) = func_0204D180(0x32, 0xE, 3, 1, 0x2710);
    func_02049D94(0, 1, 2, 3);
    func_02049E24(0, 1, 2, 3);
}
