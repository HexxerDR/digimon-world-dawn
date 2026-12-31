#include "types.h"
#include "arm9_j.h"
typedef struct { u8 b[0x48]; } Ent204;
extern Ent204 g_arm9_02169A98[];
Ent204 *func_arm9_0204FBDC(s32 p0)
{
    if (p0 >= 8) { return 0; }
    return &g_arm9_02169A98[p0];
}
