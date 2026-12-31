#include "types.h"
#include "nitro_hwreg.h"

typedef volatile u32 vu32;
typedef struct T { s32 a; s32 b; s32 h[2]; s32 c; u8 pad[8]; u8 k; } T;
extern T *data_02253B64;
extern u8 data_022501A0[];
extern void sub_0224a62c(s32);
extern void sub_0224b4bc(s32);
extern void sub_0224cc54(s32, s32);
extern void func_0224BAD4(void *);

void func_ov03_022461C8(s32 a)
{
    s32 i;
    s32 x;
    s32 n;
    T *p;
    reg_GX_DISPCNT = reg_GX_DISPCNT & ~0xe000;
    sub_0224a62c(data_02253B64->a);
    sub_0224a62c(data_02253B64->b);
    p = data_02253B64;
    i = 0;
    n = data_022501A0[p->k];
    if (n > 0) {
        do {
            x = p->h[i];
            if (x != 0) {
                sub_0224a62c(x);
            }
            p = data_02253B64;
            i++;
        } while (i < data_022501A0[p->k]);
    }
    sub_0224b4bc(p->c);
    sub_0224cc54(1, a);
    func_0224BAD4(&data_02253B64);
}
