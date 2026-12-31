#include "types.h"
#include "ov03_hb.h"

extern s32 data_02253A54;
extern u8 data_02253A50;
extern void (*data_02253A5C)(void);
extern u8 data_02234954[];
extern s32 sub_02233f54(s32, u32);
extern void sub_02233e84(void);
extern void sub_02233b68(void);
extern void sub_02244de4(void);
extern void sub_02233b00(void *);
extern void sub_0224c1ec(void);
extern void sub_0224cd24(s32);
extern void sub_0224bc00(void);
extern void sub_0224c924(void);
extern void sub_02006c00(void);
extern void sub_02233b10(void);

s32 func_ov03_02233FD8(s32 a, s32 b, s32 c)
{
    data_02253A54 = a;
    if (sub_02233f54(b, c) == 0) {
        return -1;
    }
    data_02253A50 = 0;
    sub_02233e84();
    sub_02233b68();
    sub_02244de4();
    sub_02233b00(data_02234954);
    do {
        sub_0224c1ec();
        data_02253A5C();
        sub_0224cd24(0);
        sub_0224bc00();
        sub_0224c924();
        sub_02006c00();
    } while (data_02253A50 == 0);
    sub_02233b10();
    return 0;
}
