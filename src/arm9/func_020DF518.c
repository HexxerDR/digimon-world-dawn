#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 b[0xd0];
} E020DF518;

typedef struct {
    u8 pad[0x80];
    E020DF518 e[4];
} O020DF518;

extern O020DF518 *g_arm9_021FA888;
extern void sub_02007528(void *, u8, s32);
extern void sub_020075bc(void *, void *, s32);

void func_arm9_020DF518(s32 i)
{
    if (i < 0) {
        sub_02007528(g_arm9_021FA888->e, 0, sizeof(g_arm9_021FA888->e));
        return;
    }
    if (i >= 4) {
        return;
    }
    while (i < 3) {
        sub_020075bc(&g_arm9_021FA888->e[i + 1], &g_arm9_021FA888->e[i], sizeof(E020DF518));
        i++;
    }
    sub_02007528(&g_arm9_021FA888->e[i], 0, sizeof(E020DF518));
}
