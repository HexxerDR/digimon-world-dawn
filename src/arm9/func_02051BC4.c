#include "types.h"
#include "arm9_ca.h"
extern s32 g_arm9_0218EA0C[];
extern void sub_0204b99c(u8, u16);
extern void sub_0204b934(u8, u16);

void func_arm9_02051BC4(u32 *p) {
    s32 q;
    if (*p & 0x20000000) {
        if (*p & 1) {
            sub_0204b99c(((u16 *)p)[2], ((u16 *)p)[5]);
        } else {
            sub_0204b934(((u16 *)p)[2], ((u16 *)p)[5]);
        }
    }
    if (*p & 0x40000000) {
        q = p[8];
        if (q != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], (void *)q);
    }
    if (*p & 0x80000000) {
        q = p[7];
        if (q != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], (void *)q);
    }
    *p = 0;
}
