#include "types.h"
#include "ov00_t.h"

typedef struct { u8 pad[0x1C]; s16 v; } Ent1C;
extern s32 D_022141E0;
extern s32 func_020537C8(s32);
extern Ent1C *func_02082478(s32);

void func_ov00_021FCE20(void)
{
    if (func_020537C8(0x11) != 0) {
        Ent1C *p = func_02082478(D_022141E0);
        if (p->v == 500) {
            p->v = 600;
        }
    }
}
