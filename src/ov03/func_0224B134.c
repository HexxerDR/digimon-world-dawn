#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

typedef struct { s32 a, b, c; } Hb0224B134;

extern Hb0224B134 *data_02253BA4;
extern void sub_020c8bc0(s32, Hb0224B134 *, s32, s32, s32, u16);

void func_ov03_0224B134(s32 a, s32 b, s32 c, s32 d, u16 e, s32 f)
{
    sub_020c8bc0(a, &data_02253BA4[f], b, c, d, e);
}
