#include "types.h"

/* Comparison window of two monsters: state machine, with an up/down/equal arrow for each of the 8 values. */

typedef struct Mon022AA9E4 {
    u8 unk0[4];
    s32 id;
    u8 unk8[0x38];
    s32 value40;
    u8 unk44[2];
    s16 value46;
    s16 value48;
    s16 value4A;
    s16 value4C;
    s16 value4E;
    u8 unk50[2];
    s16 value52;
    u8 unk54[0x22];
    s16 value76;
} Mon022AA9E4;

typedef struct Gfx022AA9E4 {
    u8 unk0[0x124];
    s32 arrow[8];
} Gfx022AA9E4;

typedef struct Work022AA9E4 {
    u8 unk0[0x1C];
    Gfx022AA9E4 *gfx;
    u8 unk20[0x14];
    Mon022AA9E4 *monA;
    Mon022AA9E4 *monB;
    s32 sprite;
    u8 unk40[0x18];
    u16 unk58;
    u16 state;
    s16 timer;
    u8 unk5E[0x68 - 0x5E];
    u8 unk68;
    u8 unk69;
    u8 unk6A;
    u8 unk6B;
} Work022AA9E4;

extern s16 data_022AB704[];

void func_arm9_0204F25C(u32 key);
void func_arm9_0204E848(u8 a, u8 b);
void func_ov12_022A7358(Work022AA9E4 *work);
void func_ov12_022A74C0(Work022AA9E4 *work);
s32 func_arm9_0204EF08(s32 idx, s32 slot, s32 a);
void func_ov06_02285088(Mon022AA9E4 *mon, u8 b, s16 c);
void func_ov06_022850FC(Mon022AA9E4 *mon, u8 b, s16 c);
s32 func_arm9_0207AAA8(s32 a, s16 x, s16 y, s32 d, u16 e);
void func_arm9_0207C078(s32 idx, u8 anim, s32 c);
void func_arm9_0207C250(s32 idx, u16 flag);
void func_ov12_022A74D0(Work022AA9E4 *work);
s32 func_arm9_02030698(s32 id);
s32 func_arm9_02060A74(u16 id, s16 x, s16 y, u16 d);
void func_arm9_02066E84(s32 sprite, u16 k);
void func_arm9_02061B58(s32 sprite, u32 f);
void func_ov06_02286090(void);
void func_ov06_02286138(void);
void func_arm9_02061D5C(s32 sprite);
void func_arm9_0207AD14(s32 idx);
void func_ov12_022AB0A4(Work022AA9E4 *work);
void func_ov12_022AB12C(Work022AA9E4 *work);
void func_ov12_022AB354(s32 a, s32 b, Mon022AA9E4 *mon);
void func_ov12_022AB2E8(Work022AA9E4 *work);
void func_ov12_022AB100(Work022AA9E4 *work);

