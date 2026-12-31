#include "types.h"

// Scene-state step for the access point list: reads the scene flags and dispatches on the current entry.
// Name in pokediamond's asm: unknown in this file; newer dwcutilui template not found (decompiled from the listing).

typedef struct {
    u8 *entries;
    u8 pad04[0x34];
    u32 f38;
    u8 pad3c[0x52 - 0x3c];
    u8 b52;
    u8 b53;
    u8 b54;
    u8 b55;
    u8 b56;
    u8 b57;
} Ov03Ap;

extern Ov03Ap *data_02253AD4;
extern u8 data_02253ACC;
extern u16 data_02253AD0;
extern u8 data_022395EC[];
extern u8 data_02238A8C[];

s32 sub_0222f858(void);
void sub_02244d90(s32);
void sub_02238ac4(void);
s32 sub_02000d98(s32, s32);
void sub_02243a58(void);
void sub_0222f7c8(void);
void sub_02246a40(s32, s32, s32, s32, s32);
void sub_02233b00(void *);

void func_ov03_02239614(void) {
    s32 r;
    s32 idx;

    if (data_02253AD4->f38 != 0) {
        return;
    }
    if (data_02253AD4->b57 != 0) {
        return;
    }
    r = sub_0222f858();
    switch (r) {
    case 0:
        sub_02244d90(7);
        break;
    case 1:
        if (data_02253ACC == 4) {
            data_02253AD4->b54 = 1;
            sub_02244d90(6);
            sub_02238ac4();
            break;
        }
        r = sub_02000d98(data_02253AD0, 0x1c);
        idx = data_02253ACC + r;
        if ((data_02253AD4->entries + idx * 0x2a)[0x28] == 2) {
            sub_02244d90(9);
            sub_02243a58();
            sub_0222f7c8();
            sub_02246a40(0xe, 1, 1, -1, 0);
            sub_02233b00(data_02238A8C);
            return;
        }
        data_02253AD4->b54 = 1;
        data_02253AD4->b52 = idx;
        sub_02244d90(6);
        break;
    default:
        return;
    }
    sub_02233b00(data_022395EC);
}
