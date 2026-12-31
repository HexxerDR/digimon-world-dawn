#include "types.h"
#include "arm9_ca.h"

extern void func_arm9_0204F208(u32);
extern void func_arm9_0204F25C(u32);

void func_arm9_02036DE8(void)
{
    func_arm9_0204F208(4);
    func_arm9_0204F208(5);
    func_arm9_0204F208(0);
    func_arm9_0204F208(1);
    func_arm9_0204F208(2);
    func_arm9_0204F25C(4);
    func_arm9_0204F25C(5);
    func_arm9_0204F25C(0);
    func_arm9_0204F25C(1);
    func_arm9_0204F25C(2);
}
