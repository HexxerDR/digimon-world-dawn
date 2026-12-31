#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 a : 1;
    u8 b : 1;
    u8 c : 6;
} Fl;

extern u8 *sub_020de570(s32);
extern s32 sub_020db458(void);
extern u8 *g_arm9_021FA888;

s32 func_arm9_020DEEDC(u8 *o, s32 kind)
{
    s32 r = 0;

    switch (kind) {
    case 0:
        if (o[2] == 0) {
            r = 1;
        }
        break;
    case 1:
        if (((Fl *)o)->b == 1) {
            r = 1;
        }
        break;
    case 2:
        if (((Fl *)o)->b == 1) {
            r = 1;
        }
        if (r != 0) {
            r = 0;
        } else {
            r = *(s32 *)(g_arm9_021FA888 + 0x3c0);
            *(s32 *)(g_arm9_021FA888 + 0x3c0) = 0;
        }
        break;
    case 3:
        if (sub_020db458() == 1) {
            r = 1;
        }
        break;
    case 4:
        if (o[2] == 10) {
            r = 1;
        }
        break;
    case 5:
        if (o[2] == 8) {
            r = 1;
        }
        break;
    case 6:
        if (g_arm9_021FA888[0x32] != 0xff) {
            if (sub_020de570(g_arm9_021FA888[0x32])[2] == 1) {
                r = 1;
            }
        }
        break;
    case 12:
        if (o[2] != 8) {
            r = 1;
        }
        break;
    }
    return r;
}
