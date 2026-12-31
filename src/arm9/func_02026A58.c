#include "types.h"
#include "arm9_j.h"

typedef struct { s32 w0; u32 w1; s32 w2; s32 w3; } Quad;

u32 func_arm9_02026A58(Quad q)
{
    return q.w1 & 0x80000000;
}
