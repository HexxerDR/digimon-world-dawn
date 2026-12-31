#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s32 key;
    s32 w4;
    s32 w8;
} E_0205F234;

extern E_0205F234 g_arm9_02139854[];

E_0205F234 *func_arm9_0205F234(s32 key, s32 inv)
{
    s32 i;
    E_0205F234 *base = g_arm9_02139854;
    E_0205F234 *p;
    if (key == 0 || key == (inv = -1)) {
        return 0;
    }
    p = base;
    i = 0;
    do {
        if (p->key != 0 && p->key != inv && key == p->key) {
            return &base[i];
        }
        i++;
        p++;
    } while (i < 0x63);
    return 0;
}
