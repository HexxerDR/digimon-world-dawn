#include "types.h"
#include "ov02_b.h"

typedef struct Slot0224F4EC {
    u8 used;
    u8 id;
    u8 unk2[2];
    BattleLayer layer;
} Slot0224F4EC;

typedef struct Work0224F4EC {
    u8 unk0[0x1C];
    u8 state;
    u8 substate;
    u8 unk1E[0x28 - 0x1E];
    u8 unk28;
    u8 unk29;
    u8 unk2A[2];
    s32 unk2C;
    u8 unk30[4];
    s32 unk34;
    u8 unk38[0x88 - 0x38];
    s32 timer;
} Work0224F4EC;

extern Slot0224F4EC data_ov02_0225F7BC[4];
extern Slot0224F4EC data_ov02_0225EF3C[4];
void func_0204C19C(void);
void func_0204C1B4(void);
void func_02059724(void);
void func_020687A0(void);
void func_02067C30(void);
void func_0204F99C(u8 a);
void func_0204D044(s32 a);

void func_ov02_0224F4EC(BattleTaskWork *w0) {
    Work0224F4EC *work = (Work0224F4EC *)w0;
    s32 k;
    Slot0224F4EC *p;
    s32 i;
    BattleLayer *l;
    Slot0224F4EC *q;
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
        func_0204C19C();
        func_0204C1B4();
        k = 0;
        do {
            func_02059E38((s8)k);
            k++;
        } while (k < 6);
        func_02059724();
        func_02069FC8(0);
        func_02069DC8(0);
        func_020687A0();
        func_02067C30();
        func_0204F99C(work->unk29);
        func_021FD070(0x40);
        func_021FD194();
        func_ov02_02228D14((BattleLayer *)&data_ov02_0225ED20);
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
        func_02058DCC(0x80);
        func_02058DCC(0);
        func_02058DCC(1);
        func_02058DCC(2);
        func_0204D030(work->unk2C);
        func_0204D044(work->unk34);
        func_0204A984(0, 0, 0, 0x20, 0x20, 0);
        if (work->unk28 == 2) {
            ((u8 *)work)[0x20] = 2;
            work->state = 0xC;
            return;
        }
        work->state = 6;
        return;
    }
}
