#include "types.h"
#include "arm9_cb.h"

extern s32 sub_020649e8(u8 *);
extern void sub_02062bb4(u8 *);
extern u8 *sub_02062440(s32, u16, u8 *);
extern void sub_02065074(u8 *);

void func_arm9_02064F90(u8 *o)
{
    s32 r = sub_020649e8(o + 0xf0);
    if (!(*(u32 *)(o + 0x24) & 0x4000)) {
        sub_02062bb4(o);
    }
    if (!(*(u32 *)(o + 0x24) & 0x8000)) {
        u8 *e = sub_02062440(*(s32 *)(o + 0x94), *(u16 *)(o + 0x7a), o + 0x78);
        *(u8 **)(o + 0x98) = e;
        *(u16 *)(o + 0x74) = *(u16 *)(e + 0xa);
    }
    *(s16 *)(o + 0x2a) = *(u16 *)(*(u8 **)(o + 0x98) + 4) >> 1;
    *(s16 *)(o + 0x2c) = *(u16 *)(*(u8 **)(o + 0x98) + 6) >> 1;
    if (r == 3) {
        *(s32 *)(o + 0xec) = 0;
        sub_02065074(o);
    }
}
