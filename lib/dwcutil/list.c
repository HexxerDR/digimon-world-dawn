/* lib/dwcutil/list.c (ov03, 0x0224C3AC): linked lists of the Wi-Fi setup screen (list.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"

/* 0x0224C46C DWCi_LSTlForm */
Ov03List *DWCi_LSTlForm(void)
{
    Ov03List *n = DWCi_HEAPlAlloc(sizeof(Ov03List), 4);
    n->head.prev = 0;
    n->head.next = &n->tail;
    n->tail.prev = &n->head;
    n->tail.next = 0;
    return n;
}

/* 0x0224C448 DWCi_LSTlDelete */
void DWCi_LSTlDelete(Ov03List *list)
{
    DWCi_HEAPlFree_(&list);
}

/* 0x0224C408 DWCi_LSTlErase */
void DWCi_LSTlErase(void *node)
{
    Ov03Node *n = node;
    u32 s = OS_DisableIrqMask(1);
    n->prev->next = n->next;
    n->next->prev = n->prev;
    n->next = 0;
    n->prev = n->next;
    OS_EnableIrqMask(s);
}

/* 0x0224C3CC DWCi_LSTlInsert */
void DWCi_LSTlInsert(void *position, void *node)
{
    Ov03Node *at = position;
    Ov03Node *n = node;
    u32 st = OS_DisableIrqMask(1);
    at->prev->next = n;
    n->prev = at->prev;
    n->next = at;
    at->prev = n;
    OS_EnableIrqMask(st);
}

/* 0x0224C3BC DWCi_LSTlPushBack */
void DWCi_LSTlPushBack(Ov03List *list, void *node)
{
    DWCi_LSTlInsert(&list->tail, node);
}

/* 0x0224C3AC DWCi_LSTlPushFront */
void DWCi_LSTlPushFront(Ov03List *list, void *node)
{
    DWCi_LSTlInsert(list->head.next, node);
}
