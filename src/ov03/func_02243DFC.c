#include "types.h"

typedef struct Ov03Sub {
    u16 f0;
    u16 f2;
    u8 pad4[4];
    u16 f8;
} Ov03Sub;

extern Ov03Sub *sub_02243bdc(Ov03Sub *);
extern void sub_02243f90(Ov03Sub *);
extern void sub_02006fdc(Ov03Sub *);
extern u8 *data_02253B4C;

void func_ov03_02243DFC(Ov03Sub *p)
{
    if (p->f2 != 0) {
        return;
    }
    if (data_02253B4C[0x1e4c] != 0) {
        return;
    }
    if (p->f0 != 0x26) {
        return;
    }
    switch (p->f8) {
    case 5:
        sub_02243f90(sub_02243bdc(p));
        break;
    case 4:
        sub_02243f90(p);
        break;
    default:
        sub_02006fdc(p);
        break;
    }
}

