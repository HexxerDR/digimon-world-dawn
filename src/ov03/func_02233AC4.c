#include "types.h"
#include "ov03_h.h"

extern s32 data_02253A60[];

void func_ov03_02233AC4(s32 *a, s32 *b)
{
    if (a != NULL) {
        *a = data_02253A60[0];
    }
    if (b != NULL) {
        *b = data_02253A60[1];
    }
}
