#include "types.h"

/* Thumb. Starts the work area at 0x0225250C[0x022524C8], arms a timeout alarm, then polls the event queue
   (func_0222E7A8) until it reports done (12), a cancel (0x022524C0) or the time limit; returns 1 on success.
   Name in the ROM listing only. */
typedef struct Alarm_0222E4E4 {
    u8 data[0x2c];
} Alarm_0222E4E4;

typedef struct Slot_0222E4E4 {
    u8 data[0xc0];
} Slot_0222E4E4;

extern Slot_0222E4E4 *data_0225250C;
extern s32 data_022524C8;
extern u32 data_02250358;
extern s32 data_022524C0;
extern s32 data_022524D0;
extern s32 data_022524D4;
extern u8 data_022503BC[];

s32 func_0222E988(Slot_0222E4E4 *p, s32 a, s32 b);
void sub_020069ec(Alarm_0222E4E4 *alarm);
void sub_02006834(Alarm_0222E4E4 *alarm, unsigned long long tick, void *handler, void *arg);
void sub_0200679c(Alarm_0222E4E4 *alarm);
u32 sub_0222b5d4(void);
s32 func_0222E7A8(void);
void sub_02004b48(s32 v);
s32 sub_0208da00(void *p);
void func_0222E760(void *arg);

s32 func_ov03_0222E4E4(void)
{
    s32 running = 1;
    s32 result = -2;
    Slot_0222E4E4 *p = &data_0225250C[data_022524C8];
    Alarm_0222E4E4 alarm;
    s32 ev;

    if (p == NULL) {
        return 0;
    }
    if (func_0222E988(p, 0, 0x30000) == 0) {
        return -2;
    }
    sub_020069ec(&alarm);
    sub_02006834(&alarm, 0x3FEC42, (void *)func_0222E760, (void *)0x12);
    do {
        if (sub_0222b5d4() >= data_02250358) {
            result = -3;
            break;
        }
        if (data_022524C0 != 0) {
            result = -8;
            break;
        }
        sub_02004b48(10);
        while ((ev = func_0222E7A8()) != 0) {
            switch (ev) {
            case 4:
            case 5:
            case 18:
            case 19:
                break;
            case 12:
                running = 0;
                result = 1;
                break;
            case 13:
                if (data_022524C0 != 0) {
                    running = 0;
                    result = -8;
                } else if (func_0222E988(p, 0, 0x30000) == 0) {
                    return result;
                }
                break;
            default:
                running = 0;
                break;
            }
        }
    } while (running);
    sub_0200679c(&alarm);
    while (func_0222E7A8() != 0) {
    }
    if (result > 0) {
        data_022524D0 = 1;
        if (sub_0208da00(data_022503BC) < 0) {
            result = -2;
        } else {
            data_022524D4 = 1;
        }
    }
    return result;
}