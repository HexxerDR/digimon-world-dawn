#include "types.h"

/* no template: optional export of one global, then a switch on a second global storing a code into *dst */
extern s32 g_arm9_021F50AC[];
extern s32 g_arm9_021F50B0[];

s32 func_arm9_0209B8CC(s32 *out, s32 *dst)
{
    if (out != NULL) {
        *out = g_arm9_021F50B0[0];
    }
    if (dst != NULL) {
        switch (g_arm9_021F50AC[0]) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 8:
            *dst = 6;
            break;
        case 6:
            *dst = 3;
            break;
        case 7:
            *dst = 4;
            break;
        case 10:
        case 11:
        case 12:
        case 13:
            *dst = 1;
            break;
        case 1:
        case 9:
            *dst = 7;
            break;
        case 14:
            *dst = 5;
            break;
        case 15:
        case 17:
            *dst = 6;
            break;
        case 16:
            *dst = 2;
            break;
        case 0:
        default:
            *dst = 0;
            break;
        }
    }
    return g_arm9_021F50AC[0];
}
