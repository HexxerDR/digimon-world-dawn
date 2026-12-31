#include "types.h"
#include "arm9_ca.h"

typedef struct { u16 a, b, c, d; } Q0202B438;

extern s32 sub_0207c2f4(s32);
extern Q0202B438 sub_0202b4d0(s32);

Q0202B438 func_arm9_0202B438(s32 x)
{
    return sub_0202b4d0(sub_0207c2f4(x));
}
