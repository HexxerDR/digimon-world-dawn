#include "types.h"

// CPSi_rc4_init (nitrowifi ssl_rc4.c)
typedef struct {
    u8 i;
    u8 j;
    u8 s[256];
} CPSRc4Ctx;

void func_arm9_020929AC(CPSRc4Ctx *context, u8 *key, s32 keyLength)
{
    s32 i;
    u8 *s;
    u8 j;
    u8 keyIndex;

    context->i = 0;
    context->j = 0;
    s = context->s;
    for (i = 0; i < 256; i++) {
        s[i] = (u8)i;
    }

    keyIndex = 0;
    j = 0;
    for (i = 0; i < 256; i++) {
        u8 t = s[i];

        j = (u8)(j + (t + key[keyIndex]));
        s[i] = s[j];
        s[j] = t;
        keyIndex++;
        if (keyIndex >= keyLength) {
            keyIndex = 0;
        }
    }
}

