#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s32 w0;
    u8 pad4[0x164 - 4];
} E020CDCC4;

extern E020CDCC4 g_arm9_02135A50[];
extern s32 sub_020cd124(void);
extern s32 sub_020cd7fc(s32);

s32 func_arm9_020CDCC4(void)
{
    s32 r;
    s32 i;
    E020CDCC4 *p;
    if (sub_020cd124() <= 0) return 0;
    r = 0;
    p = g_arm9_02135A50;
    i = r;
    do {
        if (p->w0 != 0 && sub_020cd7fc(p->w0) != 0) {
            if ((func_arm9_02030C20((s32)p) & 0x10) == 0) {
                r = 1;
                break;
            }
        }
        i++;
        p++;
    } while (i < 0x28);
    return r;
}
