#include "types.h"
#include "ov03_h.h"

typedef struct { s32 a; s32 b; s32 c; s32 d; } S16;

extern u8 *data_02253B90;
void func_0224BAD4(void *);
void sub_0224ab14(s32, s32);

void func_ov03_02249EE0(S16 s)
{
    func_0224BAD4(&s);
    sub_0224ab14(*(s32 *)(data_02253B90 + 0x84), s.a);
}
