#include "types.h"
#include "ov07_oc.h"

extern u8 g_022A4880[];
extern s32 g_0218EA0C;

#define FREE_AT(off) do { \
    s32 h = *(s32 *)(g_022A4880 + (off)); \
    if (h != 0) { \
        if (h != 0) func_020807CC(); \
        func_020C6D28(g_0218EA0C, h); \
        *(s32 *)(g_022A4880 + (off)) = 0; \
    } \
} while (0)

void func_ov07_022A0378(void) {
    FREE_AT(0x70);
    FREE_AT(0x74);
    FREE_AT(0x78);
    FREE_AT(0x88);
    FREE_AT(0x8c);
    FREE_AT(0x90);
}
