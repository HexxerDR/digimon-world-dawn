#include "types.h"

typedef struct Ov03Obj3
{
    s32 f0;
    u8 pad[0xe4 - 4];
    u16 fe4;
} Ov03Obj3;

extern Ov03Obj3 *data_02253B90;
extern u8 data_022514C0[];
extern void sub_0200a89c(void *);
extern void sub_02009e3c(void *);
extern void sub_0200a000(void *);
extern void sub_0200a140(void *);
extern void sub_02003ca0(u16);
extern void sub_0224bad4(void *);

void func_ov03_0224A0E4(void)
{
    sub_0200a89c(data_022514C0);
    sub_02009e3c((u8 *)data_02253B90 + 0x88);
    sub_0200a000((u8 *)data_02253B90 + 0x88);
    sub_0200a140((u8 *)data_02253B90 + 0x88);
    sub_02003ca0(data_02253B90->fe4);
    data_02253B90->fe4 = 0;
    sub_0224bad4(data_02253B90);
    data_02253B90->f0 = 0;
    sub_0224bad4(&data_02253B90);
}
