#include "types.h"
#include "arm9_cb.h"
#include "nitro_hwreg.h"

typedef struct {
    u8 pad0[0x22];
    s8 b22;
    u8 b23;
    u8 pad24[2];
    u8 b26;
} O_020E0564;

extern s32 g_arm9_021FA88C[];
extern void sub_0204f99c(s32);
extern void sub_0204f384(s32);
extern void sub_0203ebc4(u8);

void func_arm9_020E0564(void)
{
    O_020E0564 *o = (O_020E0564 *)sub_0208245c();
    reg_G2S_DB_BG0CNT = reg_G2S_DB_BG0CNT & ~0x40;
    sub_0204f99c(o->b26);
    sub_0204f25c(7);
    sub_0204f384(o->b22);
    sub_0203ebc4(o->b23);
    g_arm9_021FA88C[0] = 0;
}
