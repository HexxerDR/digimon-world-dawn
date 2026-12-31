#include "types.h"
#include "ov03_hb.h"

extern s32 sub_02248454(void);
extern void sub_0224837c(void);
extern u16 sub_0224814c(void);
extern void sub_02247c4c(void);
extern void sub_02006fdc(void);
extern u8 *data_02253B8C;

void func_ov03_0224960C(void)
{
    s32 v;
    v = sub_02248454();
    switch (v) {
    case 1:
        sub_0224837c();
        break;
    case 7:
        {
            u16 r;
            r = sub_0224814c();
            *(u16 *)(data_02253B8C + 0x64a) = r;
            *(s32 *)(data_02253B8C + 0xa98) = 0;
            data_02253B8C[0xa90] = 3;
        }
        break;
    case 0:
        *(s32 *)(data_02253B8C + 0xa98) = 0;
        data_02253B8C[0xa90] = 3;
        break;
    case 9:
        sub_02247c4c();
        break;
    case 3:
        break;
    default:
        sub_02006fdc();
        break;
    }
}
