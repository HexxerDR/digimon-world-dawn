typedef enum { E0, E1 } E294; /* fo157 enum keeps arm order */
#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x10];
    s32 w10;
} G_020DB294;

extern G_020DB294 g_arm9_021F81E0;
extern char g_arm9_021F8580[];
extern s32 sub_020131c0(char *);
extern s32 sub_020db2ec(void);

s32 func_arm9_020DB294(void)
{
    s32 r;
    E294 v;
    if (g_arm9_021F81E0.w10 != 6) {
        return 0;
    }
    sub_020da294(3);
    r = sub_020131c0(g_arm9_021F8580);
    if (r != 0) {
        sub_020da2f8(r);
        return 0;
    }
    if (sub_020db2ec() == 0) v = E0; else v = E1;
    return v;
}


