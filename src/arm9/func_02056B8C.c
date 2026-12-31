#include "types.h"
#include "arm9_ca.h"

typedef struct { s32 k; u16 v; u16 pad; } Ent_02056B8C;
extern Ent_02056B8C g_arm9_0216C5D8[];
extern Ent_02056B8C g_arm9_0216C5DC[];

u32 func_arm9_02056B8C(s32 key)
{
    u16 i;
    for (i = 0; i < 0x30; i++) {
        s32 k = *(s32 *)((u8 *)g_arm9_0216C5D8 + i * 8);
        if (k == 0) break;
        if (key == k) return *(u16 *)((u8 *)g_arm9_0216C5DC + i * 8);
    }
    return 0xffff;
}
