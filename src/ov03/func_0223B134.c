#include "types.h"
#include "ov03_hb.h"

typedef struct {
    u8 pad[0x15];
    u8 v;
} S_0223B134;

extern S_0223B134 *data_02253ADC;
extern s32 sub_022469e0(void);
extern void sub_02244d90(s32);
extern void sub_022469f4(void);
extern void sub_02233b00(void *);
extern u8 data_0223B080[];

void func_ov03_0223B134(void)
{
    data_02253ADC->v = sub_022469e0();
    switch (data_02253ADC->v) {
    case 0:
        sub_02244d90(7);
        break;
    case 1:
        sub_02244d90(0xe);
        break;
    default:
        return;
    }
    sub_022469f4();
    sub_02233b00(data_0223B080);
}
