/* apc.c (ov03, 0x0222AA98): wrapper around the wireless connection manager WCM for the Wi-Fi setup (apc.c of Nintendo's DWC utility). Our own C.
 * THUMB code. One operation runs at a time: a state says which one, a callback is told how it ended.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/nitro_sdk.h"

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

s32 WCM_DisconnectAsync(void); /* WCM_DisconnectAsync */
s32 WCM_ConnectAsync(void *ap, void *wep, u32 option); /* WCM_ConnectAsync */
s32 WCM_SearchAsync(const u8 *bssid, const u8 *essid, u32 option); /* WCM_SearchAsync */
s32 WCM_CleanupAsync(void); /* WCM_CleanupAsync */
s32 WCM_StartupAsync(WcmConfig *config, WcmNotify notify); /* WCM_StartupAsync */
s32 WCM_Finish(void); /* WCM_Finish */
s32 WCM_Init(void *work, u32 size); /* WCM_Init */
void *WCM_PointApList(u16 index); /* WCM_PointApList */
s32 WCM_LockApList(s32 lock); /* WCM_LockApList */
s32 WCM_CountApList(void); /* WCM_CountApList */

extern const u8 WCM_Bssid_Any[6]; /* any BSSID */
extern const u8 WCM_Essid_Any[0x20]; /* any ESSID */

/* The compiler sorts these by size and mixes equal sizes: with this order they stand as in the ROM */
/* 0x02252488 */
u8 apc_apci_bssid_buf[6];
/* 0x02252490 */
u8 apc_apci_essid_buf[0x20];
/* 0x02252464 */
u32 apc_apci_search_option; /* option of the search */
/* 0x02252468 */
WcmConfig *apci_WCMConfig;
/* 0x0225246C */
u32 apc_apci_connect_option; /* option of the connection */
/* 0x02252470 */
const u8 *apc_apci_bssid_ptr; /* BSSID of the search */
/* 0x02252474 */
const u8 *apc_apci_essid_ptr; /* ESSID of the search */
/* 0x02252478 */
s32 apc_apci_state; /* state */
/* 0x0225247C */
ApcCallback apc_apci_user_callback;
/* 0x02252480 */
void *apc_apci_wmbssdesc; /* the access point to connect to */
/* 0x02252484 */
void *apc_apci_Wep; /* its WEP key */
/* 0x02252460 */
void *apci_WCMBuffer; /* work of the WCM */

s32 apc_APCi_MoveIdleState(void);

