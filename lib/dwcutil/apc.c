/* ov03_0222aa98: wrapper around the wireless connection manager WCM for the Wi-Fi setup (apc.c of Nintendo's DWC utility). Our own C.
 * THUMB code. One operation runs at a time: a state says which one, a callback is told how it ended.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_e.h"
#include "shared/arm9_lib_h.h"

enum {
    STATE_OFF,
    STATE_READY, /* the memory is laid out, the WCM is not started */
    STATE_CLEANING_UP,
    STATE_IDLE,
    STATE_STOPPING, /* on the way to idle */
    STATE_SEARCHING,
    STATE_SEARCH_STARTING,
    STATE_CONNECTED,
    STATE_CONNECTING
};

/* what the callback is told */
enum {
    EVENT_UNKNOWN = 1,
    EVENT_FAILED = 2,
    EVENT_FOUND_AP = 5,
    EVENT_STARTED = 6,
    EVENT_SEARCHING = 8,
    EVENT_SEARCH_FAILED = 9,
    EVENT_SEARCH_ENDED = 10,
    EVENT_END_SEARCH_FAILED = 11,
    EVENT_CONNECTED = 12,
    EVENT_CONNECT_FAILED = 13,
    EVENT_DISCONNECTED = 14,
    EVENT_DISCONNECT_FAILED = 15,
    EVENT_CLEANED_UP = 20
};

#define WCM_ACCEPTED 3
#define WCM_WORK_SIZE 0x2300
#define AP_SIZE 0xc0 /* description of an access point */
#define WEP_SIZE 0x50

typedef struct {
    s32 dma;
    void *apBuffer;
    s32 apBufferSize;
    s32 apBufferMode;
} WcmConfig;

typedef struct {
    s16 type;
    s16 result;
} WcmNotice;

typedef void (*WcmNotify)(WcmNotice *notice);
typedef void (*ApcCallback)(s32 event, s32 param);

s32 sub_02083f04(void); /* WCM_DisconnectAsync */
s32 sub_0208403c(void *ap, void *wep, u32 option); /* WCM_ConnectAsync */
s32 sub_0208450c(const u8 *bssid, const u8 *essid, u32 option); /* WCM_SearchAsync */
s32 sub_02084544(void); /* WCM_CleanupAsync */
s32 sub_02084650(WcmConfig *config, WcmNotify notify); /* WCM_StartupAsync */
s32 sub_02084888(void); /* WCM_Finish */
s32 sub_020848fc(void *work, u32 size); /* WCM_Init */
void *sub_02084dd4(u16 index); /* WCM_PointApList */
s32 sub_02084e4c(s32 lock); /* WCM_LockApList */
s32 sub_02084ee8(void); /* WCM_CountApList */

extern const u8 data_0211BA28[6]; /* any BSSID */
extern const u8 data_0211BA30[0x20]; /* any ESSID */

/* The compiler sorts these by size and mixes equal sizes: with this order they stand as in the ROM */
u8 data_02252488[6];
u8 data_02252490[0x20];
u32 data_02252464; /* option of the search */
WcmConfig *data_02252468;
u32 data_0225246C; /* option of the connection */
const u8 *data_02252470; /* BSSID of the search */
const u8 *data_02252474; /* ESSID of the search */
s32 data_02252478; /* state */
ApcCallback data_0225247C;
void *data_02252480; /* the access point to connect to */
void *data_02252484; /* its WEP key */
void *data_02252460; /* work of the WCM */

s32 func_ov03_0222AE8C(void);

