#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s32 w0;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 ha;
    s32 pad0c[5];
    s32 w20;
    s32 pad24;
    s32 w28;
    s32 pad2c;
    s32 w30;
    s32 w34;
    s32 pad38;
    s32 w3c;
    s32 pad40[24];
    s32 wa0;
    s16 ha4;
} S020DB800;

extern S020DB800 g_arm9_021F81E0;
extern u8 g_arm9_021F95C0[];
extern s32 sub_020db884(void);
typedef enum { B0, B1 } Bv; /* fo156 enum 0/1 local keeps moveq before movne */

s32 func_arm9_020DB800(void)
{
    Bv v;
    g_arm9_021F81E0.w30 = 0;
    g_arm9_021F81E0.w28 = 0;
    g_arm9_021F81E0.w3c = 0;
    g_arm9_021F81E0.ha = 0;
    g_arm9_021F81E0.h6 = 1;
    g_arm9_021F81E0.w20 = 0;
    g_arm9_021F81E0.wa0 = 0;
    g_arm9_021F81E0.ha4 = 0;
    sub_02007528(g_arm9_021F95C0, 0, 0x18);
    g_arm9_021F81E0.w34 = 0;
    if (sub_020db884() == 0) v = B0; else v = B1;
    return v;
}
