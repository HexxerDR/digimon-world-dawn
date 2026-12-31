#include "types.h"
#include "arm9_j.h"

u8 *func_arm9_02032E70(u16 id);

u8 func_arm9_02054DF8(u16 id)
{
    u8 *p = func_arm9_02032E70(id);
    return p[4];
}