/* 0x0222AF10 APCi_Notify: the WCM reports the end of an operation */
void apc_APCi_Notify(WcmNotice *notice)
{
    if (notice == NULL) {
        return;
    }
    switch (notice->type) {
    case 1: /* started */
        if (notice->result == 0) {
            if (apc_apci_state == STATE_STOPPING) {
                apc_apci_state = STATE_IDLE;
                if (apc_apci_user_callback) {
                    apc_apci_user_callback(EVENT_STARTED, 0);
                }
            } else if (apc_apci_state == STATE_SEARCH_STARTING) {
                if (WCM_SearchAsync(apc_apci_bssid_ptr, apc_apci_essid_ptr, apc_apci_search_option) == WCM_ACCEPTED) {
                    return;
                }
                apc_apci_state = STATE_IDLE;
                if (apc_apci_user_callback) {
                    apc_apci_user_callback(EVENT_FAILED, 0);
                }
            } else if (apc_apci_state == STATE_CONNECTING) {
                if (WCM_ConnectAsync(apc_apci_wmbssdesc, apc_apci_Wep, apc_apci_connect_option) == WCM_ACCEPTED) {
                    return;
                }
                apc_apci_state = STATE_IDLE;
                if (apc_apci_user_callback) {
                    apc_apci_user_callback(EVENT_FAILED, 0);
                }
            }
        } else {
            apc_apci_state = STATE_READY;
            if (apc_apci_user_callback) {
                apc_apci_user_callback(EVENT_FAILED, 0);
            }
        }
        break;
    case 3: /* search begun */
        if (notice->result == 0) {
            if (apc_apci_state == STATE_SEARCH_STARTING) {
                apc_apci_state = STATE_SEARCHING;
                if (apc_apci_user_callback) {
                    apc_apci_user_callback(EVENT_SEARCHING, 0);
                }
            }
        } else {
            apc_apci_state = STATE_IDLE;
            if (apc_apci_user_callback) {
                apc_apci_user_callback(EVENT_SEARCH_FAILED, 0);
            }
        }
        break;
    case 5: /* connected */
        if (notice->result == 0) {
            if (apc_apci_state == STATE_CONNECTING) {
                apc_apci_state = STATE_CONNECTED;
                if (apc_apci_user_callback) {
                    apc_apci_user_callback(EVENT_CONNECTED, 0);
                }
            }
        } else {
            apc_apci_state = STATE_IDLE;
            if (apc_apci_user_callback) {
                apc_apci_user_callback(EVENT_CONNECT_FAILED, 0);
            }
        }
        break;
    case 4: /* search ended */
        if (notice->result == 0) {
            if (apc_apci_state == STATE_STOPPING) {
                apc_apci_state = STATE_IDLE;
                if (apc_apci_user_callback) {
                    apc_apci_user_callback(EVENT_SEARCH_ENDED, 0);
                }
            } else if (apc_apci_state == STATE_SEARCH_STARTING) {
                if (WCM_SearchAsync(apc_apci_bssid_ptr, apc_apci_essid_ptr, apc_apci_search_option) == WCM_ACCEPTED) {
                    return;
                }
                apc_apci_state = STATE_IDLE;
                if (apc_apci_user_callback) {
                    apc_apci_user_callback(EVENT_FAILED, 0);
                }
            } else if (apc_apci_state == STATE_CLEANING_UP) {
                if (WCM_CleanupAsync() == WCM_ACCEPTED) {
                    return;
                }
                apc_apci_state = STATE_IDLE;
                if (apc_apci_user_callback) {
                    apc_apci_user_callback(EVENT_FAILED, 0);
                }
            } else if (apc_apci_state == STATE_CONNECTING) {
                if (WCM_ConnectAsync(apc_apci_wmbssdesc, apc_apci_Wep, apc_apci_connect_option) == WCM_ACCEPTED) {
                    return;
                }
                apc_apci_state = STATE_IDLE;
                if (apc_apci_user_callback) {
                    apc_apci_user_callback(EVENT_FAILED, 0);
                }
            }
        } else {
            apc_apci_state = STATE_IDLE;
            if (apc_apci_user_callback) {
                apc_apci_user_callback(EVENT_END_SEARCH_FAILED, 0);
            }
        }
        break;
    case 6: /* disconnected */
        if (notice->result == 0) {
            if (apc_apci_state == STATE_STOPPING) {
                apc_apci_state = STATE_IDLE;
                if (apc_apci_user_callback) {
                    apc_apci_user_callback(EVENT_DISCONNECTED, 0);
                }
            } else if (apc_apci_state == STATE_SEARCH_STARTING) {
                if (WCM_SearchAsync(apc_apci_bssid_ptr, apc_apci_essid_ptr, apc_apci_search_option) == WCM_ACCEPTED) {
                    return;
                }
                apc_apci_state = STATE_IDLE;
                if (apc_apci_user_callback) {
                    apc_apci_user_callback(EVENT_FAILED, 0);
                }
            } else if (apc_apci_state == STATE_CLEANING_UP) {
                if (WCM_CleanupAsync() == WCM_ACCEPTED) {
                    return;
                }
                apc_apci_state = STATE_IDLE;
                if (apc_apci_user_callback) {
                    apc_apci_user_callback(EVENT_FAILED, 0);
                }
            } else if (apc_apci_state == STATE_CONNECTING) {
                if (WCM_ConnectAsync(apc_apci_wmbssdesc, apc_apci_Wep, apc_apci_connect_option) == WCM_ACCEPTED) {
                    return;
                }
                apc_apci_state = STATE_IDLE;
                if (apc_apci_user_callback) {
                    apc_apci_user_callback(EVENT_FAILED, 0);
                }
            } else {
                apc_apci_state = STATE_IDLE;
            }
        } else {
            apc_apci_state = STATE_IDLE;
            if (apc_apci_user_callback) {
                apc_apci_user_callback(EVENT_DISCONNECT_FAILED, 0);
            }
        }
        break;
    case 2: /* cleaned up */
        if (notice->result == 0) {
            if (apc_apci_state == STATE_CLEANING_UP) {
                WCM_Finish();
                apc_apci_state = STATE_OFF;
                if (apc_apci_user_callback) {
                    apc_apci_user_callback(EVENT_CLEANED_UP, 0);
                }
            }
        } else {
            apc_apci_state = STATE_IDLE;
            if (apc_apci_user_callback) {
                apc_apci_user_callback(EVENT_FAILED, 0);
            }
        }
        break;
    case 7: /* an access point was found */
        if (apc_apci_state == STATE_SEARCHING) {
            if (apc_apci_user_callback) {
                apc_apci_user_callback(EVENT_FOUND_AP, 0);
            }
        }
        break;
    case 0:
    default:
        if (apc_apci_user_callback) {
            apc_apci_user_callback(EVENT_UNKNOWN, 0);
        }
        break;
    }
}

