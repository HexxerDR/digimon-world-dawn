#include "types.h"

extern u8 *sub_02082478(void);
extern void func_arm9_0203D524(void);
extern void sub_0204f99c(s32 a);
extern void sub_0204f25c(s32);
extern void sub_0204f384(s32);
extern void sub_0203ebc4(u8);
extern void sub_020823e8(s32);
extern s32 g_arm9_021FA88C[];

void func_arm9_020E01C8(void)
{
    u8 *p;
    u8 c;
    if (g_arm9_021FA88C[1] == 0) return;
    p = sub_02082478();
    func_arm9_0203D524();
    sub_0204f99c(p[0x24]);
    sub_0204f99c(p[0x25]);
    sub_0204f25c(2);
    sub_0204f384(((s8 *)p)[0x22]);
    c = p[0x23];
    if (c != 0xff) sub_0203ebc4(c);
    sub_020823e8(g_arm9_021FA88C[1]);
    g_arm9_021FA88C[1] = 0;
}
