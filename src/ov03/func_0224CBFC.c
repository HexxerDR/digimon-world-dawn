#include "types.h"
#include "ov03_hb.h"

typedef struct E { s32 a; u8 pad[60]; } E;
extern E *data_02253C0C;
extern void func_0224BAD4(void *);
extern void sub_0224c408(u8 *);
extern void sub_0224ab14(s32, u8 *);

void func_ov03_0224CBFC(s32 idx, u8 *p)
{
    if (p[0x11] != 0) {
        func_0224BAD4(p + 0xc);
    }
    sub_0224c408(p);
    sub_0224ab14(data_02253C0C[idx].a, p);
}
