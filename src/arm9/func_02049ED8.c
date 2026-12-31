#include "types.h"


typedef struct {
    u8 *a;
    void *b;
    u16 c;
    u16 h;
} E02049ED8;

extern E02049ED8 g_arm9_0215A9E4[];
extern s32 g_arm9_0214C320[];
extern void sub_020075bc(u8 *, void *, s32);
extern s32 g_arm9_021699E4;

void func_arm9_02049ED8(void)
{
    E02049ED8 *p;
    p = g_arm9_0215A9E4;
    if ((E02049ED8 *)g_arm9_0214C320[2] == p)
        return;
    if (p < (E02049ED8 *)g_arm9_0214C320[2]) {
        do {
            if (p->h == 0x20) {
                sub_020075bc(p->a, p->b, p->c);
            } else if (p->h == 0x10) {
                sub_020075bc(p->a, p->b, p->c);
            }
            p++;
        } while (p < (E02049ED8 *)g_arm9_0214C320[2]);
    }
    g_arm9_0214C320[2] = (s32)g_arm9_0215A9E4;
    g_arm9_0214C320[4] = (s32)&g_arm9_021699E4;
}


