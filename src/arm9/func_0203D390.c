#include "types.h"
#include "arm9_ca.h"

typedef struct { u16 id; u16 pad; u32 val; } S0203D390;

extern S0203D390 g_arm9_0213E2A0;
extern u8 g_arm9_0211DA5C[];
extern u8 g_arm9_0213E7F8[];
extern void sub_02080434(void *, s32, void *);

u32 func_arm9_0203D390(u16 id)
{
    if (g_arm9_0213E2A0.id != id) {
        g_arm9_0213E2A0.id = id;
        sub_02080434(g_arm9_0211DA5C, id, g_arm9_0213E7F8);
        g_arm9_0213E2A0.val = (u32)g_arm9_0213E7F8;
    }
    return g_arm9_0213E2A0.val;
}
