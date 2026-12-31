#include "types.h"
#include "ov03_h.h"

typedef struct Node {
    struct Node *next;
    struct Node *prev;
} Node;

s32 sub_020039bc(s32);
void sub_02003a04(s32);

void func_ov03_0224C3CC(Node *head, Node *n)
{
    s32 st;
    st = sub_020039bc(1);
    head->next->prev = n;
    n->next = head->next;
    n->prev = head;
    head->next = n;
    sub_02003a04(st);
}
