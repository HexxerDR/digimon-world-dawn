#include "types.h"
#include "ov00_t.h"

typedef struct { u8 pad[0x1C]; s16 a; s16 b; s16 c; } Ent1C;
extern struct { u8 pad[8]; s32 v; } D_022141E0;
extern u8 D_021FDF48[];
extern Ent1C *func_02082320(void *, s32);
extern s32 func_020824B8(void);
extern void func_020537A0(s32);

void func_ov00_021FDEFC(s16 x)
{
    Ent1C *e = func_02082320(D_021FDF48, 0x115);
    D_022141E0.v = func_020824B8();
    e->a = 0;
    e->b = 0;
    e->c = x;
    func_020537A0(0x10);
}
