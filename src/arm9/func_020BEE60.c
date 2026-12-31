#include "types.h"

extern void func_arm9_020BEE70(u8 *);

void func_arm9_020BEE60(void *p)
{
    func_arm9_020BEE70(*(u8 **)p);
}
