#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s32 w0;
    u16 h4;
    u8 pad6[6];
} E_0205F748;

s16 func_arm9_0205F748(E_0205F748 **out, E_0205F748 *t)
{
    s32 i;
    s32 n;
    sub_0201A154((u8 *)out, 0, 0x18c);
    i = 0;
    n = i;
    for (; i < 99; i++) {
        if (t->h4 != 0xffff && t->w0 != 0) {
            out[n] = t;
            n++;
        }
        t++;
    }
    return n;
}