/* 0x0222AE8C APCi_MoveIdleState: starts what leads back to idle; 1 = under way */
s32 apc_APCi_MoveIdleState(void)
{
    switch (apc_apci_state) {
    case STATE_SEARCHING:
        if (WCM_SearchAsync(NULL, NULL, 0) == WCM_ACCEPTED) {
            break;
        }
        return 0;
    case STATE_CONNECTED:
        if (WCM_DisconnectAsync() == WCM_ACCEPTED) {
            break;
        }
        return 0;
    case STATE_READY:
        if (WCM_StartupAsync(apci_WCMConfig, apc_APCi_Notify) == WCM_ACCEPTED) {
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
s32 APC_GetAPList(u8 *dst, s32 max)
{
    s32 n;
    s32 i;

    WCM_LockApList(1);
    n = WCM_CountApList();
    if (n > 0) {
        for (i = 0; i < n; i++, dst += AP_SIZE) {
            if (i >= max) {
                break;
            }
            MIi_CpuCopy32(WCM_PointApList(i), dst, AP_SIZE);
        }
    }
    WCM_LockApList(0);
    return n;
}

/* 0x0222AD2C APC_SearchStart: bssid and essid may be NULL (any) */
s32 APC_SearchStart(const u8 *bssid, const u8 *essid, s32 length, u32 option)
{
    s32 irq = OS_DisableInterrupts();
    s32 i;

    apc_apci_search_option = option;
    if (bssid != NULL) {
        for (i = 0; i < 6; i++) {
            apc_apci_bssid_buf[i] = *bssid++;
        }
        apc_apci_bssid_ptr = apc_apci_bssid_buf;
    } else {
        MI_CpuFill8(apc_apci_bssid_buf, 0xff, 6);
        apc_apci_bssid_ptr = WCM_Bssid_Any;
    }
    if (essid != NULL && length > 0 && length <= 0x20) {
        for (i = 0; i < length; i++) {
            apc_apci_essid_buf[i] = *essid++;
        }
        for (; i < 0x20; i++) {
            apc_apci_essid_buf[i] = 0;
        }
        apc_apci_essid_ptr = apc_apci_essid_buf;
    } else {
        MI_CpuFill8(apc_apci_essid_buf, 0xff, 0x20);
        apc_apci_essid_ptr = WCM_Essid_Any;
    }
    if (apc_apci_state == STATE_IDLE) {
        if (WCM_SearchAsync(apc_apci_bssid_ptr, apc_apci_essid_ptr, apc_apci_search_option) == WCM_ACCEPTED) {
            apc_apci_state = STATE_SEARCH_STARTING;
            OS_RestoreInterrupts(irq);
            return 1;
        }
    } else if (apc_APCi_MoveIdleState() == 1) {
        apc_apci_state = STATE_SEARCH_STARTING;
        OS_RestoreInterrupts(irq);
        return 1;
    }
    OS_RestoreInterrupts(irq);
    return 0;
}

/* 0x0222ACE8 APC_SearchEnd */
s32 APC_SearchEnd(void)
{
    s32 irq = OS_DisableInterrupts();
    if (apc_apci_state == STATE_SEARCHING) {
        if (WCM_SearchAsync(NULL, NULL, 0) == WCM_ACCEPTED) {
            apc_apci_state = STATE_STOPPING;
            OS_RestoreInterrupts(irq);
            return 1;
        }
    }
    OS_RestoreInterrupts(irq);
    return 0;
}

/* 0x0222ACA8 APC_Disconnect */
s32 APC_Disconnect(void)
{
    s32 irq = OS_DisableInterrupts();
    if (apc_apci_state == STATE_CONNECTED) {
        if (WCM_DisconnectAsync() == WCM_ACCEPTED) {
            apc_apci_state = STATE_STOPPING;
            OS_RestoreInterrupts(irq);
            return 1;
        }
    }
    OS_RestoreInterrupts(irq);
    return 0;
}

/* 0x0222AC40 APC_End */
s32 APC_End(void)
{
    s32 irq = OS_DisableInterrupts();
    if (apc_apci_state == STATE_IDLE) {
        if (WCM_CleanupAsync() != WCM_ACCEPTED) {
            OS_RestoreInterrupts(irq);
            return 0;
        }
        apc_apci_state = STATE_CLEANING_UP;
        OS_RestoreInterrupts(irq);
        return 1;
    }
    if (apc_APCi_MoveIdleState() == 1) {
        apc_apci_state = STATE_CLEANING_UP;
        OS_RestoreInterrupts(irq);
        return 1;
    }
    OS_RestoreInterrupts(irq);
    return 0;
}

/* 0x0222AB90 APC_Connect: wep may be NULL (no key) */
s32 APC_Connect(const void *ap, const void *wep, u32 option)
{
    s32 irq = OS_DisableInterrupts();
    apc_apci_connect_option = option;
    if (wep != NULL) {
        MI_CpuCopy8(wep, apc_apci_Wep, WEP_SIZE);
    } else {
        MI_CpuFill8(apc_apci_Wep, 0, WEP_SIZE);
    }
    MIi_CpuCopy32(ap, apc_apci_wmbssdesc, AP_SIZE);
    if (apc_APCi_MoveIdleState() == 1) {
        apc_apci_state = STATE_CONNECTING;
        OS_RestoreInterrupts(irq);
        return 1;
    }
    if (apc_apci_state == STATE_IDLE) {
        if (WCM_ConnectAsync(apc_apci_wmbssdesc, apc_apci_Wep, apc_apci_connect_option) == WCM_ACCEPTED) {
            apc_apci_state = STATE_CONNECTING;
            OS_RestoreInterrupts(irq);
            return 1;
        }
    }
    OS_RestoreInterrupts(irq);
    return 0;
}

/* 0x0222AA98 APC_Init: work holds the WEP key, the configuration, the memory of the WCM, one access point and the list of those
   found, each rounded up to its alignment */
s32 APC_Init(ApcCallback callback, void *work, u32 size)
{
    s32 irq = OS_DisableInterrupts();
    u8 *buf = work;

    apc_apci_Wep = buf;
    apci_WCMConfig = (WcmConfig *)(((u32)buf + WEP_SIZE + 3) & ~3);
    apci_WCMBuffer = (void *)(((u32)apci_WCMConfig + sizeof(WcmConfig) + 0x1f) & ~0x1f);
    apc_apci_wmbssdesc = (void *)(((u32)apci_WCMBuffer + WCM_WORK_SIZE + 0x1f) & ~0x1f);
    apci_WCMConfig->apBuffer = (void *)(((u32)apc_apci_wmbssdesc + AP_SIZE + 0x1f) & ~0x1f);
    apci_WCMConfig->apBufferSize = (s32)(buf + size) - (s32)apci_WCMConfig->apBuffer;
    apci_WCMConfig->apBufferMode = 0;
    apci_WCMConfig->dma = 3;
    apc_apci_user_callback = callback;
    if (apc_apci_state == STATE_OFF) {
        if (WCM_Init(apci_WCMBuffer, WCM_WORK_SIZE) != 0) {
            OS_RestoreInterrupts(irq);
            return 0;
        }
        apc_apci_state = STATE_READY;
    }
    if (apc_apci_state == STATE_READY) {
        if (WCM_StartupAsync(apci_WCMConfig, apc_APCi_Notify) != WCM_ACCEPTED) {
            OS_RestoreInterrupts(irq);
            return 0;
        }
        apc_apci_state = STATE_STOPPING;
        OS_RestoreInterrupts(irq);
        return 1;
    }
    OS_RestoreInterrupts(irq);
    return 0;
}
