#include "types.h"
#include "arm9_j.h"

u8 *sub_0205f190(void);

u16 func_arm9_0205F804(void)
{
    u8 *p = sub_0205f190();
    if (p != 0) {
        return *(u16 *)(p + 4);
    }
    return 0xFFFF;
}
