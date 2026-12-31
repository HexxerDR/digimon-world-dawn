#include "types.h"
#include "arm9_d.h"
#include "nitro_hwreg.h"

extern s32 sub_0205ae10(void);
extern s32 sub_0205ae60(void);
extern s32 sub_0205ae98(void);
extern s32 sub_0205aeec(void);
extern u8 g_arm9_0214C320[];

#define SC(o) ((s32)*(s16 *)(g_arm9_0214C320 + (o)) & 0x1ff | (((s32)*(s16 *)(g_arm9_0214C320 + (o) + 2) << 16) & (0x1ff << 16)))

void func_arm9_0204B4AC(void)
{
    reg_G2_BG0OFS = SC(0x38);
    reg_G2_BG1OFS = SC(0x3c);
    if (sub_0205ae10() == 0) {
        reg_G2_BG2OFS = SC(0x40);
    }
    if (sub_0205ae60() == 0) {
        reg_G2_BG3OFS = SC(0x44);
    }
    reg_G2S_DB_BG0OFS = SC(0x48);
    reg_G2S_DB_BG1OFS = SC(0x4c);
    if (sub_0205ae98() == 0) {
        reg_G2S_DB_BG2OFS = SC(0x50);
    }
    if (sub_0205aeec() == 0) {
        reg_G2S_DB_BG3OFS = SC(0x54);
    }
}
