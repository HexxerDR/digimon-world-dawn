#include "types.h"
#include "ov00_t.h"

extern s32 D_0218A8EC[8];
extern void func_0204D444(s32);

void func_ov00_02203628(void)
{
    s32 i = 0;
    do {
        if (D_0218A8EC[i] != -1) {
            func_0204D444(D_0218A8EC[i]);
            D_0218A8EC[i] = -1;
        }
        i++;
    } while (i < 8);
}
