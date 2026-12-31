#include "types.h"

extern u8 *data_02253B48;
extern u8 data_0225027C[];
extern u8 data_022500B0[];
extern s32 sub_0224be64(void *);
extern void sub_0224bc90(void *);
extern void sub_02243750(s32);
extern void func_022434BC(s32);
extern void sub_02244d2c(void);

void func_ov03_022437CC(void)
{
    u16 buf[2];
    u8 *p;
    s32 r4;
    s32 z;
    if (sub_0224be64(data_0225027C) != 0) {
        sub_0224bc90(buf);
        p = data_02253B48;
        if ((s32)buf[0] >= (s32)*(u16 *)(p + 0x10) - 0x1e) {
            r4 = p[0x18] + ((s32)buf[1] - (s32)*(u16 *)(p + 0x16));
            if (r4 < 0) {
                r4 = 0;
            } else {
                z = p[0x19] - data_022500B0[p[0x1b]];
                if (r4 >= z) {
                    r4 = z;
                }
            }
            sub_02243750(r4);
            func_022434BC(r4);
            p = data_02253B48;
            p[0x1d] = 2;
            return;
        }
    }
    sub_02244d2c();
    data_02253B48[0x1c] = 0;
    data_02253B48[0x1d] = 3;
}
