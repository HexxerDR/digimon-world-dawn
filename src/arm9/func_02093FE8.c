#include "types.h"

extern u8 *g_arm9_021F5004;
extern u8 *data_021F4FF4;
extern u8 *data_021F4FF8;
extern u8 *data_021F4FFC;
extern u8 *data_021F5000;

u8 *sub_02093d70(s32, s32);
void sub_02007478(s32, void *, s32);
void sub_02093c18(void);
void sub_020a9a50(void);
s32 sub_020848fc(u8 *, s32);

typedef struct {
    u8 pad[0xd0a];
    u8 d0a;
    u8 d0b_lo : 2;
    u8 d0b_hi : 6;
    u8 d0c_a : 4;
    u8 d0c_b : 2;
    u8 d0c_c : 2;
} A02093FE8;

s32 func_arm9_02093FE8(u8 *self)
{
    u8 *p;
    u8 t;
    A02093FE8 *a;
    u32 *b;
    s32 r;

    p = (u8 *)((u32 (*)(s32, s32))(*(u32 *)self))(1, 0x18);
    g_arm9_021F5004 = p;
    sub_02007478(0, p, 0x18);
    p = g_arm9_021F5004;
    *(u32 *)p = *(u32 *)self;
    *(u32 *)(p + 4) = *(u32 *)(self + 4);
    p[9] = 1;
    p[0x16] = 1;
    p[8] = 1;
    data_021F4FF4 = sub_02093d70(0x10, 0xd18);
    data_021F4FF8 = sub_02093d70(2, 0x2300);
    data_021F4FFC = sub_02093d70(4, 0x58);
    data_021F5000 = sub_02093d70(8, 0xc);
    sub_02007478(0, data_021F4FF4, 0xd18);
    sub_02007478(0, data_021F4FF8, 0x2300);
    sub_02007478(0, data_021F4FFC, 0x58);
    sub_02007478(0, data_021F5000, 0xc);
    a = (A02093FE8 *)data_021F4FF4;
    a->d0a = self[8];
    a->d0b_lo = self[9];
    b = (u32 *)data_021F5000;
    b[0] = *(u32 *)self;
    b[1] = *(u32 *)(self + 4);
    b[2] = 0;
    a->d0c_a = self[0xa];
    a->d0c_b = self[0xb];
    sub_020a9a50();
    r = sub_020848fc(data_021F4FF8, 0x2300);
    if (r == 1 || r >= 4) {
        sub_02093c18();
        return 0;
    }
    return 1;
}
