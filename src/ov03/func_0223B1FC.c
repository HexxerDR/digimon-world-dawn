#include "types.h"

typedef struct { s32 h; u8 pad[4]; u8 b[12]; } S;
typedef struct { u16 v[2]; } H4;
extern void sub_0224b01c(s32, s32);
extern void sub_0224b034(s32, s32, s32, s32, s32, s32, s32, u16 *);
extern void sub_0224af54(s32);
extern S *data_02253ADC;
extern H4 data_0224FD9C;
extern u8 data_0224FDB0[];

void func_ov03_0223B1FC(void)
{
    s32 t;
    u16 arr[4] = {0, 0x29, 0, 0};
    u16 c[2];
    s32 i;

    *(H4 *)&arr[2] = data_0224FD9C;
    sub_0224b01c(data_02253ADC->h, 0);
    c[1] = 0;
    for (i = 0; i < 12; i++) {
        c[0] = data_02253ADC->b[i];
        t = data_0224FDB0[i];
        arr[0] = t;
        sub_0224b034(data_02253ADC->h, t, arr[1], arr[2], arr[3], 2, 0x480, c);
    }
    sub_0224af54(data_02253ADC->h);
}
