/* objVram.c (ov03, 0x0224C664): hands out sprite characters for the Wi-Fi setup screen (objvram.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"

/* one per screen: the blocks in use stand in address order between head and tail */
typedef struct {
    Ov03VNode nodes[32];
    Ov03VNode head;
    Ov03VNode tail;
    Ov03List *list;
    Ov03Stack *freeNodes;
} Ov03VramScreen;

/* 0x02253BD4 */
Ov03VramScreen *MemOvr;

/* 0x0224C828 DWCi_OVRlInit */
void DWCi_OVRlInit(void)
{
    s32 i;

    MemOvr = DWCi_HEAPlAllocEx(sizeof(Ov03VramScreen) * 2, 4);
    for (i = 0; i < 2; i++) {
        MemOvr[i].freeNodes = DWCi_QUElFormEx(32, MemOvr[i].nodes, sizeof(Ov03VNode));
        MemOvr[i].list = DWCi_LSTlForm();
        MemOvr[i].head.pos = 0x300;
        MemOvr[i].tail.pos = 0x400;
        DWCi_LSTlPushFront(MemOvr[i].list, &MemOvr[i].head);
        DWCi_LSTlPushBack(MemOvr[i].list, &MemOvr[i].tail);
    }
}

/* 0x0224C6AC DWCi_OVRlAlloc */
Ov03VNode *DWCi_OVRlAlloc(s32 screen, s32 size, s16 fromFront, u32 *pos)
{
    Ov03VNode *node;
    Ov03VNode *position;
    Ov03VNode *next;
    Ov03VNode *prev;
    u32 irq;
    s32 units;
    s32 end;
    s32 start;

    node = DWCi_QUElPopBack(MemOvr[screen].freeNodes);
    units = (size + 3 & ~3) >> 2;
    node->size = units;
    irq = OS_DisableIrqMask(1);
    if (fromFront != 0) {
        position = &MemOvr[screen].head;
        while (position != &MemOvr[screen].tail) {
            next = position->next;
            end = position->pos + position->size;
            if (end + units <= next->pos) {
                node->pos = end;
                DWCi_LSTlInsert(next, node);
                break;
            }
            position = next;
        }
        if (position == &MemOvr[screen].tail) {
            OS_Terminate();
        }
    } else {
        position = &MemOvr[screen].tail;
        while (position != &MemOvr[screen].head) {
            prev = position->prev;
            start = position->pos - units;
            if (start >= prev->pos + prev->size) {
                node->pos = start;
                DWCi_LSTlInsert(position, node);
                break;
            }
            position = prev;
        }
        if (position == &MemOvr[screen].head) {
            OS_Terminate();
        }
    }
    *pos = node->pos;
    OS_EnableIrqMask(irq);
    return node;
}

/* 0x0224C664 DWCi_OVRlFree */
void DWCi_OVRlFree(Ov03VNode *p)
{
    s32 i = 0;
    DWCi_LSTlErase(p);
    if (p >= MemOvr[1].nodes) {
        i = 1;
    }
    DWCi_QUElPushBack(MemOvr[i].freeNodes, p);
}
