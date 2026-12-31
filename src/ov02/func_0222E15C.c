#include "types.h"
#include "ov02_a.h"

/* 0x0222E15C (index splits at 0x0222E160 because of the arg-spill push). The flags byte is written as single-bit
   bitfields: consecutive bitfield writes forward the stored byte (and r0, r1, #0xff) instead of reloading it. */
typedef struct FlagBits { u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; } FlagBits;
typedef struct StateBits { u8 pad[0xa8]; FlagBits f; } StateBits;
void func_ov02_0222E15C(s32 mode, Vec2i v, u16 a, u16 b) {
    BattleUnit *unit = &g_Ov02State.unit0;
    g_Ov02State.unit0.unk218 = v.x;
    g_Ov02State.unit0.unk21C = v.y;
    g_Ov02State.unit0.unk1CC = a;
    g_Ov02State.unit0.unk1CE = b;
    ((StateBits *)&g_Ov02State)->f.b1 = 1;
    if (mode == 1) {
        ((FlagBits *)unit)->b2 = 1;
    } else if (mode == 2) {
        ((FlagBits *)unit)->b3 = 1;
    }
}
