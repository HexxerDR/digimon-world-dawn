#include "types.h"
extern void func_arm9_020CA114(void);
extern void func_arm9_020CA154(void);

void *sub_0208245c(void);
void func_arm9_020CA054(void);

void func_arm9_020CA028(void)
{
    u32 *o = (u32 *)sub_0208245c();
    func_arm9_020CA054();
    o[4] = (u32)func_arm9_020CA114;
    o[0] = (u32)func_arm9_020CA154;
}
