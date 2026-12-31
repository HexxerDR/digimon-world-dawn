#include "types.h"

extern u8 data_0212B294[];
extern u8 data_0212B22C[];
extern s32 data_021F5B8C[];
extern u8 data_0212B2A4[];
extern u8 data_0212B274[];

void sub_02019ad4(void *, void *, s32, s32);
void sub_020afb14(u8 *);
s32 sub_020AD1B4(s32);
void sub_0201db78(void *, s32);
void sub_020ae8c0(u8 *, u32);
s32 sub_020b1c18(void);
void sub_0201c6d0(void);
void sub_020b1c08(void);

void func_arm9_020AF8C8(u8 *self, s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 p7)
{
    if (self == 0) {
        sub_02019ad4(data_0212B294, data_0212B22C, 0, 0x11c);
    }
    if (p5 == 0) {
        if (data_021F5B8C[0] != 1) {
            return;
        }
    }
    *(s32 *)self = 1;
    sub_020afb14(self);
    sub_020AD1B4((s32)self);
    sub_0201db78(self + 0xc, p1);
    sub_0201db78(self + 0x30, p2);
    sub_0201db78(self + 0x54, p3);
    *(s32 *)(self + 0x488) = p6;
    *(s32 *)(self + 0x48c) = 0;
    if (p6 == 0) {
        sub_02019ad4(data_0212B2A4, data_0212B22C, 0, 0x132);
    }
    *(s32 *)(self + 0x494) = p7;
    *(u32 *)(self + 0x498) = (u32)data_0212B274;
    *(s32 *)(self + 0x4a0) = 0;
    *(s32 *)(self + 0x4b0) = -1;
    *(s32 *)(self + 0x7c) = 0;
    *(s32 *)(self + 0x80) = 0;
    *(s32 *)(self + 8) = 0;
    *(s32 *)(self + 0x484) = -1;
    *(s32 *)(self + 0x480) = 0;
    *(s32 *)(self + 0x4a4) = 0;
    *(s32 *)(self + 0x4b8) = p4;
    sub_020ae8c0(self, (u32)data_0212B274);
    *(s32 *)(self + 0x5cc) = 0;
    sub_020b1c18();
    sub_0201c6d0();
    sub_020b1c08();
}
