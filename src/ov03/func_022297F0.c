#include "types.h"

/* Thumb, Wi-Fi setup utility (pokediamond auto name ov13_02218CAC): the connection-test state machine.
   Brings the link up (two retry loops), opens a UDP socket bound to 192.168.11.101:22416, then sends a
   request, waits with select and receives the answer until the handler reports done (100) or an error;
   mode 1 / 2 answers rebuild the link with the DHCP-assigned address. Called from func_ov03_0222A2DC. */

typedef struct {
    u8 pad_00[0x106];
    s16 a;              /* 0x106 */
    s16 b;              /* 0x108 */
    s16 c;              /* 0x10a */
    s16 d;              /* 0x10c */
    s16 e;              /* 0x10e */
    u8 mac[6];          /* 0x110 */
    u8 error;           /* 0x116 */
} Setup_022297F0;

typedef struct {
    s32 f0;
    s32 f4;
    s32 flags;          /* 0x08 */
    s32 fc;
    u32 ip;             /* 0x10 */
    u32 mask;           /* 0x14 */
    s8 dhcp;            /* 0x18 */
    u8 f19;
} Link_0225154C;

typedef struct {
    s32 sock;
    s32 len;
    s32 f8;
    u8 data[0x5ec];
} RecvBuf_022297F0;

typedef struct {
    u8 len;
    u8 family;
    u16 port;
    u32 addr;
} SockAddr_022297F0;

typedef struct {
    s32 sec;
    s32 usec;
} TimeVal_022297F0;

typedef struct {
    u32 gw;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 ip;
} Dest_022297F0;

typedef struct {
    s16 count;
    s16 time;
} Retry_022297F0;

extern Link_0225154C data_0225154C;
extern s32 *data_02251524;
extern s32 *data_0225152C;
extern RecvBuf_022297F0 *data_02251534;
extern s32 data_022502A4;

extern void func_ov03_02228004(void *dst, s32 val, s32 n);
extern void func_ov03_02229744(Setup_022297F0 *p);
extern void func_ov03_02229738(s32 code);
extern void func_ov03_02229798(void);
extern s32 func_ov03_022293B4(s32 x);
extern void func_ov03_0222A3E4(void);
extern s32 func_ov03_0222A614(s32 **slot);
extern s32 func_ov03_02229470(s32 *list);
extern void func_ov03_0222A428(s32 ms);
extern s32 func_ov03_02229424(void *p);
extern s32 *func_ov03_0222A3F8(s32 size);
extern s32 func_ov03_0222A430(void *p, s32 *state);
extern s32 func_ov03_02228074(u32 ip, u32 mask, u32 gw);
extern void func_ov03_022293EC(s32 n, void *dst, void *src);
extern s32 func_ov03_02227F78(s32 domain, s32 type, s32 proto);
extern s32 func_ov03_02227F80(s32 sock, s32 level, s32 opt, void *val, s32 len);
extern u32 func_ov03_02227F2C(u32 x);
extern u16 func_ov03_02227F14(u16 x);
extern s32 func_ov03_02227F6C(s32 sock, void *addr, s32 len);
extern void func_ov03_02227F64(s32 sock);
extern s32 func_ov03_02228048(void);
extern u32 func_ov03_022297D0(u32 a, u32 b);
extern s32 func_ov03_02228964(s32 mode, void *dst, void *mac, s32 sock);
extern void func_ov03_02227E28(void *fds);
extern void func_ov03_02227E20(s32 sock, void *fds);
extern s32 func_ov03_02227F9C(s32 n, void *rfds, void *wfds, void *efds, TimeVal_022297F0 *tv);
extern s32 func_ov03_02227FE8(s32 sock, void *buf, s32 len, s32 flags, void *from, s32 *fromlen);
extern u16 func_ov03_02227EC4(u16 x);
extern s32 func_ov03_022292F8(s32 mode, RecvBuf_022297F0 *buf, s32 *retry, void *mac, s32 sock);
extern s32 func_ov03_0222972C(void);
extern s32 func_ov03_0222951C(Setup_022297F0 *p);

