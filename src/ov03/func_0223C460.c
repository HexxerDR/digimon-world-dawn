#include "types.h"

typedef struct Ov03B4 {
    u8 b[4];
} Ov03B4;

extern Ov03B4 data_0224FE10;
extern u8 data_02253AE4;
extern u8 *data_02253AF4;

void func_ov03_0223C460(void)
{
    Ov03B4 tab;
    u8 *q;
    s32 i;
    u8 c;

    tab = data_0224FE10;
    c = data_02253AE4;
    q = tab.b;
    for (i = 0; i < 4; i++) {
        if (c == *q) {
            u8 *t = data_02253AF4 + i;
            t[4] = 0x14;
            if (i & 1) {
                t = data_02253AF4 + (i - 1);
                t[4] = 0;
                return;
            }
            t = data_02253AF4 + (i + 1);
            t[4] = 0;
            return;
        }
        q++;
    }
}

