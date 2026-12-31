#include "types.h"
#include "arm9_cb.h"

extern void sub_0208031c(s32 *, u8 *, s32);
extern u8 g_arm9_020FEDDE[];
extern u32 g_arm9_02171408[];
extern u8 g_arm9_02125164[];

void func_arm9_02062128(s32 a)
{
    u16 idx = *(u16 *)(g_arm9_020FEDDE + a * 8);

    if (idx == 0xffff) {
        return;
    }
    if (g_arm9_02171408[idx] != 0) {
        return;
    }
    sub_0208031c((s32 *)&g_arm9_02171408[idx], g_arm9_02125164, idx);
}
