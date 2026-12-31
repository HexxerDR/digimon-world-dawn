#include "types.h"
#include "ov03_hb.h"

typedef struct E { u8 pad[0x788]; s32 a; s32 b[2]; } E;
extern E *data_02253BA4;
extern void func_0224BAD4(void *);
extern void sub_02249ee0(s32);
extern void sub_0224ab74(s32);

void func_ov03_0224B5C4(void)
{
    s32 i;
    for (i = 0; i < 2; i++) {
        sub_02249ee0(data_02253BA4->b[i]);
    }
    sub_0224ab74(data_02253BA4->a);
    func_0224BAD4(&data_02253BA4);
}
