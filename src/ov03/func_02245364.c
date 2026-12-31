#include "types.h"

extern u8 data_02250108[];
extern u8 data_02250118[];
extern u8 *data_02253B5C;
extern unsigned long data_02250128[];

extern unsigned long *func_0224A620(long a, long b);
extern void sub_0224a9d0(long, long, long);
extern void func_0224A358(long a, long b, long c);
extern void func_0224A3CC(long a, long b, long c, long d);
extern void sub_0224a4d8(long, long, long, long);
extern void sub_02244ec8(long);

void func_ov03_02245364(long a0)
{
    long zero;
    long i;
    u8 *p1;
    u8 *p2;
    unsigned long *g;

    zero = 0;
    p1 = data_02250108 + a0 * 5;
    p2 = data_02250118 + a0 * 5;
    for (i = 0; i < 5; i += 2) {
        g = (unsigned long *)data_02253B5C;
        sub_0224a9d0(1, *p1, (long)func_0224A620(((unsigned long *)data_02253B5C)[i], 0));
        func_0224A358(((unsigned long *)data_02253B5C)[i], -1, 0);
        func_0224A3CC(((unsigned long *)data_02253B5C)[i], -1, ((u16 *)data_02250128)[i * 2], ((u16 *)data_02250128)[i * 2 + 1]);
        sub_0224a4d8(((unsigned long *)data_02253B5C)[i], -1, zero, *p2);
        p1 += 2;
        p2 += 2;
    }
    sub_02244ec8(a0);
}

