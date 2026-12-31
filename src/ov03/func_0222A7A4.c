#include "types.h"

extern u8 data_0225230C[];
extern s32 func_ov03_0222ACA8(void);
extern s32 func_020058A0(void *queue, s32 *msg, s32 flags);

/* Thumb. Waits for one message on the queue at 0x0225230C after the state check: message 14 gives 0, any other -1.
   Every message ends the wait; the flag and loop are the ones of the siblings 0x0222A7E0 and 0x0222A614. */
s32 func_ov03_0222A7A4(void)
{
    s32 loop = 1;
    s32 result = -1;
    s32 msg;

    if (func_ov03_0222ACA8() != 0) {
        do {
            func_020058A0(data_0225230C, &msg, 1);
            if (msg == 14) {
                loop = 0;
                result = 0;
            } else {
                loop = 0;
            }
        } while (loop);
    }
    return result;
}
