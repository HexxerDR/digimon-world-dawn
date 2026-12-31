#include "types.h"
#include "arm9_cb.h"

typedef void (*Fn020DA81C)(void *);

typedef struct {
    s32 pad[6];
    Fn020DA81C f18;
} S020DA81C;

extern S020DA81C g_arm9_021F81E0;
extern char g_arm9_021F8580[];
extern u8 g_arm9_0212F4E4[];
extern s32 sub_020da880(void);
extern void sub_020dbbc8(void);

s32 func_arm9_020DA81C(void)
{
    s32 r = sub_020131c0(g_arm9_021F8580);
    if (r != 0) {
        sub_020da2f8(r);
        return 0;
    }
    if (sub_020da880() == 0) {
        if (g_arm9_021F81E0.f18 != 0) {
            g_arm9_021F81E0.f18(g_arm9_0212F4E4);
        }
        sub_020dbbc8();
        return 0;
    }
    return 1;
}
