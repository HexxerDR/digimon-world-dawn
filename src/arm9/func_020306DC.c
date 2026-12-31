#include "types.h"
#include "arm9_j.h"

typedef struct { s32 a, b, c, d; } TblEnt020F8D10;
extern TblEnt020F8D10 tbl_020F8D10[];

s32 func_arm9_020306DC(s32 i)
{
    return tbl_020F8D10[i].a;
}
