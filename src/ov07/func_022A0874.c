#include "types.h"
#include "ov07_u.h"

extern u8 g_022A4880[];
extern s32 g_0218EA0C;
void func_020807CC(void);
void func_020C6D28(s32, s32);

static inline void Rel022A0874(s32 v)
{
    if (v != 0) {
        func_020807CC();
    }
    func_020C6D28(g_0218EA0C, v);
}

void func_ov07_022A0874(void)
{
    s32 v;

    v = *(s32 *)(g_022A4880 + 0x58);
    if (v != 0) {
        Rel022A0874(v);
        *(s32 *)(g_022A4880 + 0x58) = 0;
    }
    v = *(s32 *)(g_022A4880 + 0x5c);
    if (v != 0) {
        Rel022A0874(v);
        *(s32 *)(g_022A4880 + 0x5c) = 0;
    }
    v = *(s32 *)(g_022A4880 + 0x60);
    if (v != 0) {
        Rel022A0874(v);
        *(s32 *)(g_022A4880 + 0x60) = 0;
    }
}
