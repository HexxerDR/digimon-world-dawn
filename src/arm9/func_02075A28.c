#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
} S02075A28;

extern s16 g_arm9_02100B08[];
extern s16 g_arm9_02100D08[];
extern S02075A28 g_arm9_02181208[];
extern S02075A28 g_arm9_0218120C[];
extern S02075A28 g_arm9_0218120A[];
extern S02075A28 g_arm9_0218120E[];

void func_arm9_02075A28(u16 idx, u16 a, u16 b, s16 k)
{
    s32 s = g_arm9_02100B08[k] << 8;
    s32 c = g_arm9_02100D08[k] << 8;

    g_arm9_02181208[idx].h0 = s / a;
    g_arm9_0218120C[idx].h0 = -c / b;
    g_arm9_0218120A[idx].h0 = c / a;
    g_arm9_0218120E[idx].h0 = s / b;
}


