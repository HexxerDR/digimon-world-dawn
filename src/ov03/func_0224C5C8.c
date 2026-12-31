#include "types.h"

extern s32 data_02253BD0;
extern u8 data_0224C578[];

typedef struct { u8 p[0x800]; s32 a[2]; s32 f808; } X;

void *sub_0224bb48(s32, s32);
void sub_020074a4(s32, s32, s32);
s32 sub_0224ab98(s32, s32, s32);
s32 sub_0224cd08(s32, void *, s32, s32);

void func_ov03_0224C5C8(void)
{
    s32 i;
    s32 off;
    s32 r;

    data_02253BD0 = (s32)sub_0224bb48(0x80c, 4);
    sub_020074a4(0x200, data_02253BD0, 0x800);
    i = 0;
    off = 0;
    for (; i < 2; i++) {
        r = sub_0224ab98(0x40, data_02253BD0 + off, 8);
        ((X *)data_02253BD0)->a[i] = r;
        off += 0x400;
    }
    ((X *)data_02253BD0)->f808 = sub_0224cd08(1, data_0224C578, 0, 0xc8);
}
