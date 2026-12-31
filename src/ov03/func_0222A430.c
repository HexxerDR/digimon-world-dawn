#include "types.h"

/* Wi-Fi setup utility (Thumb): connect request + message loop with an 8 s alarm (no library template) */
typedef struct {
    u8 kind;
    u8 zero;
    u8 data[0x5e];
} ReqBuf;

typedef struct {
    s32 f0;
    u8 f4[0x20];
    s32 f24;
    s32 f28;
    u8 f2c[1];
} ConnParam;

typedef struct {
    u8 b[0x30];
} OSAlarm;

extern ReqBuf data_0225232C;
extern u8 data_022523A0[];
extern u8 data_0225230C[];

void sub_02007528(void *, s32, s32);
void sub_020075bc(void *, void *, s32);
void sub_02084f54(void);
s32 sub_0222ad2c(s32, void *, s32, s32);
void sub_020069ec(OSAlarm *);
void sub_02006834(OSAlarm *, unsigned long long,void (*)(void *), void *);
void sub_0200679c(OSAlarm *);
s32 sub_020058a0(void *, s32 *, s32);
s32 sub_0222ae40(void *, s32);
void sub_0222a9c4(ConnParam *, void *);
s32 sub_0222ab90(void *, ReqBuf *, s32);
void sub_0222a9b4(s32, void *, s32);
void func_ov03_0222A98C(void *);

s32 func_ov03_0222A430(ConnParam *p, s32 arg)
{
    s32 loop = 1;
    s32 result;
    s32 retries;
    s32 started = 0;
    s32 mode;
    s32 msg;
    OSAlarm alarm;

    result = -1;
    if (p->f24 == 0) {
        mode = 0x80000;
    } else if (p->f24 == 1) {
        mode = 0xc0000;
    }
    sub_02007528(&data_0225232C, 0, 0x60);
    if (p->f28 == 5) {
        data_0225232C.kind = 1;
    } else if (p->f28 == 0xd) {
        data_0225232C.kind = 2;
    } else if (p->f28 == 0x10) {
        data_0225232C.kind = 3;
    } else {
        return -1;
    }
    data_0225232C.zero = 0;
    sub_020075bc(p->f2c, data_0225232C.data, p->f28);
    sub_02084f54();
    if (sub_0222ad2c(0, p->f4, p->f0, 0x30bffe) != 0) {
        retries = 0;
        sub_020069ec(&alarm);
        sub_02006834(&alarm, 0x3fec42, func_ov03_0222A98C, (void *)0x12);
        mode |= 0x30000;
        do {
            sub_020058a0(data_0225230C, &msg, 1);
            switch (msg) {
            case 18:
                if (started == 0) {
                    loop = 0;
                }
                break;
            case 5:
                if (started == 0) {
                    sub_0200679c(&alarm);
                    if (sub_0222ae40(data_022523A0, 1) != 1) {
                        loop = 0;
                    } else {
                        sub_0222a9c4(p, data_022523A0);
                        if (sub_0222ab90(data_022523A0, &data_0225232C, mode) == 0) {
                            loop = 0;
                        } else {
                            started = 1;
                        }
                    }
                }
                break;
            case 10:
                sub_0222a9c4(p, data_022523A0);
                if (sub_0222ab90(data_022523A0, &data_0225232C, mode) == 0) {
                    loop = 0;
                }
                break;
            case 12:
                result = 0;
                loop = 0;
                break;
            case 13:
                if (++retries < 3) {
                    if (sub_0222ab90(data_022523A0, &data_0225232C, mode) == 0) {
                        loop = 0;
                    }
                } else {
                    loop = 0;
                }
                break;
            case 4:
            case 8:
            case 19:
                break;
            default:
                loop = 0;
                break;
            }
        } while (loop);
        sub_0200679c(&alarm);
        while (sub_020058a0(data_0225230C, &msg, 0) == 1) {
        }
    }
    sub_0222a9b4(arg, data_022523A0, result == 0);
    return result;
}