#define FAIL(code)                  \
    do {                            \
        p->error = (code);          \
        func_ov03_02229798();       \
        return -1;                  \
    } while (0)


s32 func_ov03_022297F0(Setup_022297F0 *p)
{
    Retry_022297F0 scan = { -1, -1 };
    Retry_022297F0 send = { 0, 0 };
    s16 timeout;
    s32 r;
    s32 one = 1;
    s32 retry;
    s32 mode = 0;
    s32 ret;
    s32 result;
    u8 from[8];
    s32 fromlen;
    u8 fds[8];
    TimeVal_022297F0 tv;
    s16 i;
    u8 mac[0x18];
    s32 r2;
    u8 ap[0x3c];
    SockAddr_022297F0 addr;
    u32 ip;
    Dest_022297F0 dst;
    RecvBuf_022297F0 *buf;

    retry = 0;
    ip = 0;
    func_ov03_02228004(mac, 0, 0x18);
    scan.count = p->a;
    if (scan.count == -1) {
        scan.count = 10;
    }
    send.count = p->c;
    if (send.count == -1) {
        send.count = 10;
    }
    scan.time = p->b;
    if (scan.time == -1) {
        scan.time = 100;
    }
    send.time = p->d;
    if (send.time == -1) {
        send.time = 100;
    }
    timeout = p->e;
    if (timeout == -1) {
        timeout = 2000;
    }
    func_ov03_02229744(p);
    if ((data_0225154C.flags & 1) != 1) {
        func_ov03_02229738(0x13);
        FAIL(0xf);
    }

    i = 0;
    func_ov03_022293B4(0);
    for (;;) {
        if (data_02251524 != 0) {
            func_ov03_0222A3E4();
            data_02251524 = 0;
        }
        if (func_ov03_0222A614(&data_02251524) == -1) {
            FAIL(0xf);
        }
        r = func_ov03_02229470(data_02251524);
        if (r == 4) {
            FAIL(2);
        }
        if (r == 0) {
            break;
        }
        if (i >= scan.count) {
            FAIL(1);
        }
        func_ov03_0222A428(scan.time);
        i++;
    }
    func_ov03_022293B4(1);
    func_ov03_02228004(ap, 0, 0x3c);
    if (func_ov03_02229424(ap) != 0) {
        FAIL(0xf);
    }
    data_0225152C = func_ov03_0222A3F8(0x58);
    if (data_0225152C == 0) {
        FAIL(0xf);
    }
    func_ov03_02228004(data_0225152C, 0, 0x58);
    for (i = 0; i < scan.count; i++) {
        r = func_ov03_0222A430(ap, data_0225152C);
        if (r == -1) {
            FAIL(0xf);
        }
        if (r == 0) {
            if (r != 0 || *data_0225152C == 1) {
                break;
            }
        }
        func_ov03_0222A428(scan.time);
    }
    if (i == scan.count) {
        FAIL(0xf);
    }
    if (func_ov03_02228074(0xc0a80b65, 0xffffff00, 0xc0a80b65) != 0) {
        func_ov03_02229738(0xc);
        FAIL(0xf);
    }
    func_ov03_02229798();
    func_ov03_022293EC(3, mac, p->mac);
    data_022502A4 = func_ov03_02227F78(2, 2, 0);
    if (data_022502A4 < 0) {
        FAIL(0xf);
    }
    if (func_ov03_02227F80(data_022502A4, 0xffff, 1, &one, 4) < 0) {
        func_ov03_02229738(0xb);
        FAIL(0xf);
    }
    func_ov03_02228004(&addr, 0, 8);
    addr.family = 2;
    addr.addr = func_ov03_02227F2C(0xc0a80b65);
    addr.port = func_ov03_02227F14(0x5790);
    if (func_ov03_02227F6C(data_022502A4, &addr, 8) < 0) {
        FAIL(0xf);
    }

    for (;;) {
        buf = data_02251534;
        func_ov03_02228004(&dst, 0, 0x14);
        dst.ip = 0xc0a80b65;
        dst.gw = 0xc0a80b01;
        for (;;) {
        if (mode == 1 && data_0225154C.dhcp != 1) {
            if (data_022502A4 != -1) {
                func_ov03_02227F64(data_022502A4);
            }
            data_022502A4 = -1;
            if (func_ov03_02228048() != 0) {
                FAIL(0xf);
            }
            data_02251524 = func_ov03_0222A3F8(0x58);
            if (data_02251524 == 0) {
                FAIL(0xf);
            }
            for (;;) {
                if (data_02251524 != 0) {
                    func_ov03_0222A3E4();
                    data_02251524 = 0;
                }
                r2 = func_ov03_0222A614(&data_02251524);
                if (r2 == -1) {
                    FAIL(0xf);
                }
                r = func_ov03_02229470(data_02251524);
                if (r == 4) {
                    FAIL(2);
                }
                if (r == 0) {
                    break;
                }
                if (i >= scan.count) {
                    FAIL(1);
                }
                func_ov03_0222A428(scan.time);
                i++;
            }
            if (r2 == -1) {
                FAIL(0xf);
            }
            data_0225152C = func_ov03_0222A3F8(0x58);
            if (data_0225152C == 0) {
                FAIL(0xf);
            }
            func_ov03_02228004(data_0225152C, 0, 0x58);
            for (i = 0; i < scan.count; i++) {
                r = func_ov03_0222A430(ap, data_0225152C);
                if (r == -1) {
                    FAIL(0xf);
                }
                if (r == 0) {
                    if (r != 0 || *data_0225152C == 1) {
                        break;
                    }
                }
                func_ov03_0222A428(scan.time);
            }
            if (i == scan.count) {
                FAIL(0xf);
            }
            ip = func_ov03_022297D0(data_0225154C.ip, data_0225154C.mask);
            if (func_ov03_02228074(ip, data_0225154C.mask, ip) != 0) {
                func_ov03_02229738(0xc);
                FAIL(0xf);
            }
            data_0225154C.dhcp = 1;
            func_ov03_02229798();
            data_022502A4 = func_ov03_02227F78(2, 2, 0);
            if (data_022502A4 < 0) {
                FAIL(0xf);
            }
            if (func_ov03_02227F80(data_022502A4, 0xffff, 1, &one, 4) < 0) {
                func_ov03_02229738(0xb);
                FAIL(0xf);
            }
            func_ov03_02228004(&addr, 0, 8);
            addr.family = 2;
            addr.addr = func_ov03_02227F2C(ip);
            addr.port = func_ov03_02227F14(0x5790);
            if (func_ov03_02227F6C(data_022502A4, &addr, 8) < 0) {
                FAIL(0xf);
            }
        }
        if (func_ov03_02228964(mode, &dst, mac, data_022502A4) == -1) {
            func_ov03_02229738(mode + 0x1000);
            FAIL(0xf);
        }
        func_ov03_02228004(buf, 0, 0x5f8);
        func_ov03_02227E28(fds);
        func_ov03_02227E20(data_022502A4, fds);
        tv.sec = timeout / 1000;
        tv.usec = timeout % 1000 * 1000;
        if (func_ov03_02227F9C(data_022502A4 + 1, fds, 0, 0, &tv) > 0) {
            break;
        }
            retry++;
            if (retry > send.count) {
                if (mode == 0) {
                    func_ov03_02229738(0xf);
                } else if (mode == 1) {
                    func_ov03_02229738(0x10);
                } else {
                    func_ov03_02229738(0x11);
                }
                result = -1;
                goto end;
            }
            func_ov03_0222A428(send.time);
        }
        fromlen = 8;
        r = func_ov03_02227FE8(data_022502A4, buf->data, 0x5dc, 0, from, &fromlen);
        buf->sock = data_022502A4;
        buf->len = func_ov03_02227EC4(r);
        ret = func_ov03_022292F8(mode, buf, &retry, mac, data_022502A4);
        if (ret == 100) {
            result = 0;
            break;
        }
        if (ret == -1) {
            result = -1;
            break;
        }
        if (mode != ret) {
        if (ret == 2) {
            if (data_022502A4 != -1) {
                func_ov03_02227F64(data_022502A4);
            }
            data_022502A4 = -1;
            if (func_ov03_02228048() != 0) {
                FAIL(0xf);
            }
            i = 0;
            func_ov03_022293B4(4);
            for (;;) {
                if (data_02251524 != 0) {
                    func_ov03_0222A3E4();
                    data_02251524 = 0;
                }
                if (func_ov03_0222A614(&data_02251524) == -1) {
                    FAIL(0xf);
                }
                r = func_ov03_02229470(data_02251524);
                if (r == 4) {
                    FAIL(2);
                }
                if (r == 0) {
                    break;
                }
                if (i >= scan.count) {
                    FAIL(1);
                }
                func_ov03_0222A428(scan.time);
                i++;
            }
            data_0225152C = func_ov03_0222A3F8(0x58);
            if (data_0225152C == 0) {
                FAIL(0xf);
            }
            func_ov03_02228004(data_0225152C, 0, 0x58);
            for (i = 0; i < scan.count; i++) {
                r = func_ov03_0222A430(ap, data_0225152C);
                if (r == -1) {
                    FAIL(0xf);
                }
                if (r == 0) {
                    if (r != 0 || *data_0225152C == 1) {
                        break;
                    }
                }
                func_ov03_0222A428(scan.time);
            }
            if (i == scan.count) {
                FAIL(0xf);
            }
            if (func_ov03_02228074(ip, data_0225154C.mask, ip) != 0) {
                func_ov03_02229738(0xc);
                FAIL(0xf);
            }
            func_ov03_02229798();
            data_022502A4 = func_ov03_02227F78(2, 2, 0);
            if (data_022502A4 < 0) {
                FAIL(0xf);
            }
            if (func_ov03_02227F80(data_022502A4, 0xffff, 1, &one, 4) < 0) {
                func_ov03_02229738(0xb);
                FAIL(0xf);
            }
            func_ov03_02228004(&addr, 0, 8);
            addr.family = 2;
            addr.addr = func_ov03_02227F2C(ip);
            addr.port = func_ov03_02227F14(0x5790);
            if (func_ov03_02227F6C(data_022502A4, &addr, 8) < 0) {
                FAIL(0xf);
            }
        }
            mode = ret;
            continue;
        }
        mode = ret;
        if (retry > send.count) {
            if (mode == 0) {
                func_ov03_02229738(0xf);
            } else if (mode == 1) {
                func_ov03_02229738(0x10);
            } else {
                func_ov03_02229738(0x11);
            }
            result = -1;
            break;
        }
        func_ov03_0222A428(send.time);
    }

end:
    if (data_022502A4 != -1) {
        func_ov03_02227F64(data_022502A4);
    }
    data_022502A4 = -1;
    if (func_ov03_02228048() != 0) {
        FAIL(0xf);
    }
    if (result != 0) {
        u8 code;

        switch (func_ov03_0222972C()) {
        case 15:
            code = 3;
            break;
        case 16:
            code = 4;
            break;
        case 17:
            code = 5;
            break;
        case 20:
            code = 7;
            break;
        case 21:
            code = 8;
            break;
        default:
            code = 0xf;
            break;
        }
        FAIL(code);
    }
    if (func_ov03_0222951C(p) != 0) {
        FAIL(6);
    }
    return 0;
}
