#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad[10];
} E_02067DF4;

extern E_02067DF4 g_arm9_0217EAAC[];
extern void sub_0201a154(void *, s32, s32);

void func_arm9_02067DF4(u8 a)
{
    s32 i;
    E_02067DF4 *p;
    i = 0;
    p = g_arm9_0217EAAC;
    do {
        if ((p->b0 & 1) != 0 && p->b1 == a) {
            sub_0201a154(p, -1, 12);
            p->b0 = 0;
        }
        i++;
        p++;
    } while (i < 8);
}
