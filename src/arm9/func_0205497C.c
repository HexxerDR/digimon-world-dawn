#include "types.h"
#include "arm9_j.h"

u8 *func_arm9_02032E4C(u16 id);

u8 func_arm9_0205497C(u16 id)
{
    u8 *p = func_arm9_02032E4C(id);
    return p[5];
}
