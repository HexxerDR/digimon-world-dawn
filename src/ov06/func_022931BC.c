#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x1c]; s32 f1c; u8 pad20[4]; s32 f24; s32 f28; } Obj022931BC;
extern void sub_020d28ec(s32, s32, s32, s32);
extern void sub_020603a0(void);
extern void sub_020cbd84(s32);
extern void sub_020cca80(s32, s32, s32);
extern void sub_0204becc(s32);

void func_ov06_022931BC(Obj022931BC *o)
{
    o->f24 = 0;
    o->f28 = 0;
    sub_020d28ec(1, 2, 0x6b, 1);
    sub_020d28ec(1, 0, 0x6f, 2);
    sub_020603a0();
    sub_020cbd84(8);
    o->f1c = 6;
    sub_020cca80(0, 0, 0x20);
    sub_020cca80(1, 0, 0x20);
    sub_0204becc(0x1c);
}
