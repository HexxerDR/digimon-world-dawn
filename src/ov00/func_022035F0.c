#include "types.h"
#include "ov00_t.h"

extern s32 D_0218A8AC[8];
extern void func_0204D430(s32);

void func_ov00_022035F0(void)
{
    s32 i = 0;
    do {
        if (D_0218A8AC[i] != -1) {
            func_0204D430(D_0218A8AC[i]);
            D_0218A8AC[i] = -1;
        }
        i++;
    } while (i < 8);
}
