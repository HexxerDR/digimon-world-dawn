#include "types.h"
#include "arm9_j.h"

extern u8 g_0218778A[];
extern u8 g_0218778D[];

void func_arm9_0207D320(s32 idx, u8 v)
{
    s32 off;
    if (idx < 0) {
        return;
    }
    if (idx < 0x83) {
        off = idx * 0x58;
        if ((*(u16 *)(g_0218778A + off) & 1) != 0) {
            g_0218778D[off] = v;
        }
        return;
    }
    return;
}
