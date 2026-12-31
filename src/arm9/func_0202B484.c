#include "types.h"
#include "arm9_ca.h"

typedef struct { u16 a, b, c, d; } Q0202B484;

extern s32 sub_0207c338(s32);
extern Q0202B484 sub_0202b4d0(s32);

Q0202B484 func_arm9_0202B484(s32 x)
{
    return sub_0202b4d0(sub_0207c338(x));
}
