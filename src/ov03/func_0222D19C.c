#include "types.h"

// Wi-Fi setup utility: UDP request/answer thread (socket on port 0x1e6, state machine polled every 500 ms;
// Thumb)

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} SOCSockAddrIn;

typedef struct {
    u8 b[8];
} Ov03Blob8;

extern s32 data_022524CC;
extern s32 data_022524E8;
extern u32 data_02250358;
extern u8 data_0225255C[];
extern u8 data_022531E4[];
extern u8 data_02252500[];
extern s32 data_022524C4;
extern u8 data_022529E4[];
extern u8 data_02252584[];
extern u8 data_0225258C[];
extern s32 data_022524E4;
extern u32 data_02252790[0x95];
extern s8 data_02252890[];
extern u8 data_022524B0;
extern s32 data_022524C0;

void func_02004B48(s32 ms);
s32 func_ov03_0222DFBC(void);
void func_ov03_0222B2BC(void);
s32 func_ov03_0222E4E4(void);
s32 func_0208E110(s32, s32, s32);
s32 func_0208E0E4(s32, SOCSockAddrIn *);
u32 func_ov03_0222B5D4(void);
void func_0208DEF8(s32);
void func_ov03_0222D9E8(u8 *, SOCSockAddrIn *);
s32 func_0208DFC0(s32, u8 *, s32, s32, SOCSockAddrIn *);
s32 func_ov03_0222DC18(u8 *, u8 *);
s32 func_ov03_0222DB14(u8 *);
void func_ov03_0222DF4C(s32, SOCSockAddrIn *, u8 *, s32);
s32 func_ov03_0222DBB8(u8 *, s32, u8 *, u8 *);
u8 *func_ov03_0222DE50(u8 *, s32 *, s32 *);
void func_ov03_0222B5F8(u8 *, void *, s32);
s32 func_ov03_0222DCF8(u8 *, s32, u8 *, s32);
s32 func_ov03_0222DD8C(u8 *, s32, u8 *, s32, u8 *);
s32 func_ov03_0222D81C(u8 *);
s32 func_ov03_0222E884(void);
s32 func_ov03_0222D5B8(void);

