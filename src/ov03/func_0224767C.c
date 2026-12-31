#include "types.h"

typedef struct T { u16 p0; u16 f[6]; } T;
extern T *data_02253B68;
extern s32 sub_02014810(s32, s32);
extern u32 sub_02006b84(void);
extern void sub_02006b98(u32);
extern void sub_02016408(s32);

void func_ov03_0224767C(s32 a)
{
    u16 m;
    s32 m2;
    u32 e;
    if (sub_02014810(a, 0) == 0) {
        m = ~(1 << a);
        e = sub_02006b84();
        data_02253B68->f[0] &= m;
        data_02253B68->f[1] &= m;
        data_02253B68->f[2] &= m;
        data_02253B68->f[3] &= m;
        data_02253B68->f[4] &= m;
        data_02253B68->f[5] &= m;
        sub_02006b98(e);
        sub_02016408(a);
    } else {
        e = sub_02006b84();
        m2 = ~(1 << a);
        data_02253B68->f[1] &= m2;
        data_02253B68->f[0] &= m2;
        sub_02006b98(e);
    }
}
