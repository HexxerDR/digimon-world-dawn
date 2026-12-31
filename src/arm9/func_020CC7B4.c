#include "types.h"
#include "arm9_ha.h"

typedef struct {
    s32 spr;            /* 0x00 */
    u16 flags;          /* 0x04 */
    u16 h6;             /* 0x06 */
    u16 h8;             /* 0x08 */
    u8 padA[2];
} Slot;

extern Slot g_arm9_021F7CE0[56];

void func_arm9_020CC7B4(s32 i, u16 v)
{
    g_arm9_021F7CE0[i].h6 = v;
    g_arm9_021F7CE0[i].flags |= 2;
}
