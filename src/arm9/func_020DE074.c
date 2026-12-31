#include "types.h"

typedef struct {
    u16 f0 : 5;
    u16 f5 : 1;
    u16 f6 : 1;
    u16 f7 : 9;
} Flg020DE074;

typedef struct {
    s32 w0;
    Flg020DE074 fl;
} Obj020DE074;

extern Obj020DE074 *g_arm9_021FA884;

void func_arm9_020DE074(void)
{
    g_arm9_021FA884->fl.f6 = 0;
}
