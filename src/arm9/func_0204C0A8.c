#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u8 b0;
    u8 pad[0x17];
} E0204C0A8;

extern void func_arm9_0204C274(void);
extern void sub_0204c114(void);
extern void sub_0204c158(void);
extern E0204C0A8 g_arm9_0214C600[] __attribute__((aligned(4)));
extern E0204C0A8 g_arm9_0214C480[] __attribute__((aligned(4)));

void func_arm9_0204C0A8(void)
{
    u8 *p;
    s32 i;
    p = sub_02082320((char *)func_arm9_0204C274, 0xf002);
    sub_0204c114();
    sub_0204c158();
    *(s32 *)(p + 0x1c) = 1;
    *(s16 *)(p + 0x20) = 0;
    for (i = 0; i < 0x10; i++) {
        g_arm9_0214C600[i].b0 = 0;
        g_arm9_0214C480[i].b0 = 0;
    }
}
