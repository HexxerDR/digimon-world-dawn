#include "types.h"

/* CPS_Resolve (NitroWiFi CPS; hgss libCPS cps_resolve.c written literally) */
typedef unsigned long long u64;

typedef struct CpsRandom_02085620 {
    u64 random;     /* 0x021F34C0 */
    u64 randomMul;  /* 0x021F34C8 */
    u64 randomAdd;  /* 0x021F34D0 */
} CpsRandom_02085620;

extern CpsRandom_02085620 g_arm9_021F34C0;
extern u32 g_arm9_021F34B8[];

int func_020857D4(u8 *name, u32 *result);
u32 func_02085768(char *name, u32 server, u16 id);

static inline u64 RandomValue(void)
{
    g_arm9_021F34C0.random = g_arm9_021F34C0.randomMul * g_arm9_021F34C0.random + g_arm9_021F34C0.randomAdd;
    return g_arm9_021F34C0.random >> 32;
}

u32 func_arm9_02085620(char *name)
{
    u32 result;
    u16 id[2];
    u8 live[2];
    int i, j;
    id[0] = (RandomValue() << 16) >> 32;
    id[1] = (RandomValue() << 16) >> 32;
    if (func_020857D4((u8 *)name, &result)) {
        return result;
    }
    live[0] = TRUE;
    live[1] = TRUE;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 2; j++) {
            if (live[j]) {
                result = func_02085768(name, g_arm9_021F34B8[j], id[j]);
                if (result && result != (u32)-1) {
                    goto done;
                }
                if (result == (u32)-1) {
                    live[j] = FALSE;
                }
            }
        }
    }
done:
    if (result == (u32)-1) {
        result = 0;
    }
    return result;
}
