#include "types.h"

// set_fixed_ip (NitroWiFi CPS network.c)
extern void (*g_arm9_021F3468)(void);
extern u32 g_arm9_021F34A0;
extern u8 data_021F3448;
extern s32 (*g_arm9_021F3498)(void);

void func_02089E4C(u32 a);
void func_02004B48(s32 a);
unsigned long long func_02006490(void);
void func_0208ABAC(s32 a);

static inline u32 CPSi_GetTick(void)
{
    return (u32)(func_02006490() >> 16);
}

static inline s32 link_is_on(void)
{
    return g_arm9_021F3498();
}

void func_arm9_0208698C(void)
{
    u32 start;

    g_arm9_021F3468();
    if (g_arm9_021F34A0 == 0) {
        return;
    }
    func_02089E4C(g_arm9_021F34A0);
    func_02004B48(100);
    func_02089E4C(g_arm9_021F34A0);
    start = CPSi_GetTick();
    while (link_is_on() && (s32)(CPSi_GetTick() - start) < 0x17) {
        if (data_021F3448) {
            func_0208ABAC(4);
            return;
        }
        func_02004B48(100);
    }
}
