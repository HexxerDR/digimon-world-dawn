#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 b0;
    s8 b1;
    s8 b2;
    u8 b3;
} G020D3A04;

extern G020D3A04 g_arm9_021F8154;
extern u8 g_arm9_0212EB50[];
extern s32 sub_0203df14(u16);
extern s32 sub_0203deb4(u16);
extern void sub_0202c1ec(void *, s16, s8, s8, u16);

void func_arm9_020D3A04(u16 id, s32 a, u16 fl)
{
    void *p;

    if ((g_arm9_021F8154.b3 & 1) == 0) {
        fl = fl | 4;
    }
    if (a == -1) {
        fl = fl | 2;
    }
    if (g_arm9_021F8154.b0 == 0) {
        p = (void *)sub_0203df14(id);
    } else if (g_arm9_021F8154.b0 == 1) {
        p = (void *)sub_0203deb4(id);
    } else {
        p = g_arm9_0212EB50;
    }
    sub_0202c1ec(p, a, g_arm9_021F8154.b1, g_arm9_021F8154.b2, fl);
}
