#include "types.h"

extern void func_arm9_0205B040(void);
extern void func_arm9_02049B28(void *);

void func_arm9_0205B140(void)
{
    func_arm9_02049B28((void *)func_arm9_0205B040);
}
