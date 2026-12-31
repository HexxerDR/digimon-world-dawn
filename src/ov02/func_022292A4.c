#include "types.h"
#include "ov02_a.h"

void func_020592D4(void);

/* 0x022292A4: tail-call thunk to ARM9 0x020592D4 (arguments pass through) */
void func_ov02_022292A4(void) {
    func_020592D4();
}
