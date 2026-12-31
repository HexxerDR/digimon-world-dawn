#include "types.h"
#include "ov02_a.h"

void func_02059E38(void);

/* 0x022292E0: tail-call thunk to ARM9 0x02059E38 (arguments pass through) */
void func_ov02_022292E0(void) {
    func_02059E38();
}
