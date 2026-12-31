#include "types.h"
#include "ov03_hb.h"

extern void sub_02248db8(void);
extern void sub_02247c4c(void);
extern s32 sub_022486b8(void);
extern void (*data_02253B84)(s32, void *);
extern u8 data_02251400[];

typedef struct {
    u16 a;
    u16 b;
} S_022486EC;

void func_ov03_022486EC(S_022486EC *p)
{
    if (p->b != 0) {
        sub_02248db8();
        sub_02247c4c();
        return;
    }
    if (sub_022486b8() != 0) {
        return;
    }
    if (data_02253B84 != 0) {
        data_02253B84(0x8000000, data_02251400);
    }
    sub_02247c4c();
}
