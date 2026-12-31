#include "types.h"
#include "arm9_j.h"

typedef struct { s32 a, b, c, d; } TblEnt020F8D0C;
extern TblEnt020F8D0C tbl_020F8D0C[];

s32 func_arm9_02030698(s32 i)
{
    return tbl_020F8D0C[i].a;
}