/* 0x0222AF10: the WCM reports the end of an operation */
void func_ov03_0222AF10(WcmNotice *notice)
{
    if (notice == NULL) {
        return;
    }
    switch (notice->type) {
    case 1: /* started */
        if (notice->result == 0) {
            if (data_02252478 == STATE_STOPPING) {
                data_02252478 = STATE_IDLE;
                if (data_0225247C) {
                    data_0225247C(EVENT_STARTED, 0);
                }
            } else if (data_02252478 == STATE_SEARCH_STARTING) {
                if (sub_0208450c(data_02252470, data_02252474, data_02252464) == WCM_ACCEPTED) {
                    return;
                }
                data_02252478 = STATE_IDLE;
                if (data_0225247C) {
                    data_0225247C(EVENT_FAILED, 0);
                }
            } else if (data_02252478 == STATE_CONNECTING) {
                if (sub_0208403c(data_02252480, data_02252484, data_0225246C) == WCM_ACCEPTED) {
                    return;
                }
                data_02252478 = STATE_IDLE;
                if (data_0225247C) {
                    data_0225247C(EVENT_FAILED, 0);
                }
            }
        } else {
            data_02252478 = STATE_READY;
            if (data_0225247C) {
                data_0225247C(EVENT_FAILED, 0);
            }
        }
        break;
    case 3: /* search begun */
        if (notice->result == 0) {
            if (data_02252478 == STATE_SEARCH_STARTING) {
                data_02252478 = STATE_SEARCHING;
                if (data_0225247C) {
                    data_0225247C(EVENT_SEARCHING, 0);
                }
            }
        } else {
            data_02252478 = STATE_IDLE;
            if (data_0225247C) {
                data_0225247C(EVENT_SEARCH_FAILED, 0);
            }
        }
        break;
    case 5: /* connected */
        if (notice->result == 0) {
            if (data_02252478 == STATE_CONNECTING) {
                data_02252478 = STATE_CONNECTED;
                if (data_0225247C) {
                    data_0225247C(EVENT_CONNECTED, 0);
                }
            }
        } else {
            data_02252478 = STATE_IDLE;
            if (data_0225247C) {
                data_0225247C(EVENT_CONNECT_FAILED, 0);
            }
        }
        break;
    case 4: /* search ended */
        if (notice->result == 0) {
            if (data_02252478 == STATE_STOPPING) {
                data_02252478 = STATE_IDLE;
                if (data_0225247C) {
                    data_0225247C(EVENT_SEARCH_ENDED, 0);
                }
            } else if (data_02252478 == STATE_SEARCH_STARTING) {
                if (sub_0208450c(data_02252470, data_02252474, data_02252464) == WCM_ACCEPTED) {
                    return;
                }
                data_02252478 = STATE_IDLE;
                if (data_0225247C) {
                    data_0225247C(EVENT_FAILED, 0);
                }
            } else if (data_02252478 == STATE_CLEANING_UP) {
                if (sub_02084544() == WCM_ACCEPTED) {
                    return;
                }
                data_02252478 = STATE_IDLE;
                if (data_0225247C) {
                    data_0225247C(EVENT_FAILED, 0);
                }
            } else if (data_02252478 == STATE_CONNECTING) {
                if (sub_0208403c(data_02252480, data_02252484, data_0225246C) == WCM_ACCEPTED) {
                    return;
                }
                data_02252478 = STATE_IDLE;
                if (data_0225247C) {
                    data_0225247C(EVENT_FAILED, 0);
                }
            }
        } else {
            data_02252478 = STATE_IDLE;
            if (data_0225247C) {
                data_0225247C(EVENT_END_SEARCH_FAILED, 0);
            }
        }
        break;
    case 6: /* disconnected */
        if (notice->result == 0) {
            if (data_02252478 == STATE_STOPPING) {
                data_02252478 = STATE_IDLE;
                if (data_0225247C) {
                    data_0225247C(EVENT_DISCONNECTED, 0);
                }
            } else if (data_02252478 == STATE_SEARCH_STARTING) {
                if (sub_0208450c(data_02252470, data_02252474, data_02252464) == WCM_ACCEPTED) {
                    return;
                }
                data_02252478 = STATE_IDLE;
                if (data_0225247C) {
                    data_0225247C(EVENT_FAILED, 0);
                }
            } else if (data_02252478 == STATE_CLEANING_UP) {
                if (sub_02084544() == WCM_ACCEPTED) {
                    return;
                }
                data_02252478 = STATE_IDLE;
                if (data_0225247C) {
                    data_0225247C(EVENT_FAILED, 0);
                }
            } else if (data_02252478 == STATE_CONNECTING) {
                if (sub_0208403c(data_02252480, data_02252484, data_0225246C) == WCM_ACCEPTED) {
                    return;
                }
                data_02252478 = STATE_IDLE;
                if (data_0225247C) {
                    data_0225247C(EVENT_FAILED, 0);
                }
            } else {
                data_02252478 = STATE_IDLE;
            }
        } else {
            data_02252478 = STATE_IDLE;
            if (data_0225247C) {
                data_0225247C(EVENT_DISCONNECT_FAILED, 0);
            }
        }
        break;
    case 2: /* cleaned up */
        if (notice->result == 0) {
            if (data_02252478 == STATE_CLEANING_UP) {
                sub_02084888();
                data_02252478 = STATE_OFF;
                if (data_0225247C) {
                    data_0225247C(EVENT_CLEANED_UP, 0);
                }
            }
        } else {
            data_02252478 = STATE_IDLE;
            if (data_0225247C) {
                data_0225247C(EVENT_FAILED, 0);
            }
        }
        break;
    case 7: /* an access point was found */
        if (data_02252478 == STATE_SEARCHING) {
            if (data_0225247C) {
                data_0225247C(EVENT_FOUND_AP, 0);
            }
        }
        break;
    case 0:
    default:
        if (data_0225247C) {
            data_0225247C(EVENT_UNKNOWN, 0);
        }
        break;
    }
}

