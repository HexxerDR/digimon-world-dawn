#include "types.h"
#include "ov03_hb.h"

typedef struct E { u8 pad[0x220]; s32 a; s32 b; } E;
extern E *data_02253B94;
extern void func_0224BAD4(void *);
extern void sub_0224c448(s32);
extern void sub_0224ab74(s32);

void func_ov03_0224A82C(void)
{
    s32 i;
    for (i = 0; i < 2; i++) {
        sub_0224c448(data_02253B94[i].a);
        sub_0224ab74(data_02253B94[i].b);
    }
    func_0224BAD4(&data_02253B94);
}
