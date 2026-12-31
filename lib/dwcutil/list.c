/* ov03_0224c3ac: linked lists of the Wi-Fi setup screen (list.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "ov03_util.h"

/* 0x0224C46C DWCi_LSTlForm */
Ov03List *func_ov03_0224C46C(void)
{
    Ov03List *n = func_ov03_0224BB48(sizeof(Ov03List), 4);
    n->head.prev = 0;
    n->head.next = &n->tail;
    n->tail.prev = &n->head;
    n->tail.next = 0;
    return n;
}

/* 0x0224C448 DWCi_LSTlDelete */
void func_ov03_0224C448(Ov03List *list)
{
    func_ov03_0224BAD4(&list);
}

/* 0x0224C408 DWCi_LSTlErase */
void func_ov03_0224C408(void *node)
{
    Ov03Node *n = node;
    u32 s = sub_020039bc(1);
    n->prev->next = n->next;
    n->next->prev = n->prev;
    n->next = 0;
    n->prev = n->next;
    sub_02003a04(s);
}

/* 0x0224C3CC DWCi_LSTlInsert */
void func_ov03_0224C3CC(void *position, void *node)
{
    Ov03Node *at = position;
    Ov03Node *n = node;
    u32 st = sub_020039bc(1);
    at->prev->next = n;
    n->prev = at->prev;
    n->next = at;
    at->prev = n;
    sub_02003a04(st);
}

/* 0x0224C3BC DWCi_LSTlPushBack */
void func_ov03_0224C3BC(Ov03List *list, void *node)
{
    func_ov03_0224C3CC(&list->tail, node);
}

/* 0x0224C3AC DWCi_LSTlPushFront */
void func_ov03_0224C3AC(Ov03List *list, void *node)
{
    func_ov03_0224C3CC(list->head.next, node);
}
