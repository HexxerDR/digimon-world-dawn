#include "types.h"
#include "ov00_t.h"

typedef struct { u8 pad[0x10]; void (*cb)(void); } Ent10;
extern struct { u8 pad[0x60]; s32 v; } D_0218A504;
extern u8 D_02202F40[];
extern void func_ov00_02201AC0(void);
extern Ent10 *func_02082320(void *, s32);
extern s32 func_020824B8(void);

void func_ov00_02200C28(void)
{
    Ent10 *e = func_02082320(D_02202F40, 0x117);
    D_0218A504.v = func_020824B8();
    e->cb = func_ov00_02201AC0;
}