/* 0x0222AE8C: starts what leads back to idle; 1 = under way */
s32 func_ov03_0222AE8C(void)
{
    switch (data_02252478) {
    case STATE_SEARCHING:
        if (sub_0208450c(NULL, NULL, 0) == WCM_ACCEPTED) {
            break;
        }
        return 0;
    case STATE_CONNECTED:
        if (sub_02083f04() == WCM_ACCEPTED) {
            break;
        }
        return 0;
    case STATE_READY:
        if (sub_02084650(data_02252468, func_ov03_0222AF10) == WCM_ACCEPTED) {
            break;
        }
        return 0;
    case STATE_OFF:
    case STATE_CLEANING_UP:
    case STATE_IDLE:
    case STATE_STOPPING:
    case STATE_SEARCH_STARTING:
    case STATE_CONNECTING:
    default:
        return 0;
    }
    return 1;
}

/* 0x0222AE40 APC_GetAPList: copies up to max access points, returns the number of all */
s32 func_ov03_0222AE40(u8 *dst, s32 max)
{
    s32 n;
    s32 i;

    sub_02084e4c(1);
    n = sub_02084ee8();
    if (n > 0) {
        for (i = 0; i < n; i++, dst += AP_SIZE) {
            if (i >= max) {
                break;
            }
            sub_0200748c(sub_02084dd4(i), dst, AP_SIZE);
        }
    }
    sub_02084e4c(0);
    return n;
}

/* 0x0222AD2C APC_SearchStart: bssid and essid may be NULL (any) */
s32 func_ov03_0222AD2C(const u8 *bssid, const u8 *essid, s32 length, u32 option)
{
    s32 irq = sub_02006b84();
    s32 i;

    data_02252464 = option;
    if (bssid != NULL) {
        for (i = 0; i < 6; i++) {
            data_02252488[i] = *bssid++;
        }
        data_02252470 = data_02252488;
    } else {
        sub_02007528(data_02252488, 0xff, 6);
        data_02252470 = data_0211BA28;
    }
    if (essid != NULL && length > 0 && length <= 0x20) {
        for (i = 0; i < length; i++) {
            data_02252490[i] = *essid++;
        }
        for (; i < 0x20; i++) {
            data_02252490[i] = 0;
        }
        data_02252474 = data_02252490;
    } else {
        sub_02007528(data_02252490, 0xff, 0x20);
        data_02252474 = data_0211BA30;
    }
    if (data_02252478 == STATE_IDLE) {
        if (sub_0208450c(data_02252470, data_02252474, data_02252464) == WCM_ACCEPTED) {
            data_02252478 = STATE_SEARCH_STARTING;
            sub_02006b98(irq);
            return 1;
        }
    } else if (func_ov03_0222AE8C() == 1) {
        data_02252478 = STATE_SEARCH_STARTING;
        sub_02006b98(irq);
        return 1;
    }
    sub_02006b98(irq);
    return 0;
}

