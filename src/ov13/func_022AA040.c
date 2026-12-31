#include "types.h"

typedef struct St {
    u8 pad0[0x1c];
    s32 state;
    s32 delay;
    u16 flags;
    u16 pad26;
    s32 slot;
    u16 list[7];
    u16 pad3a;
    s32 count;
} St;

extern u8 data_021F7C24;

extern St *sub_0208245c(void);
extern s32 sub_02034664(void);
extern s32 sub_022aa410(void);
extern s32 sub_02034698(s32);
extern s32 sub_020346c8(s32, s32);
extern s32 sub_022aa4a8(s32, s32);
extern u32 *sub_02032b4c(s32);
extern void sub_0202e110(s32, s32, s32);
extern void sub_0202e1bc(s32, s32, s32);
extern s32 sub_0204cf44(void);
extern void func_022036C8(void);
extern void sub_020664ac(void);
extern void sub_0202de40(void);
extern void sub_0202de5c(void);
extern void sub_0207ac0c(void);
extern void sub_0207ac30(void);
extern void sub_02061c68(void);
extern void sub_02061c88(void);
extern void sub_02060524(void);
extern void func_021FEE9C(void);
extern void func_02200C94(void);
extern void sub_0202a610(s32);
extern void sub_020cc888(u16 *, u32 *);
extern void sub_020cc2bc(void);
extern void sub_020823d8(St *);
extern void sub_0204c19c(void);
extern void sub_0204c1b4(void);
extern void sub_0202eb88(s32);
extern void func_022036F4(void);
extern void sub_0202e000(s32, s32, s32);
extern void sub_0202e088(s32, s32, s32);

void func_ov13_022AA040(void)
{
    St *p;
    s32 i;
    s32 j;
    s32 k;
    s32 v;

    p = sub_0208245c();
    if (p->delay > 0) {
        p->delay--;
        return;
    }
    switch (p->state) {
    case 0:
        p->flags = 0;
        if (sub_02034664() == 0) {
            p->state = 0x2710;
            return;
        }
        if (sub_022aa410() == 0) {
            p->state = 0x1f4;
            return;
        }
        p->slot = 0;
        p->state = 0x258;
        break;
    case 0x1f4:
        k = 0;
        j = 0;
        do {
            if (sub_02034698(k) != 0) {
                i = j;
                do {
                    sub_022aa4a8(k, sub_020346c8(k, i));
                    i++;
                } while (i < 4);
            }
            k++;
        } while (k < 0x28);
        p->state = 0x2710;
        break;
    case 0x258:
        for (i = 0; i < 7; i++) {
            p->list[i] = 0xffff;
        }
        p->count = 0;
        if (p->slot < 0x28) {
            k = 0;
            v = -1;
            do {
                if (*sub_02032b4c(p->slot) != 0) {
                    j = k;
                    do {
                        s32 e = sub_020346c8(p->slot, j);
                        if (sub_022aa4a8(p->slot, e) == v) {
                            p->list[p->count++] = e;
                        }
                        j++;
                    } while (j < 4);
                    if (p->count != 0) {
                        p->state++;
                        break;
                    }
                }
                p->slot++;
            } while (p->slot < 0x28);
        }
        if (p->count == 0) {
            p->state = 0x2710;
        }
        break;
    case 0x259:
        if (p->flags & 1) {
            p->state = 0x25b;
            return;
        }
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        p->state++;
        break;
    case 0x25a:
        if (sub_0204cf44() != 0) {
            return;
        }
        func_022036C8();
        sub_020664ac();
        p->state++;
        break;
    case 0x25b:
        sub_0202de40();
        sub_0202de5c();
        sub_0207ac0c();
        sub_0207ac30();
        sub_02061c68();
        sub_02061c88();
        sub_02060524();
        func_021FEE9C();
        func_02200C94();
        p->flags |= 1;
        p->state = 0x2bc;
        break;
    case 0x2bc:
        sub_0202a610(6);
        data_021F7C24 = 0;
        sub_020cc888(p->list, sub_02032b4c(p->slot));
        sub_020cc2bc();
        p->state++;
        break;
    case 0x2bd:
        if (data_021F7C24 != 0x40) {
            return;
        }
        p->slot++;
        p->state = 0x258;
        break;
    case 0x2710:
        if (!(p->flags & 1)) {
            sub_020823d8(p);
            break;
        }
        sub_0204c19c();
        sub_0204c1b4();
        sub_0202de40();
        sub_0202de5c();
        p->state++;
        break;
    case 0x2711:
        sub_0202eb88(1);
        sub_0202eb88(2);
        func_022036F4();
        sub_0202e000(0, 0, 4);
        sub_0202e088(0, 0, 4);
        p->state++;
        break;
    case 0x2712:
        if (sub_0204cf44() == 0) {
            sub_020823d8(p);
        }
        break;
    }
}


