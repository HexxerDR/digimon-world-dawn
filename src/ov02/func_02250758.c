#include "types.h"
#include "ov02_b.h"

typedef struct Work02250758 {
    u8 unk0[0x10];
    void (*fn)(void);   /* 0x10 */
    u8 unk14[8];
    u16 state;          /* 0x1C */
} Work02250758;

void func_ov02_02250758(void) {
    Work02250758 *work = CreateTask(func_ov02_0225136C, 0x117);
    data_ov02_0218A870.unk18 = func_020824B8();
    work->fn = func_ov02_02250EDC;
    work->state = 0;
}
