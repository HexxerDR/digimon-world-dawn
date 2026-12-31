#include "types.h"
#include "arm9_j.h"

extern s32 data_02134984[];

s32 func_arm9_02029AFC(void)
{
    s32 *p = (s32 *)&data_02134984;
    return p[1];
}
