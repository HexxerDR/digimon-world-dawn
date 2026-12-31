#include "types.h"
#include "arm9_lib9.h"

typedef struct { u16 key; u16 b; u16 c; } Ent;
extern Ent data_02126D38[];

Ent *func_arm9_0208020C(u16 k)
{
    u32 i;
    Ent *p = data_02126D38;
    for (i = 0; i < 0x5f; i++) {
        if (k == p->key) break;
        p++;
    }
    return p;
}
