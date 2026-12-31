#include "types.h"
#include "ov03_hb.h"

extern void sub_02245b68(u16 *);
extern void sub_02245ca0(u16 *);
extern void sub_02245ff8(void);
extern void sub_02006fdc(void);
extern u8 *data_02253B60;

void func_ov03_02245E3C(u16 *p)
{
    u8 *g;
    u16 t;
    if (p[1] != 0) {
        return;
    }
    g = data_02253B60;
    g += 0x1000;
    if (g[0xb84] != 0) {
        if (p[0] == 2) {
            g[0xb84] = 2;
        }
        return;
    }
    if (p[0] != 0x26) {
        return;
    }
    switch (p[4]) {
    case 5:
        if (g[0xb86] != 0) {
            sub_02245b68(p);
        } else {
            sub_02245ca0(p);
        }
        sub_02245ff8();
        return;
    case 4:
        sub_02245ff8();
        return;
    default:
        sub_02006fdc();
    }
}
