#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad[0x78]; } E021391FC;
extern E021391FC g_021391fc[4];

s8 func_ov06_02292188(E021391FC *p)
{
    s32 i;
    E021391FC *e = g_021391fc;
    for (i = 0; i < 4; i++) {
        if (e == p) {
            return i;
        }
        e++;
    }
    return -1;
}
