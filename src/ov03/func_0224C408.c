#include "types.h"
#include "ov03_h.h"

typedef struct Ov03Node { struct Ov03Node *prev; struct Ov03Node *next; } Ov03Node;
s32 sub_020039bc(s32);
void sub_02003a04(s32);

void func_ov03_0224C408(Ov03Node *n)
{
    s32 s = sub_020039bc(1);
    n->prev->next = n->next;
    n->next->prev = n->prev;
    n->next = 0;
    n->prev = n->next;
    sub_02003a04(s);
}