/* 0x0222ACE8 APC_SearchEnd */
s32 func_ov03_0222ACE8(void)
{
    s32 irq = sub_02006b84();
    if (data_02252478 == STATE_SEARCHING) {
        if (sub_0208450c(NULL, NULL, 0) == WCM_ACCEPTED) {
            data_02252478 = STATE_STOPPING;
            sub_02006b98(irq);
            return 1;
        }
    }
    sub_02006b98(irq);
    return 0;
}

/* 0x0222ACA8 APC_Disconnect */
s32 func_ov03_0222ACA8(void)
{
    s32 irq = sub_02006b84();
    if (data_02252478 == STATE_CONNECTED) {
        if (sub_02083f04() == WCM_ACCEPTED) {
            data_02252478 = STATE_STOPPING;
            sub_02006b98(irq);
            return 1;
        }
    }
    sub_02006b98(irq);
    return 0;
}

/* 0x0222AC40 APC_End */
s32 func_ov03_0222AC40(void)
{
    s32 irq = sub_02006b84();
    if (data_02252478 == STATE_IDLE) {
        if (sub_02084544() != WCM_ACCEPTED) {
            sub_02006b98(irq);
            return 0;
        }
        data_02252478 = STATE_CLEANING_UP;
        sub_02006b98(irq);
        return 1;
    }
    if (func_ov03_0222AE8C() == 1) {
        data_02252478 = STATE_CLEANING_UP;
        sub_02006b98(irq);
        return 1;
    }
    sub_02006b98(irq);
    return 0;
}

/* 0x0222AB90 APC_Connect: wep may be NULL (no key) */
s32 func_ov03_0222AB90(const void *ap, const void *wep, u32 option)
{
    s32 irq = sub_02006b84();
    data_0225246C = option;
    if (wep != NULL) {
        sub_020075bc(wep, data_02252484, WEP_SIZE);
    } else {
        sub_02007528(data_02252484, 0, WEP_SIZE);
    }
    sub_0200748c(ap, data_02252480, AP_SIZE);
    if (func_ov03_0222AE8C() == 1) {
        data_02252478 = STATE_CONNECTING;
        sub_02006b98(irq);
        return 1;
    }
    if (data_02252478 == STATE_IDLE) {
        if (sub_0208403c(data_02252480, data_02252484, data_0225246C) == WCM_ACCEPTED) {
            data_02252478 = STATE_CONNECTING;
            sub_02006b98(irq);
            return 1;
        }
    }
    sub_02006b98(irq);
    return 0;
}

/* 0x0222AA98 APC_Init: work holds the WEP key, the configuration, the memory of the WCM, one access point and the list of those
   found, each rounded up to its alignment */
s32 func_ov03_0222AA98(ApcCallback callback, void *work, u32 size)
{
    s32 irq = sub_02006b84();
    u8 *buf = work;

    data_02252484 = buf;
    data_02252468 = (WcmConfig *)(((u32)buf + WEP_SIZE + 3) & ~3);
    data_02252460 = (void *)(((u32)data_02252468 + sizeof(WcmConfig) + 0x1f) & ~0x1f);
    data_02252480 = (void *)(((u32)data_02252460 + WCM_WORK_SIZE + 0x1f) & ~0x1f);
    data_02252468->apBuffer = (void *)(((u32)data_02252480 + AP_SIZE + 0x1f) & ~0x1f);
    data_02252468->apBufferSize = (s32)(buf + size) - (s32)data_02252468->apBuffer;
    data_02252468->apBufferMode = 0;
    data_02252468->dma = 3;
    data_0225247C = callback;
    if (data_02252478 == STATE_OFF) {
        if (sub_020848fc(data_02252460, WCM_WORK_SIZE) != 0) {
            sub_02006b98(irq);
            return 0;
        }
        data_02252478 = STATE_READY;
    }
    if (data_02252478 == STATE_READY) {
        if (sub_02084650(data_02252468, func_ov03_0222AF10) != WCM_ACCEPTED) {
            sub_02006b98(irq);
            return 0;
        }
        data_02252478 = STATE_STOPPING;
        sub_02006b98(irq);
        return 1;
    }
    sub_02006b98(irq);
    return 0;
}
