#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[6];
    s16 h6;
    u8 pad8[0x1c];
    u32 w24;
} E02063908;

extern E02063908 *g_arm9_02170F5C[];

void func_arm9_02063908(void)
{
    s16 i;
    s16 j;
    E02063908 *a;
    E02063908 *t;
    s32 sw;

    for (i = 0; i < 0x2f; i++) {
        for (j = 0x2f; i < j; j--) {
            sw = 0;
            a = g_arm9_02170F5C[j - 1];
            if ((a->w24 & 1) == 0) {
                sw = 1;
            } else if ((g_arm9_02170F5C[j]->w24 & 1) != 0) {
                if (g_arm9_02170F5C[j]->h6 < a->h6) {
                    sw = 1;
                }
            }
            if (sw != 0) {
                t = g_arm9_02170F5C[j];
                g_arm9_02170F5C[j] = a;
                g_arm9_02170F5C[j - 1] = t;
            }
        }
    }
}

