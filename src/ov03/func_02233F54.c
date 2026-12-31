#include "types.h"

/* main.c of the DWC utility (pokebw2 lib/dwcutilui): DWC_StartUtility's param,
   the starting screen in the low 4 bits, and flags */
typedef union {
    u32 raw;
    struct {
        u32 mode : 4;
        u32 flags : 28;
    } fields;
} DWCUtilParam;

extern u8 data_02253A4C;
extern DWCUtilParam data_02253A58;

/* checkParam */
s32 func_ov03_02233F54(s32 language, s32 param)
{
    data_02253A4C = language;
    data_02253A58.raw = param;
    if (language < 0 || language > 5) {
        return 0;
    }
    if (data_02253A58.fields.mode > 1) {
        return 0;
    }
    if (language != 0 && (data_02253A58.fields.flags & 1) != 0) {
        return 0;
    }
    if (language == 0 && (data_02253A58.fields.flags & 1) == 0) {
        return 0;
    }
    return 1;
}
