#include "types.h"
#include "ov02_b.h"

typedef struct Work0224DB88 {
    u8 unk0[0x1C];
    u8 state;      /* 0x1C */
    u8 result;     /* 0x1D */
    u8 unk1E[2];
    s32 timer;     /* 0x20 */
} Work0224DB88;

/* 0x0224DB88: task created by 0x0224D8F8; waits on func_0205B320's status and stores the result in
   data_ov02_0225ED18.unk0 before destroying itself. */
void func_ov02_0224DB88(void) {
    Work0224DB88 *work = GetCurrentTaskWork();
    s32 status = func_0205B320();
    switch (work->state) {
    case 0:
        func_0204BECC(0x10);
        work->state = 1;
        break;
    case 1:
        func_0205B30C(3);
        work->state = 2;
        break;
    case 2:
        if (status == 3) {
            func_0205B328();
            work->result = 2;
            work->state = 4;
        } else if (status == 2) {
            func_0205B328();
            work->result = 2;
            work->state = 4;
        } else if (func_0205B310()) {
            work->timer = 5;
            work->state++;
        }
        break;
    case 3:
        if (work->timer > 0) {
            work->timer--;
            break;
        }
        if (status == 3) {
            func_0205B328();
            work->result = 2;
            work->state = 4;
        }
        work->result = 1;
        work->state++;
        break;
    case 4:
        work->state++;
        break;
    case 5:
        data_ov02_0225ED18.unk0 = work->result;
        DestroyTask(work);
        work->state++;
        break;
    }
}
