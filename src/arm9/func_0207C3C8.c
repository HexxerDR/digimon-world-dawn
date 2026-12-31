#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u16 h0;
    u16 h2;
    u16 h4;
    u16 h6;
    u8 rest[0x50];
} Ent58;

extern Ent58 g_arm9_cb_02184A68[];

Ent58 *func_arm9_0207C3C8(s32 i, u16 a, u16 b)
{
    if (i < 0 || i >= 0x83) {
        return 0;
    }
    g_arm9_cb_02184A68[i].h2 = a;
    g_arm9_cb_02184A68[i].h6 = b;
    return &g_arm9_cb_02184A68[i];
}
