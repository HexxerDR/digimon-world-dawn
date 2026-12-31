#include "types.h"
#include "ov11_y.h"

extern u8 *g_022A91C0;
extern s32 g_022A4EE0;

void sub_02081cc4(void);
void sub_02081cdc(void);
void sub_0204c19c(void);
void sub_0204c1b4(void);
void sub_0202de40(void);
void sub_0202de5c(void);
void sub_0202eb88(s32);
void sub_022a8db0(u16 *);
void func_021FC63C(s32, s32);
void sub_022a6ce8(u8 *);
void sub_0204e82c(s32, s32);
void sub_0204e848(s32, s32);
void sub_022a73e8(void);
void sub_022a73a8(void);

void func_ov11_022A5218(void)
{
    u8 *o;

    sub_02081cc4();
    sub_02081cdc();
    sub_0204c19c();
    sub_0204c1b4();
    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(8);
    o = g_022A91C0;
    *(s32 *)(o + 0x10) = (s32)&g_022A4EE0;
    sub_022a8db0((u16 *)(*(s32 *)(o + 0x28) + 0x13fc));
    func_021FC63C(0x200, -1);
    func_021FC63C(-1, 0x200);
    *(s32 *)(o + 0x20) = -1;
    *(s32 *)(*(s32 *)(o + 0x28) + 0x7c) = *(s32 *)(o + 0x28) + 0x13fc;
    *(s16 *)(*(s32 *)(o + 0x2c) + 0xc) = 1;
    *(s32 *)(o + 0x38) = -1;
    *(s32 *)(o + 0x3c) = -1;
    *(s32 *)(o + 0x40) = -1;
    *(s32 *)(o + 0x44) = -1;
    o[0x94] = 0xff;
    o[0x95] = 0xff;
    o[0x96] = 0xff;
    o[0x97] = 0xff;
    o[0x98] = 0xff;
    o[0x9e] = 0;
    sub_022a6ce8(o);
    sub_0204e82c(2, 1);
    sub_0204e848(2, 1);
    sub_022a73e8();
    sub_022a73a8();
}
