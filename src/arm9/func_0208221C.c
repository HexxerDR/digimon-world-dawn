#include "types.h"

extern void *sub_0208246c(void);
extern void sub_02007528(void *, u8, s32);

typedef struct N { s32 a; struct N *prev; struct N *next; s32 kind; void (*fn)(struct N *); } N;
extern struct { s32 a; N *cur; } data_021EE200;
extern N **g_arm9_02129198;

void func_arm9_0208221C(void)
{
    N *n;
    N *o;
    void (*fn)(N *);

    o = ((N **)sub_0208246c())[2];
    data_021EE200.cur = o;
    if (o->next == 0) {
        return;
    }
    do {
        n = o->next;
        if (o->kind == 1) {
            o->prev->next = n;
            data_021EE200.cur->next->prev = data_021EE200.cur->prev;
            if ((fn = data_021EE200.cur->fn) != 0) {
                (*fn)(data_021EE200.cur);
            }
            sub_02007528(data_021EE200.cur, 0, 0x100);

            *--g_arm9_02129198 = data_021EE200.cur;
        }
        data_021EE200.cur = n;
        o = n;
    } while (o->next != 0);
}



