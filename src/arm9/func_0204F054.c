#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u16 flags;
    u16 id;
} E_0204F054;

extern E_0204F054 *sub_0204f4fc(u32);

s32 func_arm9_0204F054(u32 id)
{
    s8 i = 0;
    do {
        E_0204F054 *e = sub_0204f4fc(i);
        u16 f = e->flags;
        if ((f & 1) != 0 && (f & 4) == 0 && (f & 0x10) != 0 && e->id == id) {
            break;
        }
        i = i + 1;
    } while (i < 0x18);
    if (i < 0x18) {
        return i;
    }
    return -1;
}
