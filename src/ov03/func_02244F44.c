#include "types.h"

extern unsigned long data_02250128[];
extern unsigned long data_02253B5C[];

extern void sub_0224a320(void *, long, long *, long *);
extern void func_0224A3CC(long a, long b, long c, long d);
extern void func_0224CC54(long a, long b);
extern void sub_0224a62c(long);
extern void sub_0224bad4(void *);

void func_ov03_02244F44(long a0)
{
    long i;
    long lo;
    long hi;

    sub_0224a320((void *)(*(unsigned long **)data_02253B5C)[0], 0, &lo, &hi);
    lo = lo - 8;
    for (i = 0; i < 5; i++) {
        func_0224A3CC((*(unsigned long **)data_02253B5C)[i], -1, lo, ((u16 *)data_02250128)[i * 2 + 1]);
    }
    if (lo > 0x1d6) {
        return;
    }
    if (lo < 0x100) {
        return;
    }
    func_0224CC54(0, a0);
    for (i = 0; i < 5; i++) {
        sub_0224a62c((*(unsigned long **)data_02253B5C)[i]);
    }
    sub_0224bad4(data_02253B5C);
}
