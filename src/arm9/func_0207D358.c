#include "types.h"
#include "arm9_j.h"

extern u8 g_02184A82[];
extern u8 g_02184A85[];

void func_arm9_0207D358(s32 idx, u8 v)
{
    s32 off;
    if (idx < 0) {
        return;
    }
    if (idx < 0x83) {
        off = idx * 0x58;
        if ((*(u16 *)(g_02184A82 + off) & 1) != 0) {
            g_02184A85[off] = v;
        }
        return;
    }
    return;
}
