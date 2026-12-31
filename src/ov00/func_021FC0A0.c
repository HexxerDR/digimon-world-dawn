#include "types.h"
#include "ov00_t.h"

extern s32 func_ov00_021FAC98(void);

BOOL func_ov00_021FC0A0(s32 x)
{
    return func_ov00_021FAC98() >= x;
}