void func_ov12_022AA9E4(Work022AA9E4 *work)
{
    s32 i;
    s32 n;

    switch (work->state) {
    case 0:
        func_arm9_0204F25C(4);
        func_arm9_0204E848(3, 2);
        work->state++;
        work->timer = 0;
        break;
    case 1:
        func_ov12_022A7358(work);
        func_ov12_022A74C0(work);
        func_arm9_0204EF08(4, 9, 14);
        work->state = 10;
        work->timer = 0;
        break;
    case 10:
        if (work->timer++ < 4) {
            break;
        }
        func_ov06_02285088(work->monA, 10, 0);
        work->state++;
        work->timer = 0;
        break;
    case 11:
        if (work->timer++ < 4) {
            break;
        }
        func_ov06_022850FC(work->monB, 10, 0);
        for (i = 0, n = 0; i < 8; n += 2, i++) {
            work->gfx->arrow[i] = func_arm9_0207AAA8(0x166, data_022AB704[n], data_022AB704[n + 1], 12, 0);
            if (i == 0) {
                if (work->monB->value48 > work->monA->value48) {
                    func_arm9_0207C078(work->gfx->arrow[i], 0, -1);
                } else if (work->monB->value48 < work->monA->value48) {
                    func_arm9_0207C078(work->gfx->arrow[i], 1, -1);
                } else {
                    func_arm9_0207C250(work->gfx->arrow[i], 0x10);
                }
            } else if (i == 1) {
                if (work->monB->value4A > work->monA->value4A) {
                    func_arm9_0207C078(work->gfx->arrow[i], 0, -1);
                } else if (work->monB->value4A < work->monA->value4A) {
                    func_arm9_0207C078(work->gfx->arrow[i], 1, -1);
                } else {
                    func_arm9_0207C250(work->gfx->arrow[i], 0x10);
                }
            } else if (i == 2) {
                if (work->monB->value4C > work->monA->value4C) {
                    func_arm9_0207C078(work->gfx->arrow[i], 0, -1);
                } else if (work->monB->value4C < work->monA->value4C) {
                    func_arm9_0207C078(work->gfx->arrow[i], 1, -1);
                } else {
                    func_arm9_0207C250(work->gfx->arrow[i], 0x10);
                }
            } else if (i == 3) {
                if (work->monB->value4E > work->monA->value4E) {
                    func_arm9_0207C078(work->gfx->arrow[i], 0, -1);
                } else if (work->monB->value4E < work->monA->value4E) {
                    func_arm9_0207C078(work->gfx->arrow[i], 1, -1);
                } else {
                    func_arm9_0207C250(work->gfx->arrow[i], 0x10);
                }
            } else if (i == 4) {
                if (work->monB->value52 > work->monA->value52) {
                    func_arm9_0207C078(work->gfx->arrow[i], 0, -1);
                } else if (work->monB->value52 < work->monA->value52) {
                    func_arm9_0207C078(work->gfx->arrow[i], 1, -1);
                } else {
                    func_arm9_0207C250(work->gfx->arrow[i], 0x10);
                }
            } else if (i == 5) {
                if (work->monB->value40 > work->monA->value40) {
                    func_arm9_0207C078(work->gfx->arrow[i], 0, -1);
                } else if (work->monB->value40 < work->monA->value40) {
                    func_arm9_0207C078(work->gfx->arrow[i], 1, -1);
                } else {
                    func_arm9_0207C250(work->gfx->arrow[i], 0x10);
                }
            } else if (i == 6) {
                if (work->monB->value46 > work->monA->value46) {
                    func_arm9_0207C078(work->gfx->arrow[i], 0, -1);
                } else if (work->monB->value46 < work->monA->value46) {
                    func_arm9_0207C078(work->gfx->arrow[i], 1, -1);
                } else {
                    func_arm9_0207C250(work->gfx->arrow[i], 0x10);
                }
            } else if (i == 7) {
                if (work->monB->value76 > work->monA->value76) {
                    func_arm9_0207C078(work->gfx->arrow[i], 0, -1);
                } else if (work->monB->value76 < work->monA->value76) {
                    func_arm9_0207C078(work->gfx->arrow[i], 1, -1);
                } else {
                    func_arm9_0207C250(work->gfx->arrow[i], 0x10);
                }
            }
        }
        work->sprite = func_arm9_02060A74((u16)func_arm9_02030698(work->monB->id), 0x80, 0x24, 1);
        func_arm9_02066E84(work->sprite, 0);
        func_arm9_02061B58(work->sprite, 0x40000);
        work->state++;
        work->timer = 0;
        break;
    case 12:
        if (work->timer++ < 4) {
            break;
        }
        func_ov12_022A74D0(work);
        work->state++;
        work->timer = 0;
        break;
    case 14:
        func_ov06_02286090();
        func_ov06_02286138();
        func_arm9_02061D5C(work->sprite);
        for (i = 0; i < 8; i++) {
            func_arm9_0207AD14(work->gfx->arrow[i]);
        }
        work->state = 20;
        break;
    case 15:
        func_ov06_02286090();
        func_ov06_02286138();
        work->state = 9999;
        break;
    case 20:
        func_ov12_022AB0A4(work);
        func_ov12_022AB12C(work);
        work->state++;
        break;
    case 21:
        func_ov12_022AB354(work->unk68, work->unk69, work->monA);
        func_ov12_022AB354(work->unk6A, work->unk6B, work->monB);
        func_ov12_022A74D0(work);
        work->state++;
        break;
    case 23:
        func_ov12_022AB2E8(work);
        func_ov12_022AB100(work);
        work->state = 10;
        break;
    case 24:
        func_ov12_022AB2E8(work);
        func_ov12_022AB100(work);
        work->state = 9999;
        break;
    case 9999:
        func_arm9_0204F25C(4);
        work->unk58++;
        break;
    }
}