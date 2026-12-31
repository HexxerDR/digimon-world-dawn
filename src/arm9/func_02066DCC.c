#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad[0x28];
    u16 h28;
} G_02066DCC;

typedef struct {
    u8 pad[0x84];
    u16 h84;
    u8 pad86[0xcc - 0x86];
    u16 hcc;
} O_02066DCC;

extern G_02066DCC *g_arm9_cb_0218A868;
extern u8 *func_arm9_02062338(s32);

void func_arm9_02066DCC(s32 a, u16 k)
{
    O_02066DCC *o = (O_02066DCC *)func_arm9_02062338(a);
    if (o == 0) {
        return;
    }
    if (g_arm9_cb_0218A868 != 0) {
        switch (k) {
        case 4:
            o->h84 = g_arm9_cb_0218A868->h28 + 1;
            o->hcc = g_arm9_cb_0218A868->h28 + 1;
            break;
        case 3:
            o->h84 = g_arm9_cb_0218A868->h28;
            o->hcc = g_arm9_cb_0218A868->h28;
            break;
        case 2:
            o->h84 = g_arm9_cb_0218A868->h28 - 1;
            o->hcc = g_arm9_cb_0218A868->h28 - 1;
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


