#include "types.h"
#include "ov03_hb.h"

extern u8 *data_02253B48;
extern u8 data_022500B0[];
extern void sub_0224bc90(void *);
extern void func_022434BC(s32);

void func_ov03_022436B0(void)
{
    u16 pair[2];
    u8 *p;
    u8 tbl;
    s32 amt;

    sub_0224bc90(pair);
    p = data_02253B48;
    tbl = data_022500B0[p[0x1b]];
    amt = pair[1] - *(u16 *)(p + 0x12);
    amt = amt - (tbl / 2);
    if (amt < 0) {
        amt = 0;
    } else {
        s32 lim = p[0x19] - tbl;
        if (amt >= lim) {
            amt = lim;
        }
    }
    func_022434BC(amt);
    data_02253B48[0x1d] = 3;
}
