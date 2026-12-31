#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s32 w0;
    u8 pad[0x160];
} E_020E7754;

extern E_020E7754 g_arm9_02135A50[];
extern s32 sub_02030528(s32);

s32 func_arm9_020E7754(void)
{
    s32 i;
    s32 n;
    E_020E7754 *p;
    n = 0;
    p = g_arm9_02135A50;
    i = n;
    do {
        if (p->w0 != 0 && sub_02030528(p->w0) != 1 && (func_arm9_02030C20((s32)p) & 0x1e) == 0) {
            n++;
        }
        i++;
        p++;
    } while (i < 0x28);
    return n > 0;
}
