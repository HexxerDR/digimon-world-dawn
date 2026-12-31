#include "types.h"

typedef struct Ov03Lt14C5B8 {
    u8 pad0[0x38];
    s32 w38;
    u8 pad3c[0x42 - 0x3c];
    u8 b42;
    u8 pad43[0x47 - 0x43];
    u8 b47;
} Ov03Lt14C5B8;

extern u8 *data_02253AF4;
extern u8 data_02253AE4;
extern u8 data_02253AEC;
extern u16 data_02253AF0;
extern u8 data_0223CC2C[];
extern u8 data_0223CB80[];

u8 *sub_02244ca8(void);
void sub_02244d90(s32);
void sub_0223d8d0(void);
void sub_02243a88(s32);
void sub_0223ca04(void);
void sub_0223c938(void);
s32 sub_0224cd08(s32, void *, s32, s32);

#define OBJ ((Ov03Lt14C5B8 *)data_02253AF4)

void func_ov03_0223C5B8(s32 a)
{
    u8 *p2;
    u8 s;
    s32 r4;

    p2 = sub_02244ca8();
    s = data_02253AE4;
    r4 = 0;

    if (s == 8 && p2[0xf5] == 0) {
        if (a == 0) {
            return;
        }
        if (a == 2) {
            return;
        }
    }

    switch (s) {
    case 0:
        if (a == 1) {
            data_02253AE4 = 0xb;
        } else if (a == 3) {
            data_02253AEC++;
        } else {
            r4 = 2;
        }
        break;
    case 10:
        if (a == 1) {
            data_02253AEC--;
        } else if (a == 3) {
            data_02253AE4 = OBJ->b42;
        } else {
            r4 = 2;
        }
        break;
    case 11:
        if (a == 1) {
            if (OBJ->b47 != 0) {
                return;
            }
            sub_02244d90(9);
            OBJ->b47 = 1;
            return;
        }
        if (a != 3) {
            r4 = 2;
            break;
        }
        data_02253AE4 = 0;
        data_02253AEC = 0;
        data_02253AF0 = 0;
        sub_0223d8d0();
        sub_02243a88(0);
        break;
    case 12:
    case 13:
        OBJ->b42 = s;
        if (a == 1) {
            data_02253AE4 = 0xa;
            data_02253AEC = 3;
            data_02253AF0 = 0x91;
            sub_0223d8d0();
            sub_02243a88(0x37);
            break;
        }
        if (a == 3) {
            if (OBJ->b47 != 0) {
                return;
            }
            sub_02244d90(9);
            OBJ->b47 = 1;
            return;
        }
        if (s == 12) {
            data_02253AE4 = 0xd;
        } else {
            data_02253AE4 = 0xc;
        }
        break;
    default:
        if (a == 1) {
            if (data_02253AEC != 0) {
                data_02253AEC--;
                break;
            }
            sub_02244d90(0x13);
            OBJ->w38 = sub_0224cd08(0, data_0223CC2C, 0, 0x78);
            return;
        }
        if (a == 3) {
            if (data_02253AEC < 3) {
                data_02253AEC++;
                break;
            }
            sub_02244d90(0x13);
            OBJ->w38 = sub_0224cd08(0, data_0223CB80, 0, 0x78);
            return;
        }
        r4 = 2;
        if (s == 2) {
            data_02253AE4 = 3;
        } else if (s == 3) {
            data_02253AE4 = 2;
        } else if (s == 7) {
            data_02253AE4 = 8;
        } else if (s == 8) {
            data_02253AE4 = 7;
        } else {
            break;
        }
        sub_02244d90(8);
        sub_0223ca04();
        break;
    }
    if (r4 == 2) {
        return;
    }
    sub_02244d90(8);
    if (r4 != 0) {
        return;
    }
    sub_0223c938();
}