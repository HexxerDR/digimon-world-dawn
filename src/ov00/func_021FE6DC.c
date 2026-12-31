#include "types.h"
#include "ov00_t.h"

typedef struct { u8 pad[0x1C]; s32 a; s16 b; } Ent1C;
extern s32 D_022141EC;
extern u8 D_021FE724[];
extern Ent1C *func_02082320(void *, s32);
extern s32 func_020824B8(void);

void func_ov00_021FE6DC(void)
{
    if (D_022141EC == 0) {
        Ent1C *e = func_02082320(D_021FE724, 0x12E);
        e->a = 0;
        e->b = 0;
        D_022141EC = func_020824B8();
    }
}
