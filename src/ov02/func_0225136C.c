#include "types.h"
#include "ov02_b.h"

typedef struct Work0225136C {
    u8 unk0[0x1C];
    u16 state;   /* 0x1C */
} Work0225136C;

void func_ov02_0225136C(void) {
    Work0225136C *work = GetCurrentTaskWork();
    switch (work->state) {
    case 0:
        work->state++;
        break;
    case 1:
        func_ov02_022513A4();
        break;
    }
    func_ov02_02251100();
}