s32 func_ov03_0222D19C(void)
{
    s32 result;
    s32 retry;
    s32 done;
    s32 sock;
    u32 time;
    u8 *p;
    SOCSockAddrIn addr;
    SOCSockAddrIn from;
    s32 type;
    s32 len;
    u32 now;

    sock = 0;
    result = -5;
    time = 0;
    retry = 0;
    done = 0;
    data_022524CC = 1;
    while (!done && !data_022524C0) {
        func_02004B48(500);
        switch (data_022524CC) {
        case 0:
            break;
        case 1:
            result = func_ov03_0222DFBC();
            if (result != 1) {
                done = 1;
                break;
            }
            data_022524E8 = 3;
            func_ov03_0222B2BC();
            data_022524CC = 2;
            break;
        case 2:
            result = func_ov03_0222E4E4();
            if (result != 1) {
                done = 1;
                break;
            }
            data_022524CC = 3;
            break;
        case 3:
            sock = func_0208E110(2, 2, 0);
            if (sock < 0) {
                result = -2;
                done = 1;
                break;
            }
            __clear(&addr, sizeof(addr));
            addr.len = 8;
            addr.family = 2;
            addr.port = 0x1e6;
            addr.addr = 0;
            result = func_0208E0E4(sock, &addr);
            if (result < 0) {
                result = -2;
                done = 1;
                break;
            }
            data_022524CC = 4;
            break;
        case 4:
            if (func_ov03_0222B5D4() >= data_02250358) {
                func_0208DEF8(sock);
                result = -3;
                done = 1;
                break;
            }
            from.len = 8;
            func_ov03_0222D9E8(data_0225255C, &from);
            if (func_0208DFC0(sock, data_022531E4, 0x800, 4, &from) > 0) {
                if (func_ov03_0222DC18(data_022531E4, data_02252500) != 0) {
                    data_02250358 = func_ov03_0222B5D4() + 30000;
                    data_022524CC = 5;
                    data_022524E8 = 4;
                    func_ov03_0222B2BC();
                }
            }
            break;
        case 5:
            data_022524C4 = func_ov03_0222DB14(data_022531E4);
            func_ov03_0222DF4C(sock, &from, data_022531E4, data_022524C4);
            time = func_ov03_0222B5D4();
            data_022524CC = 6;
            break;
        case 6:
            if (func_ov03_0222B5D4() >= data_02250358) {
                func_0208DEF8(sock);
                result = -4;
                done = 1;
                break;
            }
            if (func_0208DFC0(sock, data_022531E4, 0x800, 4, &from) > 0 &&
                func_ov03_0222DBB8(data_022531E4, 3, data_022529E4, data_0225255C) != 0) {
                p = func_ov03_0222DE50(data_022529E4, &type, &len);
                if (type == 0x101) {
                    now = func_ov03_0222B5D4();
                    *(Ov03Blob8 *)data_02252584 = *(Ov03Blob8 *)p;
                    func_ov03_0222B5F8(data_0225258C, &now, 4);
                    retry = 0;
                    data_022524CC = 7;
                    data_022524E8 = 5;
                    data_02250358 = -1;
                    func_ov03_0222B2BC();
                }
            } else if (func_ov03_0222B5D4() >= time + 1000) {
                data_022524CC = 5;
            }
            break;
        case 7:
            data_022524E4 = func_ov03_0222DCF8(data_022529E4, 0x102, data_0225258C, 8);
            data_022524C4 = func_ov03_0222DD8C(data_022531E4, 4, data_022529E4, data_022524E4, data_0225255C);
            func_ov03_0222DF4C(sock, &from, data_022531E4, data_022524C4);
            time = func_ov03_0222B5D4();
            __clear(data_02252790, sizeof(data_02252790));
            data_022524CC = 8;
            break;
        case 8:
            if (func_0208DFC0(sock, data_022531E4, 0x800, 4, &from) > 0) {
                data_022524E4 = func_ov03_0222DBB8(data_022531E4, 5, data_022529E4, data_02252584);
                if (data_022524E4 != 0 && func_ov03_0222D81C(data_022529E4) != 0) {
                    if (data_02252890[0] != 0) {
                        data_022524B0 = 1;
                    } else {
                        data_022524B0 = 0;
                    }
                    retry = 0;
                    data_022524CC = 9;
                    break;
                }
            }
            if (func_ov03_0222B5D4() >= time + 1000) {
                if (++retry >= 10) {
                    func_0208DEF8(sock);
                    result = -2;
                    done = 1;
                } else {
                    data_022524CC = 7;
                }
            }
            break;
        case 9:
            data_022524E4 = func_ov03_0222DCF8(data_022529E4, 0x301, &data_022524B0, 1);
            data_022524C4 = func_ov03_0222DD8C(data_022531E4, 6, data_022529E4, data_022524E4, data_02252584);
            if (func_ov03_0222E884() != 7) {
                time = func_ov03_0222B5D4() + 1000;
                retry = 10;
                data_022524CC = 10;
                break;
            }
            func_ov03_0222DF4C(sock, &from, data_022531E4, data_022524C4);
            time = func_ov03_0222B5D4();
            data_022524CC = 10;
            break;
        case 10:
            if (func_ov03_0222B5D4() < time + 1000) {
                break;
            }
            if (++retry >= 10) {
                done = 1;
                result = func_ov03_0222D5B8();
            } else {
                data_022524CC = 9;
            }
            break;
        }
    }
    if (sock != 0) {
        func_0208DEF8(sock);
    }
    if (data_022524C0) {
        result = -8;
    }
    return result;
}
