#include "types.h"

typedef struct { u8 pad[0x20]; s32 f20; } Obj0228BD78;
extern Obj0228BD78 *sub_0228bbbc(void);

void func_ov06_0228BD78(s32 k)
{
    Obj0228BD78 *o = sub_0228bbbc();
    switch (k) {
    case 0x64:
        o->f20 = 0;
        break;
    case 0x65:
        o->f20 = 1;
        break;
    }
}
