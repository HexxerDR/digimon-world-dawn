#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s32 a;
    s32 b;
} E0207582C;

extern s8 g_arm9_02181004[];
extern E0207582C g_arm9_02181408_e[];
extern u16 g_arm9_02181308_k[];

void func_arm9_0207582C(void)
{
    s16 i = g_arm9_02181004[1] + 1;

    while (i < 0x7f) {
        u16 b = g_arm9_02181308_k[i + 1];
        u16 a = g_arm9_02181308_k[i];
        if (a > b) {
            E0207582C t;
            g_arm9_02181308_k[i] = b;
            g_arm9_02181308_k[i + 1] = a;
            t = g_arm9_02181408_e[i];
            g_arm9_02181408_e[i] = g_arm9_02181408_e[i + 1];
            g_arm9_02181408_e[i + 1] = t;
        }
        i = i + 1;
    }
}





