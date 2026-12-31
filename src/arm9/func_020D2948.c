#include "types.h"
#include "arm9_aa.h"

extern void sub_020d2a70(u32, s32);
extern void sub_0204a3fc(s32, void *);
extern u16 sub_0204b184(void *, s8, s32, s8, s8, s8, u8, u8, u8, u8);
extern u16 sub_0204b20c(void *, s8, s32, s8, s8, s8, u8, u8, u8, u8);
extern u16 g_arm9_0212EB34[][4];
extern u16 g_arm9_0212EB3C[];

u16 func_arm9_020D2948(u32 flags, s32 idx, s32 p3, s32 a, u32 p5, u32 p6)
{
    u8 buf[0x18];
    u32 s = (flags & 1) == 0;

    if (g_arm9_0212EB34[s][idx] != 0xffff) {
        sub_020d2a70(flags, idx);
    }
    sub_0204a3fc(p3, buf);
    if ((flags & 1) != 0) {
        g_arm9_0212EB34[0][idx] = sub_0204b184(buf, idx, 0xffff, a, ((s8 *)&p6)[0], ((s8 *)&p6)[1], ((u8 *)&p5)[2], ((u8 *)&p5)[3], ((u8 *)&p5)[0], ((u8 *)&p5)[1]);
    } else {
        g_arm9_0212EB3C[idx] = sub_0204b20c(buf, idx, 0xffff, a, ((s8 *)&p6)[0], ((s8 *)&p6)[1], ((u8 *)&p5)[2], ((u8 *)&p5)[3], ((u8 *)&p5)[0], ((u8 *)&p5)[1]);
    }
    return g_arm9_0212EB34[s][idx];
}
