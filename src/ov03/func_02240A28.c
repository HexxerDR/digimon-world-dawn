#include "types.h"

// name in pokediamond's asm: ov13_0222FEE4 (template endScene2, shape 0.75, used as a guide)

s32 sub_0224aecc(s32);
s32 sub_02244f18(void);
s32 sub_0222f7f8(void);
void sub_0224a62c(s32);
void sub_0222fd60(void);
void sub_0222f998(void);
void sub_02249ee0(void *);
void sub_0222fcb8(s32, s32);
void sub_0224b9dc(s32, s32);
void sub_02233aec(s32, s32);
void sub_02233b00(void *);
u8 *sub_02244ca8(void);
void sub_02233ab0(s32, s32);
void sub_0223c338(s32);
void func_0224BAD4(void *);

typedef struct {
    s32 h0;
    s32 a[3];
    s32 b[3];
} Ov03Scene;

extern u8 *data_02253B14;
extern u8 data_02253B10;
extern u8 data_02250EF8[];
extern u8 data_02003688[];
extern u8 data_022350F8[];
extern u8 data_02241A08[];
extern u8 data_0223E890[];
extern u8 data_02242B60[];

void func_ov03_02240A28(void)
{
    u32 i;
    s32 v;
    u8 *e;
    s32 *w;

    if (sub_0224aecc(1) != 0) {
        return;
    }
    if (sub_0224aecc(0) != 0) {
        return;
    }
    if (sub_02244f18() == 0) {
        return;
    }
    if (sub_0222f7f8() == 0) {
        return;
    }

    for (i = 0; i < 3; i++) {
        if (((Ov03Scene *)data_02253B14)->a[i] != 0) {
            sub_0224a62c(((Ov03Scene *)data_02253B14)->a[i]);
        }
    }
    for (i = 0; i < 3; i++) {
        if (((Ov03Scene *)data_02253B14)->b[i] != 0) {
            sub_0224a62c(((Ov03Scene *)data_02253B14)->b[i]);
        }
    }

    sub_0222fd60();
    sub_0222f998();
    sub_02249ee0((void *)((s32 *)data_02253B14)[0]);
    sub_0222fcb8((s32)data_02250EF8, (s32)data_02003688);
    sub_0224b9dc(1, 1);
    sub_0224b9dc(0, 0x14);

    if (data_02253B14[0x1d] == 2) {
        sub_02233aec(0, 0);
        sub_02233b00(data_022350F8);
    } else {
        switch (data_02253B10) {
        case 0:
        case 1:
        case 2:
            sub_02233aec(2, 0);
            e = sub_02244ca8();
            if (e[0xe7] == 0xff) {
                sub_02233b00(data_02241A08);
            } else {
                sub_02233ab0(0, 0);
                sub_0223c338(0);
                sub_02233b00(data_0223E890);
            }
            break;
        case 3:
            sub_02233aec(2, 1);
            sub_02233b00(data_02242B60);
            break;
        }
    }
    func_0224BAD4((void *)&data_02253B14);
}