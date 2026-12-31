#include "types.h"

extern u32 g_arm9_021F4D1C[];

void func_arm9_0208D8D4(s32 a, void *p, u32 *dst, s32 n);

typedef struct {
    u32 w[4];
} Blob16;

u32 *func_arm9_0208D9BC(Blob16 s)
{
    func_arm9_0208D8D4(2, &s, g_arm9_021F4D1C, 0x10);
    return g_arm9_021F4D1C;
}
