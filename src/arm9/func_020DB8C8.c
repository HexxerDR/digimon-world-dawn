#include "types.h"
#include "arm9_cb.h"

typedef struct { u16 h0; u16 h2; } S_020DB8C8;

extern u8 sub_020db864[];
extern s32 sub_02011498(u8 *);

void func_arm9_020DB8C8(S_020DB8C8 *p)
{
    s32 r;
    if (p->h2 != 0) {
        sub_020da2f8(p->h2);
        sub_020da294(10);
        return;
    }
    r = sub_02011498(sub_020db864);
    if (r != 0) {
        sub_020da2f8(r);
        sub_020da294(10);
        return;
    }
    sub_020da294(1);
}
