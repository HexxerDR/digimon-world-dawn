#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s32 a;
    s32 b;
} E0207578C;

extern s8 g_arm9_02181004[];
extern E0207578C g_arm9_02181808_e[];
extern u16 g_arm9_02181008_k[];

void func_arm9_0207578C(void)
{
    s16 i = g_arm9_02181004[3] + 1;

    while (i < 0x7f) {
        u16 b = g_arm9_02181008_k[i + 1];
        u16 a = g_arm9_02181008_k[i];
        if (a > b) {
            E0207578C t;
            g_arm9_02181008_k[i] = b;
            g_arm9_02181008_k[i + 1] = a;
            t = g_arm9_02181808_e[i];
            g_arm9_02181808_e[i] = g_arm9_02181808_e[i + 1];
            g_arm9_02181808_e[i + 1] = t;
        }
        i = i + 1;
    }
}




