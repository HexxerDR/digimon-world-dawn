#include "types.h"
#include "arm9_ca.h"

extern void sub_02004934(u8 *, u8 *, u32);
extern void sub_0207df58(u8 *, u8 *, s32);
extern s32 sub_0207dcd0(u8 *, u8 *);
extern void sub_02006fdc(void);
extern u8 data_0211DA40[];
extern u8 data_0211DA44[];
extern s32 data_02135424[];

u8 *func_arm9_02032DB8(s32 v)
{
    u8 b[0xc];
    u8 a[0x18];
    s32 idx = v / 8;
    s32 r = v % 8;

    if (idx != ((u16 *)g_arm9_02134BE0)[1]) {
        sub_02004934(b, data_0211DA40, idx);
        sub_0207df58(a, data_0211DA44, (s32)b);
        if (sub_0207dcd0(a, (u8 *)data_02135424) == 0) {
            sub_02006fdc();
        }
        ((u16 *)g_arm9_02134BE0)[1] = idx;
    }
    return (u8 *)data_02135424 + data_02135424[r];
}




