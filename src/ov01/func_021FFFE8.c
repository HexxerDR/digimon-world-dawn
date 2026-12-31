#include "types.h"

typedef struct {
    u32 w0;
    u32 flags;
    u32 w8;
    u32 ptr;
} Ov01Blk;

extern Ov01Blk DAT_02227D1C[16];
s32 sub_0207d390(u32 a);

u8 func_ov01_021FFFE8(u32 idx)
{
    Ov01Blk *b;

    if (idx >= 0x10) {
        return 1;
    }
    b = (Ov01Blk *)DAT_02227D1C + idx;
    if ((b->flags & 1) == 0) {
        return 1;
    }
    return sub_0207d390(b->ptr) != 0;
}
