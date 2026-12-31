#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u16 flags;
    u16 id;
} E_0204F324;

extern E_0204F324 *sub_0204f4fc(u32);
extern void sub_02006fdc(void);

E_0204F324 *func_arm9_0204F324(u32 id)
{
    s32 i = 0;
    E_0204F324 *e;
    do {
        u16 f;
        e = sub_0204f4fc(i);
        f = e->flags;
        if ((f & 1) != 0 && (f & 0x10) != 0 && (f & 4) != 0 && e->id == id) {
            break;
        }
        i++;
    } while (i < 0x18);
    if (i == 0x18) {
        sub_02006fdc();
    }
    return e;
}
