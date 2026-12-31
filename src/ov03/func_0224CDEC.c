#include "types.h"
#include "ov03_hb.h"

typedef struct E { s32 a; s32 pad; s32 b; u8 pad2[52]; } E;
extern E *data_02253C0C;
extern void func_0224BAD4(void *);
extern void sub_0224c448(s32);
extern void sub_0224ab74(s32);

void func_ov03_0224CDEC(void)
{
    s32 i;
    for (i = 0; i < 2; i++) {
        sub_0224c448(data_02253C0C[i].b);
        sub_0224ab74(data_02253C0C[i].a);
    }
    func_0224BAD4(&data_02253C0C);
}
