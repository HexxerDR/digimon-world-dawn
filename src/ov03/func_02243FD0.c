#include "types.h"

extern u8 *data_02253B4C;
extern u8 data_02243DFC[];
extern u8 data_022500C0[];

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
} Ov03Blk16;

typedef struct {
    u32 w[0x11];
} Ov03Blk44;

typedef struct {
    u8 pad[0x1648];
    Ov03Blk44 blk;
} Ov03Big;

void sub_02007444(u16, void *, s32);
s32 sub_02011c38(void *, void *, s32);
void sub_02011350(void *);
s32 sub_02010ed0(void);
s32 sub_02243f90(s32);

s32 func_ov03_02243FD0(void)
{
    s32 r;
    s32 v;
    u8 *p;
    Ov03Blk16 *s;
    Ov03Blk16 *d;
    u32 k;

    sub_02007444(0, data_02253B4C + 0x1300, 0x348);
    r = sub_02011c38(data_02253B4C, data_02243DFC, 3);
    if (r != 2) {
        return 0;
    }
    do {
        sub_02011350(data_02253B4C + 0x168c);
    } while (*(u16 *)(data_02253B4C + 0x1600 + 0x8c) != 2);
    p = data_02253B4C;
    ((Ov03Big *)p)->blk = *(Ov03Blk44 *)data_022500C0;
    ((Ov03Big *)p)->blk.w[0] = (u32)(p + 0xf00);
    v = sub_02010ed0();
    *(u16 *)(data_02253B4C + 0x1600 + 0x50) = (u16)v;
    r = sub_02243f90(v);
    if (r != 0) {
        return 1;
    }
    return 0;
}
