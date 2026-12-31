#include "types.h"

// Thumb. Waits on the message queue at 0x0225230C until a final message: 20 runs the callback stored at
// 0x022522F8 with its argument and returns 0; 4 and 5 keep waiting; anything else returns -1. Clears the
// callback afterwards with interrupts disabled.

typedef void (*Callback)(void *);

extern Callback data_022522F8;
extern void *data_022522F4;
extern s32 data_022522EC;
extern u8 data_0225230C[];
extern s32 func_0222AC40(void);
extern s32 func_020058a0(void *queue, s32 *msg, s32 flags);
extern s32 func_02006B84(void);
extern void func_02006B98(s32 v);

s32 func_ov03_0222A7E0(void)
{
    s32 loop = 1;
    s32 result = -1;
    s32 msg;
    s32 enabled;

    if (data_022522F8 == NULL) {
        return result;
    }
    if (func_0222AC40() == 0) {
        return -1;
    }
    do {
        func_020058a0(data_0225230C, &msg, 1);
        switch (msg) {
        case 20:
            loop = 0;
            result = 0;
            data_022522F8(data_022522F4);
            break;
        case 4:
        case 5:
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        default:
            loop = 0;
            break;
        }
    } while (loop);
    enabled = func_02006B84();
    data_022522EC = 0;
    data_022522F8 = NULL;
    func_02006B98(enabled);
    return result;
}
