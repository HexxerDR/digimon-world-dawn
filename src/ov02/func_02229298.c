#include "types.h"
#include "ov02_a.h"

void func_02058B74(void);

/* 0x02229298: tail-call thunk to ARM9 0x02058B74 (arguments pass through) */
void func_ov02_02229298(void) {
    func_02058B74();
}
