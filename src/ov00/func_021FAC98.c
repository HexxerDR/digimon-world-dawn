#include "types.h"
#include "ov00_t.h"

typedef struct { u8 pad0[5]; u8 b; u8 pad1[0x2A]; s16 s; } Ent44;
extern Ent44 *func_ov00_021FA95C(s32);
extern s32 func_0202EAFC(s16);

s32 func_ov00_021FAC98(void)
{
    s32 i;
    s32 n = 0;
    i = 0;
    do {
        Ent44 *p = func_ov00_021FA95C(i);
        if (p->b <= 4 && func_0202EAFC(p->s) != 0) {
            n++;
        }
        i++;
    } while (i < 0x60);
    return n;
}
