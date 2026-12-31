#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad[0x28];
    u16 h28;
} G_02066E84;

typedef struct {
    u8 pad[0x84];
    u16 h84;
    u8 pad86[0xcc - 0x86];
    u16 hcc;
} O_02066E84;

extern G_02066E84 *g_arm9_cb_0218A86C;
extern u8 *func_arm9_02062370(s32);

void func_arm9_02066E84(s32 a, u16 k)
{
    O_02066E84 *o = (O_02066E84 *)func_arm9_02062370(a);
    if (o == 0) {
        return;
    }
    if (g_arm9_cb_0218A86C != 0) {
        switch (k) {
        case 4:
            o->h84 = g_arm9_cb_0218A86C->h28 + 1;
            o->hcc = g_arm9_cb_0218A86C->h28 + 1;
            break;
        case 3:
            o->h84 = g_arm9_cb_0218A86C->h28;
            o->hcc = g_arm9_cb_0218A86C->h28;
            break;
        case 2:
            o->h84 = g_arm9_cb_0218A86C->h28 - 1;
            o->hcc = g_arm9_cb_0218A86C->h28 - 1;
            break;
        }
    } else {
        o->h84 = k;
        o->hcc = k;
    }
    if (o->h84 > 3) {
        o->h84 = 3;
        o->hcc = 3;
    }
}



