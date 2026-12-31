#include "types.h"

typedef struct Ov03B1
{
    u8 pad[0x30];
    s32 f30;
    s32 f34;
} Ov03B1;

extern s32 data_02253BA4;
extern u16 data_02250274[];
extern void sub_0224cc48(s32, s32);
extern s32 sub_02002500(void);
extern void sub_02007444(u16, s32, s32);
extern void sub_0224bad4(void *);

void func_ov03_0224B1CC(Ov03B1 *o)
{
    s32 r;

    sub_0224cc48(1, o->f34);
    if ((s32)o == data_02253BA4 + 0x718)
    {
        r = sub_02002500();
        sub_02007444(0, r, (data_02250274[0] * data_02250274[1]) << 5);
    }
    else
    {
        r = sub_02002500();
        sub_02007444(0, r, (data_02250274[2] * data_02250274[3]) << 5);
    }
    sub_0224bad4(&o->f30);
}
