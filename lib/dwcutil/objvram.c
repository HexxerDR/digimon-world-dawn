/* ov03_0224c664: hands out sprite characters for the Wi-Fi setup screen (objvram.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "ov03_util.h"

/* one per screen: the blocks in use stand in address order between head and tail */
typedef struct {
    Ov03VNode nodes[32];
    Ov03VNode head;
    Ov03VNode tail;
    Ov03List *list;
    Ov03Stack *freeNodes;
} Ov03VramScreen;

Ov03VramScreen *data_02253BD4;

/* 0x0224C828 DWCi_OVRlInit */
void func_ov03_0224C828(void)
{
    s32 i;

    data_02253BD4 = func_ov03_0224BB24(sizeof(Ov03VramScreen) * 2, 4);
    for (i = 0; i < 2; i++) {
        data_02253BD4[i].freeNodes = func_ov03_0224AB98(32, data_02253BD4[i].nodes, sizeof(Ov03VNode));
        data_02253BD4[i].list = func_ov03_0224C46C();
        data_02253BD4[i].head.pos = 0x300;
        data_02253BD4[i].tail.pos = 0x400;
        func_ov03_0224C3AC(data_02253BD4[i].list, &data_02253BD4[i].head);
        func_ov03_0224C3BC(data_02253BD4[i].list, &data_02253BD4[i].tail);
    }
}

/* 0x0224C6AC DWCi_OVRlAlloc */
Ov03VNode *func_ov03_0224C6AC(s32 screen, s32 size, s16 fromFront, u32 *pos)
{
    Ov03VNode *node;
    Ov03VNode *position;
    Ov03VNode *next;
    Ov03VNode *prev;
    u32 irq;
    s32 units;
    s32 end;
    s32 start;

    node = func_ov03_0224AABC(data_02253BD4[screen].freeNodes);
    units = (size + 3 & ~3) >> 2;
    node->size = units;
    irq = sub_020039bc(1);
    if (fromFront != 0) {
        position = &data_02253BD4[screen].head;
        while (position != &data_02253BD4[screen].tail) {
            next = position->next;
            end = position->pos + position->size;
            if (end + units <= next->pos) {
                node->pos = end;
                func_ov03_0224C3CC(next, node);
                break;
            }
            position = next;
        }
        if (position == &data_02253BD4[screen].tail) {
            sub_02006fdc();
        }
    } else {
        position = &data_02253BD4[screen].tail;
        while (position != &data_02253BD4[screen].head) {
            prev = position->prev;
            start = position->pos - units;
            if (start >= prev->pos + prev->size) {
                node->pos = start;
                func_ov03_0224C3CC(position, node);
                break;
            }
            position = prev;
        }
        if (position == &data_02253BD4[screen].head) {
            sub_02006fdc();
        }
    }
    *pos = node->pos;
    sub_02003a04(irq);
    return node;
}

/* 0x0224C664 DWCi_OVRlFree */
void func_ov03_0224C664(Ov03VNode *p)
{
    s32 i = 0;
    func_ov03_0224C408(p);
    if (p >= data_02253BD4[1].nodes) {
        i = 1;
    }
    func_ov03_0224AB14(data_02253BD4[i].freeNodes, p);
}
