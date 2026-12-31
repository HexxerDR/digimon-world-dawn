#include "types.h"
#include "ov03_hb.h"

typedef struct {
    u16 n;
    u8 head;
    u8 tail;
    s32 tab[1];
} Q_0224AB14;

extern s32 sub_020039bc(s32);
extern s32 sub_02000d40(s32, s32);
extern void sub_02006fdc(void);
extern void sub_02003a04(s32);

void func_ov03_0224AB14(Q_0224AB14 *q, s32 val)
{
    s32 t = sub_020039bc(1);
    s32 next = sub_02000d40(q->tail + 1, q->n);
    if (next == q->head) {
        sub_02006fdc();
    }
    q->tab[q->tail] = val;
    q->tail = next;
    sub_02003a04(t);
}
