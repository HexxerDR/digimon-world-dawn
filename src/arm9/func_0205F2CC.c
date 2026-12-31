#include "types.h"
#include "arm9_j.h"

typedef struct { u8 pad[4]; u16 v; u16 rest; } T5F_Ent;
extern T5F_Ent g_arm9_02139CF8[];

s32 func_arm9_0205F2CC(u32 a)
{
    s32 i;
    T5F_Ent *b;
    b = g_arm9_02139CF8;
    i = 0;
    do {
        if (a == b[i].v) {
            return i;
        }
        i++;
    } while (i < 0x39);
    return -1;
}
