#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[6];
    s16 h6;
    u8 pad8[0x1c];
    u32 w24;
} E02063864;

extern E02063864 *g_0217101C[];

void func_arm9_02063864(void)
{
    s16 i;
    s16 j;

    for (i = 0; i < 0x2f; i++) {
        for (j = 0x2f; i < j; j--) {
            u32 swap = 0;
            E02063864 *b = g_0217101C[j];
            E02063864 *a = g_0217101C[j - 1];
            if ((a->w24 & 1) == 0) {
                swap = 1;
            } else if ((b->w24 & 1) != 0) {
                if (b->h6 < a->h6) {
                    swap = 1;
                }
            }
            if (swap != 0) {
                g_0217101C[j] = a;
                g_0217101C[j - 1] = b;
            }
        }
    }
}




