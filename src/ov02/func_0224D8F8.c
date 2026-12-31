#include "types.h"
#include "ov02_b.h"

typedef struct Work0224D8F8 {
    u8 unk0[0x1C];
    u8 unk1C;
    u8 unk1D;
} Work0224D8F8;

void func_ov02_0224D8F8(void) {
    Work0224D8F8 *work = CreateTask(func_ov02_0224DB88, 0x118);
    work->unk1C = 0;
    work->unk1D = 0;
    data_ov02_0225ED18.unk0 = 0;
}
