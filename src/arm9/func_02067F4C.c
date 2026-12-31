#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 b0;
    u8 b1;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    u8 pada[2];
} E_02067F4C;

extern E_02067F4C g_arm9_0217EAAC[];
extern s32 sub_02067e54(u8, s16, s16, s16, s16);
extern void sub_02067df4(u8);

void func_arm9_02067F4C(void)
{
    s32 i;
    E_02067F4C *p = g_arm9_0217EAAC;
    i = 0;
    do {
        if ((p->b0 & 1) != 0) {
            if (sub_02067e54(p->b1, p->h2, p->h4, p->h6, p->h8) == 1) {
                sub_02067df4(p->b1);
            }
        }
        i++;
        p++;
    } while (i < 8);
}
