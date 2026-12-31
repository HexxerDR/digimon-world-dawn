#include "types.h"

extern u8 data_021F6344[];
extern s16 g_arm9_020EE560[];

s32 sub_0200880c(void);
u8 *sub_020c69a4(u8 *, u8 *);
s32 sub_02008094(s32);
void sub_020c2c64(u8 *);
void sub_020c68ec(u8 *);
s32 sub_020c6904(u8 *);
void sub_02007d40(s32, s32);
s32 sub_020c68d4(u8 *);
void sub_020c2d70(u8 *);
void sub_02007d84(s32);

void func_arm9_020C30DC(void)
{
    s32 mask;
    u8 *sl;
    u8 *fp;
    s32 sb;
    s32 r8;
    s32 r7;
    s32 v;

    mask = sub_0200880c();
    sl = sub_020c69a4(data_021F6344, 0);
    if (sl == 0) {
        return;
    }
    do {
        fp = sub_020c69a4(data_021F6344, sl);
        if (sl[0x2d] == 0) {
            if (sub_02008094(*(s32 *)(sl + 0x30)) != 0) {
                sl[0x2d] = 1;
            }
        }
        if (sl[0x2d] != 0 && (mask & (1 << sl[0x3c])) == 0) {
            sub_020c2c64(sl);
        } else {
            sub_020c68ec(sl + 0x1c);
            sb = g_arm9_020EE560[sl[0x41]];
            r8 = g_arm9_020EE560[sl[0x40]];
            r7 = g_arm9_020EE560[(*(u8 **)(sl + 4))[0x20]];
            v = sub_020c6904(sl + 0x1c);
            r7 = g_arm9_020EE560[v >> 8] + (r7 + (r8 + sb));
            if (r7 < -723) {
                r7 = -723;
            } else if (r7 > 0) {
                r7 = 0;
            }
            if (r7 != *(s16 *)(sl + 0x3e)) {
                sub_02007d40(sl[0x3c], r7);
                *(s16 *)(sl + 0x3e) = (s16)r7;
            }
            if (sl[0x2c] == 2 && sub_020c68d4(sl + 0x1c) != 0) {
                sub_020c2d70(sl);
            }
            if (sl[0x2f] != 0) {
                sub_02007d84(sl[0x3c]);
                sl[0x2f] = 0;
            }
        }
        sl = fp;
    } while (fp != 0);
}
