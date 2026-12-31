#include "types.h"
#include "ov02_a.h"

void func_02059E9C(void);

/* 0x022292EC: tail-call thunk to ARM9 0x02059E9C (arguments pass through) */
void func_ov02_022292EC(void) {
    func_02059E9C();
}
