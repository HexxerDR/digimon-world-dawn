#include "types.h"
#include "arm9_j.h"

typedef struct { s32 a, b, c, d; } TblEnt020F8D10;
extern TblEnt020F8D10 tbl_020F8D10[];

u16 func_arm9_02030700(s32 i)
{
    return *(u16 *)((u8 *)tbl_020F8D10 + 6 + i * 16);
}
