#include "types.h"

u32 *func_0224A620(s32 a, s32 b);
void func_0224A9D0(s32 a, s32 b, s32 c);
void func_0224A358(s32 a, s32 b, s32 c);
void func_0222F71C(s32 a);
void func_0224CC54(s32 a, s32 b);
extern u8 *data_022539E8;
extern u8 data_0224F79C[];
extern u8 data_0224F7AC[];
extern u8 data_0224F794[];

void func_ov03_0222F2D0(s32 a0)
{
    s32 sl;
    s32 sb;
    s32 r8;
    u8 *t;
    s32 neg;

    neg = -1;
    *(u16 *)(data_022539E8 + 0x14) = *(u16 *)(data_022539E8 + 0x14) + 1;
    if (*(u16 *)(data_022539E8 + 0x14) < 0x10) {
        return;
    }
    sl = data_0224F79C[data_022539E8[0x17]];
    sb = 0;
    if (sl > 0) {
        s32 r7;
        s32 fp;
        s32 r6;
        s32 r5;

        r7 = sb;
        fp = sb;
        r6 = -1;
        r5 = 1;
        do {
            t = data_0224F7AC + data_022539E8[0x17] * 2;
            r8 = t[sb];
            func_0224A9D0(fp, r8, (s32)func_0224A620(((s32 *)data_022539E8)[sb], r7));
            func_0224A358(((s32 *)data_022539E8)[sb], r6, r5);
            sb++;
        } while (sb < sl);
    }
    func_0222F71C(*(u16 *)(data_0224F794 + 2));
    *(u16 *)(data_022539E8 + 0x14) = 0;
    *(s8 *)(data_022539E8 + 0x16) = neg;
    if (*(u32 *)(data_022539E8 + 0x10) == 0) {
        return;
    }
    *(u32 *)(data_022539E8 + 0x10) = 0;
    func_0224CC54(0, a0);
}
