#include "types.h"
#include "arm9_ca.h"

extern u16 g_arm9_02170E60_h[];
extern u8 data_02170E60[];
extern void sub_02049afc(s32);
extern void sub_02049a58(void);

s32 func_arm9_0205A7A4(void)
{
    u8 *p = data_02170E60;
    u16 v = g_arm9_02170E60_h[0];
    if (v == 0 && (v = p[4]) == 0 && (v = p[5]) == 0 && (v = p[6]) == 0 && (v = p[7]) == 0) {
        sub_02049afc(v);
        sub_02049a58();
        return 1;
    }
    return 0;
}
