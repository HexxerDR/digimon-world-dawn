#include "types.h"
#include "ov02_b.h"

typedef struct Slot022501C8 {
    u8 used;
    u8 id;
    u8 unk2[2];
    BattleLayer layer;
} Slot022501C8;

typedef struct Work022501C8 {
    u8 unk0[0x1C];
    u8 state;
    u8 substate;
    u8 unk1E[0x28 - 0x1E];
    u8 unk28;
    u8 unk29[3];
    s32 unk2C;
    u8 unk30[4];
    s32 unk34;
    u8 unk38[0x88 - 0x38];
    s32 timer;
} Work022501C8;

extern Slot022501C8 data_ov02_0225F7BC[4];
extern Slot022501C8 data_ov02_0225EF3C[4];

void func_ov02_022501C8(BattleTaskWork *w0) {
    Work022501C8 *work = (Work022501C8 *)w0;
    s32 i;
    Slot022501C8 *p;
    BattleLayer *l;
    Slot022501C8 *q;
    s32 j;
    BattleLayer *l2;

    switch (work->substate) {
    case 0:
        work->timer = 30;
        func_0204CD5C(0, 0x100, 0, 0, 4);
        func_0204CD5C(0x900, 0x100, 0, 0, 4);
        func_0204CD5C(0xA00, 0x800, 0, 0, 4);
        func_0204CDB4(0, 0x100, 0, 0, 4);
        func_0204CDB4(0x900, 0x100, 0, 0, 4);
        func_0204CDB4(0xA00, 0x800, 0, 0, 4);
        work->substate++;
        return;
    case 1:
        work->timer--;
        if (work->timer > 0) {
            return;
        }
        if (func_0204CF24() != 0) {
            return;
        }
        if (func_0204CF34() != 0) {
            return;
        }
        i = 3;
        p = &data_ov02_0225F7BC[3];
        do {
            if (p->used == 1) {
                l = &p->layer;
                func_0204B99C(p->id, l->unk218);
                func_ov02_02228D14(l);
                func_0204A984(p->id, 0, 0, 0x20, 0x18, 0);
                p->used = 0;
            }
            p--;
            i--;
        } while (i >= 0);
        j = 3;
        q = &data_ov02_0225EF3C[3];
        do {
            if (q->used == 1) {
                l2 = &q->layer;
                func_0204B934(q->id, l2->unk218);
                func_ov02_02228D14(l2);
                func_0204A8E0(q->id, 0, 0, 0x20, 0x18, 0);
                q->used = 0;
            }
            q--;
            j--;
        } while (j >= 0);
        func_02058DCC(1);
        func_02058DCC(6);
        func_02058DCC(5);
        func_02058DCC(4);
        func_02058DCC(3);
        func_02058DCC(0x80);
        func_0204D030(work->unk2C);
        func_0204D044(work->unk34);
        if (work->unk28 == 2) {
            ((u8 *)work)[0x20] = 2;
        } else {
            ((u8 *)work)[0x20] = 1;
        }
        work->state = 0xC;
        return;
    }
}
