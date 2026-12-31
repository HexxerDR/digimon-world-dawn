#include "types.h"
#include "ov00_t.h"

typedef struct { u8 pad[0x22]; s16 v; } Ent22;
extern s32 D_022141E0;
extern s32 func_020537C8(s32);
extern Ent22 *func_02082478(s32);

s32 func_ov00_021FCE58(void)
{
    if (func_020537C8(0x11) == 0) {
        return 0x270F;
    }
    return func_02082478(D_022141E0)->v;
}
