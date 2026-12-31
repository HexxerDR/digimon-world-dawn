#include "types.h"

/* newer-version name: DWCi_OVRlAlloc */

typedef struct Ov03VNode {
    struct Ov03VNode *prev;
    struct Ov03VNode *next;
    u16 pos;
    u16 size;
} Ov03VNode;

typedef struct {
    u8 pad000[0x180];
    Ov03VNode head;
    Ov03VNode tail;
    u8 pad198[4];
    void *freeNodes;
} Ov03VramScreen;

extern Ov03VramScreen *data_02253BD4;

void *sub_0224aabc(s32);
s32 sub_020039bc(s32);
void func_0224C3CC(s32, s32);
void sub_02006fdc(void);
void sub_02003a04(s32);

Ov03VNode *func_ov03_0224C6AC(s32 screen, s32 size, s16 fromFront, u32 *pos)
{
    Ov03VNode *node;
    Ov03VNode *position;
    Ov03VNode *next;
    Ov03VNode *prev;
    s32 irq;
    s32 units;
    s32 end;
    s32 start;

    node = sub_0224aabc((s32)data_02253BD4[screen].freeNodes);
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
                func_0224C3CC((s32)next, (s32)node);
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
                func_0224C3CC((s32)position, (s32)node);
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
