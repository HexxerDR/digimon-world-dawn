#include "types.h"

/* DWCi_GPConnectCallback (NitroDWC dwc_login.c, older version: no infos / console id part) */
extern s32 *g_arm9_021F5264;
extern u8 g_arm9_0212A8D8[];

s32 func_0209F518(s32 a, void *b, s32 c);
s32 func_0209E498(s32 err);
s32 func_0209CF18(void);
s32 func_020A7B58(s32 a);
void func_0209E594(s32 a, s32 b);
s32 func_020B2558(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void func_0209DD10(void);

void func_arm9_0209E380(s32 p0, s32 *msg)
{
    s32 (*hook)(s32, s32, s32);

    g_arm9_021F5264[12] = 0;
    if (msg[0] == 0) {
        if (g_arm9_021F5264[1] == 2) {
            if (((s32 *)g_arm9_021F5264[7])[7] == msg[1]) {
                g_arm9_021F5264[1] = 5;
                if (func_0209E498(func_0209F518(1, g_arm9_0212A8D8, 0)) != 0) {
                    return;
                }
                hook = (s32 (*)(s32, s32, s32))g_arm9_021F5264[5];
                hook(0, msg[1], g_arm9_021F5264[6]);
                if (func_0209CF18() != 0) {
                    return;
                }
                if (func_020A7B58(msg[1]) != 0) {
                    return;
                }
            } else {
                func_0209E594(6, 0xffff15a0);
            }
        } else if (g_arm9_021F5264[1] == 3) {
            if (func_0209E498(func_020B2558(p0, msg[1], 0, 0, (s32)(void *)func_0209DD10, 0)) != 0) {
                return;
            }
        }
    } else {
        func_0209E498(msg[0]);
    }
}
