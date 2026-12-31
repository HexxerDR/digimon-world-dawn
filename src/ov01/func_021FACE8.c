#include "types.h"
#include "ov01_w.h"

extern u8 DAT_02207692[];
extern u8 DAT_02207B9A[];
extern u8 DAT_02207550[];
extern u8 DAT_02207A58[];

void sub_021fb44c(s32 idx);

void func_ov01_021FACE8(s32 idx)
{
    ((u16 *)DAT_02207692)[idx] = 0;
    ((u16 *)DAT_02207B9A)[idx] = 0;
    ((u16 *)DAT_02207550)[idx] = 0;
    ((u16 *)DAT_02207A58)[idx] = 0;
    sub_021fb44c(idx);
}
