#include "types.h"
#include "ov12_n.h"
#include "nitro_hwreg.h"

extern void sub_020074A4(s32, s32, s32);
extern void sub_020014F8(void);
extern void sub_020014E4(void);
extern void sub_020014C0(void);
extern void sub_0200149C(void);
extern void sub_0200144C(void);
extern void sub_02001438(void);
extern void sub_02001410(void);
extern void sub_020013E8(void);

void func_ov12_022A6A9C(void) {
    u16 *q;
    sub_020074A4(0, 0x6000000, 0x80000);
    sub_020074A4(0, 0x6400000, 0x40000);
    sub_020074A4(0, 0x7000000, 0x400);
    sub_020014F8();
    sub_020014E4();
    sub_020014C0();
    sub_0200149C();
    sub_020074A4(0, 0x6200000, 0x20000);
    sub_020074A4(0, 0x6600000, 0x20000);
    sub_020074A4(0, 0x7000400, 0x400);
    sub_0200144C();
    sub_02001438();
    sub_02001410();
    sub_020013E8();
    q = (u16 *)REG_BLDCNT_ADDR;
    *q = 0;
    q[0x800] = 0;
}
