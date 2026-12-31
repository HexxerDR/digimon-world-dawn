#include "types.h"

// name in pokediamond's asm: ov13_02230180 (template button, shape 0.73, used only as a loose guide)

s32 sub_0222f858(void);
s32 sub_02233a60(void);
s32 sub_02233a78(void);
void sub_02244d90(s32);
void sub_0222f7c8(void);
void sub_02233b00(void *);
s32 sub_02244850(s32);
void sub_0222f824(s32);
void sub_02246a40(s32, s32, s32, s32, s32);
void sub_022406e8(void);
void sub_02244768(s32);
void sub_0224045c(void);

extern u8 *data_02253B14;
extern u8 data_02253B10;
extern u8 data_02234840[];
extern u8 data_02240C80[];
extern u8 data_02240570[];
extern s8 data_0224FF28[];

void func_ov03_02240CC4(void)
{
    s32 r4;
    u32 v;
    s32 r;

    switch (sub_0222f858()) {
    case 0:
        switch (sub_02233a60()) {
        case 0:
            sub_02244d90(7);
            data_02253B14[0x1d] = 2;
            break;
        case 1:
            sub_0222f7c8();
            sub_02233b00(data_02234840);
            return;
        }
        break;

    case 1:
        data_02253B14[0x1d] = 1;
        v = data_02253B10;
        if (v >= 4) {
            r4 = v - 4;
            if (sub_02244850(r4) == 0xff) {
                sub_02244d90(9);
                sub_0222f824(-1);
                return;
            }
            sub_02244d90(6);
            r = sub_02233a78();
            sub_02246a40(0x46, 0, 1, data_0224FF28[r], r4 + 1);
            sub_022406e8();
            sub_0222f7c8();
            sub_02233b00(data_02240570);
            return;
        }
        if (v <= 2) {
            sub_02244768(v);
        }
        sub_02244d90(6);
        sub_0224045c();
        break;

    default:
        return;
    }
    sub_02233b00(data_02240C80);
}
