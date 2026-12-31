#include "types.h"

extern u8 *data_02253B4C;
extern u8 data_02243DFC[];

void sub_02011350(void *);
s32 sub_02011bf8(void *);
s32 sub_02011bb0(void *);

s32 func_ov03_02243EE0(void)
{
    s32 r;

    (data_02253B4C + 0x1000)[0xe4c] = 1;
    sub_02011350(data_02253B4C + 0x168c);
    if (*(u16 *)(data_02253B4C + 0x1600 + 0x8c) != 2) {
        r = sub_02011bf8(data_02243DFC);
        if (r != 2) {
            return 0;
        }
        do {
            sub_02011350(data_02253B4C + 0x168c);
        } while (*(u16 *)(data_02253B4C + 0x1600 + 0x8c) != 2);
    }
    r = sub_02011bb0(data_02243DFC);
    if (r != 2) {
        return 0;
    }
    return 1;
}
