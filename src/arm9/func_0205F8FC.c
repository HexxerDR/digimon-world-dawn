#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[4];
    u16 h4;
} A_0205F8FC;

typedef struct {
    u8 pad0[2];
    u8 b2;
    u8 b3;
} B_0205F8FC;

typedef struct {
    u8 pad0[0x1a];
    u8 b1a;
    u8 pad1b[0x5b];
    s16 h76;
} C_0205F8FC;

extern A_0205F8FC *func_arm9_0205F234_r(s32);
extern B_0205F8FC *sub_02032ccc_r(u16);
extern C_0205F8FC *func_arm9_02032AE4_r(void);

u32 func_arm9_0205F8FC(s32 a, s32 key)
{
    C_0205F8FC *c = func_arm9_02032AE4_r();
    A_0205F8FC *e;
    u32 w;
    if (c == 0) {
        return 0;
    }
    e = func_arm9_0205F234_r(key);
    if (e == 0) {
        return 0;
    }
    w = (u32)sub_02032ccc_r(e->h4);
    if (c->h76 >= ((B_0205F8FC *)w)->b2) {
        u32 v = ((B_0205F8FC *)w)->b3;
        if (v == 10 || c->b1a == v) {
            return 1;
        }
    }
    return 0;
}
