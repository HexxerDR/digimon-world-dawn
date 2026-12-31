#include "types.h"

typedef struct { u8 pad[8]; s32 f8; s32 fC; } Obj7540;
extern Obj7540 DAT_02207540;
extern void sub_020823d8(s32);
extern void sub_021ffc60(void);

void func_ov01_021FAC14(void)
{
    sub_020823d8(DAT_02207540.f8);
    sub_021ffc60();
}
