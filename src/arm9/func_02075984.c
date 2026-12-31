#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
} S02075984;

extern s16 g_arm9_02100B08[];
extern s16 g_arm9_02100D08[];
extern S02075984 g_arm9_02181108[];
extern S02075984 g_arm9_0218110C[];
extern S02075984 g_arm9_0218110A[];
extern S02075984 g_arm9_0218110E[];

void func_arm9_02075984(u16 idx, u16 a, u16 b, s16 k)
{
    s32 s = g_arm9_02100B08[k] << 8;
    s32 c = g_arm9_02100D08[k] << 8;

    g_arm9_02181108[idx].h0 = s / a;
    g_arm9_0218110C[idx].h0 = -c / b;
    g_arm9_0218110A[idx].h0 = c / a;
    g_arm9_0218110E[idx].h0 = s / b;
}

