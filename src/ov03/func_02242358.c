#include "types.h"

typedef struct Ov03Tri
{
    s32 v[3];
} Ov03Tri;

extern s32 sub_0224aecc(s32);
extern void sub_02233a88(s32, s32 *);
extern void sub_02246a40(s32, s32, s32, s32, s32);
extern void sub_02233b00(void *);
extern Ov03Tri data_022500A0;
extern u8 data_02242310[];

void func_ov03_02242358(void)
{
    s32 idx;
    Ov03Tri tab;

    tab = data_022500A0;
    if (sub_0224aecc(1) != 0)
    {
        return;
    }
    if (sub_0224aecc(0) != 0)
    {
        return;
    }
    sub_02233a88(0, &idx);
    sub_02246a40(tab.v[idx], 1, 1, -1, 0);
    sub_02233b00(data_02242310);
}
