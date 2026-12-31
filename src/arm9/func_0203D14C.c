#include "types.h"
#include "arm9_j.h"

u32 func_arm9_02082478(void);

typedef struct { s32 x; s32 a; s32 b; s32 c; } Arm9Quad;

void func_arm9_0203D14C(Arm9Quad s) {
    u32 *p = (u32 *)func_arm9_02082478();
    p[0x30 / 4] = s.a;
    p[0x34 / 4] = s.b;
}
