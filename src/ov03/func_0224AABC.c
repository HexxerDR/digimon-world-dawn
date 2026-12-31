#include "types.h"
#include "ov03_hb.h"

typedef struct {
    u16 n;
    u8 head;
    u8 tail;
    s32 tab[1];
} Q_0224AABC;

extern s32 sub_020039bc(s32);
extern s32 sub_02000d40(s32, s32);
extern void sub_02003a04(s32);

s32 func_ov03_0224AABC(Q_0224AABC *q)
{
    s32 r = 0;
    s32 t = sub_020039bc(1);
    if (q->head != q->tail) {
        q->tail = sub_02000d40(q->tail + q->n - 1, q->n);
        r = q->tab[q->tail];
    }
    sub_02003a04(t);
    return r;
}
