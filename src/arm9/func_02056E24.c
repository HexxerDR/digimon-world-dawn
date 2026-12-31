#include "types.h"

extern u8 *sub_0208245c(void);
extern u8 *sub_020571a0(u8 *);
extern u8 *sub_020574cc(u8 *);
extern u8 *sub_020575ac(u8 *);
extern u8 *sub_0205855c(u8 *);
extern u8 *sub_020585f8(u8 *);
extern u8 *sub_0205861c(u8 *);
extern void sub_02058908(u8 *);

void func_arm9_02056E24(void)
{
    u8 *p = sub_0208245c();
    switch (p[0x1d]) {
    case 0:
        p = sub_020571a0(p);
        break;
    case 1:
        p = sub_020574cc(p);
        break;
    case 2:
        p = sub_020575ac(p);
        break;
    case 3:
        p = sub_0205855c(p);
        break;
    case 4:
        p = sub_020585f8(p);
        break;
    case 5:
        p = sub_0205861c(p);
        break;
    case 6:
        break;
    }
    sub_02058908(p);
}
