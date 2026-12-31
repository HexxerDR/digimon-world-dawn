#include "types.h"

/* DWCi_Auth_Thread (NitroDWC auth_request.c; hgss lib/NitroDWC template written literally).
   Waits for the server request, retries up to three times. */
typedef unsigned long long u64;
typedef u64 OSTick;

typedef struct OSThread {
    u8 pad0[0x6c];
    u32 id; /* 0x6c */
    u8 pad70[0xc0 - 0x70];
} OSThread;

typedef struct NasHttp {
    u8 pad0[0x1020];
    int result;      /* 0x1020 */
    u8 pad1024[0x1b34 - 0x1024];
    OSThread thread; /* 0x1b34 */
} NasHttp;

typedef struct OSMutex {
    u8 b[0x18];
} OSMutex;

typedef struct AuthWork {
    u8 pad0[0x1004];
    int result;        /* 0x1004 */
    s32 error;         /* 0x1008 response.error */
    u8 pad100c[0x1314 - 0x100c];
    NasHttp *request;  /* 0x1314 */
    u8 pad1318[0x13d8 - 0x1318];
    OSMutex mutex;     /* 0x13d8 */
    int cancelled;     /* 0x13f0 */
} AuthWork;

extern AuthWork *g_arm9_021F5010; /* gDwcAuthState.work */

void func_02004ED4(OSThread *thread);   /* OS_JoinThread */
void func_02097570(int state);          /* DWCi_Auth_SetState */
int func_02097A68(void);                /* DWCi_Auth_HandleResponse */
OSTick func_02006490(void);             /* OS_GetTick */
void func_02005B98(OSMutex *mutex);     /* OS_LockMutex */
void func_02005B28(OSMutex *mutex);     /* OS_UnlockMutex */
void func_02004B48(u32 msec);           /* OS_Sleep */
void func_020996A4(NasHttp *http);      /* DWCi_Http_Destroy */
int func_02097F44(int restart);         /* DWCi_Auth_SendRequest */

void func_arm9_02097C70(void *arg)
{
    int retries = 0;
    for (;;) {
        int restart, status;
        OSTick start;
        if (g_arm9_021F5010->request->thread.id) {
            func_02004ED4(&g_arm9_021F5010->request->thread);
        }
        if (g_arm9_021F5010->request->result != 8) {
            g_arm9_021F5010->error = 20100;
            status = g_arm9_021F5010->request->result;
            if (status == 7) {
                func_02097570(20);
                return;
            }
            if (retries > 2) {
                if (status == 2) {
                    func_02097570(9);
                    return;
                }
                if (status == 3) {
                    func_02097570(11);
                    return;
                }
                func_02097570(13);
                return;
            }
            restart = 1;
            retries++;
        } else {
            status = func_02097A68();
            switch (status) {
            case 21:
                func_02097570(21);
                return;
            case 16:
                if (retries > 2) {
                    func_02097570(16);
                    return;
                }
                restart = 0;
                retries++;
                break;
            case 17:
                func_02097570(status);
                return;
            default:
                if (retries >= 2) {
                    func_02097570(status);
                    return;
                }
                restart = 1;
                retries++;
                break;
            }
        }
        start = func_02006490();
        while (((func_02006490() - start) << 6) / 33514 < 5000) {
            func_02005B98(&g_arm9_021F5010->mutex);
            if (g_arm9_021F5010->cancelled == 1) {
                g_arm9_021F5010->error = 20100;
                func_02005B28(&g_arm9_021F5010->mutex);
                func_02097570(20);
                return;
            }
            func_02005B28(&g_arm9_021F5010->mutex);
            func_02004B48(5000);
        }
        func_020996A4(g_arm9_021F5010->request);
        func_02005B98(&g_arm9_021F5010->mutex);
        g_arm9_021F5010->result = func_02097F44(restart);
        if (g_arm9_021F5010->result) {
            g_arm9_021F5010->error = 20100;
            func_02005B28(&g_arm9_021F5010->mutex);
            return;
        }
        func_02005B28(&g_arm9_021F5010->mutex);
        continue;
    }
}
