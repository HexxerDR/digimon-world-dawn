#include "types.h"
#include "ov02_b.h"

typedef struct Work02248278 {
    u8 unk0[0x1C];
    u8 state;      /* 0x1C */
    u8 substate;   /* 0x1D */
    u8 unk1E[0x48 - 0x1E];
    s32 timer;     /* 0x48 */
} Work02248278;

void func_ov02_02248278(Work02248278 *work) {
    switch (work->substate) {
    case 0:
        func_02049D94(0, 1, 2, 3);
        func_0204B62C(0, 0, 0);
        func_0204E82C(0, 1);
        work->substate++;
        break;
    case 1:
        func_0204CD5C(0, 0x100, 0, 0, 1);
        func_0204CD5C(0x900, 0x100, 0, 0, 1);
        func_0204CD5C(0xA00, 0x800, 0, 0, 1);
        func_0204CDB4(0, 0x100, 0, 0, 1);
        func_0204CDB4(0x900, 0x100, 0, 0, 1);
        func_0204CDB4(0xA00, 0x800, 0, 0, 1);
        work->timer = 60;
        work->substate++;
        break;
    case 2:
        if (work->timer > 0) {
            work->timer--;
            return;
        }
        func_0205B38C();
        func_ov02_02247174();
        work->state = 0x12;
        break;
    }
}
