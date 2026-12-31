#include "types.h"
#include "ov02_b.h"

/* Unit fields from unit+0x08 (HP at unit+0x14 etc.). */
typedef struct UnitCore0224BDE4 {
    u8 unk0[0xC];
    s32 hp;          /* 0x0C (unit+0x14) */
    s32 maxHp;       /* 0x10 */
    s32 mp;          /* 0x14 */
    s32 maxMp;       /* 0x18 */
    u8 unk1C[0x58 - 0x1C];
    u8 ailment;      /* 0x58 (unit+0x60) */
    u8 ailmentTurns; /* 0x59 */
    u16 unk5A;       /* 0x5A */
} UnitCore0224BDE4;

typedef struct Party0224BDE4 {
    u8 unk0[0x3C];
    s32 hp;          /* 0x3C */
    s32 maxHp;       /* 0x40 */
    s16 mp;          /* 0x44 */
    s16 maxMp;       /* 0x46 */
    u8 unk48[0x118 - 0x48];
    u16 ailment;     /* 0x118 */
} Party0224BDE4;

void func_ov02_0224BDE4(UnitCore0224BDE4 *dst, Party0224BDE4 *src) {
    dst->hp = src->hp;
    dst->maxHp = src->maxHp;
    dst->mp = src->mp;
    dst->maxMp = src->maxMp;
    if (src->ailment != 0xFFFF) {
        dst->ailment = src->ailment;
    } else {
        dst->ailment = 0xFF;
        dst->ailmentTurns = 0;
        dst->unk5A = 0;
    }
}
