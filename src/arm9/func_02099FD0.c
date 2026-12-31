#include "types.h"

/* DWCi_NetCheck_Thread (NitroDWC auth netcheck / dwc_conntest.c) */
typedef void *(*NasAllocFunc)(char *name, int size);
typedef void (*NasFreeFunc)(char *name, void *ptr, int size);

typedef struct {
    char *url;
    int method;
    int bufferSize;
    NasAllocFunc alloc;
    NasFreeFunc free;
    int testServer;
    int timeout;
} NasHttpParams;

typedef struct {
    u8 pad0[0x1020];
    int result;          /* 0x1020 */
    u8 pad1024[0x1a04 - 0x1024];
    char *responseBuf;   /* 0x1a04 */
    u8 pad1a08[0x1b34 - 0x1a08];
    u8 thread[0x6c];     /* 0x1b34 OSThread */
    u32 threadId;        /* 0x1ba0 */
} NasHttp;

typedef struct {
    u16 ingamesn[26];
    char gsbrcd[12];
    NasAllocFunc alloc;
    NasFreeFunc free;
} AuthParams;

typedef struct {
    int error;
    u8 rest[0x1c0];
} AuthResult;

typedef struct {
    unsigned long long userId;
    u8 unk_08[12];
} AuthWiFiInfo;

typedef struct {
    u8 data[0x94];
} AuthFields;

typedef struct {
    u8 threadStack[0x1000];
    int state;
    int error;           /* 0x1004 */
    u8 unk_1008[0x100];
    NasAllocFunc alloc;  /* 0x1108 */
    NasFreeFunc free;    /* 0x110c */
    void *param;
    char *body302;       /* 0x1114 */
    char *bodyWayport;   /* 0x1118 */
} NetCheckWork;

typedef struct {
    u8 pad[4];
    void *current;
} OSThreadInfoLocal;

extern NetCheckWork *data_021F502C;
extern int data_021F5030;
extern int data_021F5034;
extern NasHttp *data_021F5038;
extern NasHttpParams data_021F503C;
extern AuthParams data_021F5058;
extern char *data_021299D4;
extern char *data_0212951C;
extern OSThreadInfoLocal data_021308FC;
extern int data_02134960;

extern char data_02129A80[];
extern char data_02129A8C[];
extern char data_02129AAC[];
extern char data_02129AB4[];
extern char data_02129ABC[];
extern char data_02129ACC[];
extern char data_021299FC[];
extern char data_02129AEC[];
extern char data_02129AF4[];
extern char data_02129A18[];
extern char data_02129AFC[];
extern char data_02129B08[];
extern char data_02129B0C[];
extern char data_02129B14[];
extern char data_02129A34[];
extern char data_02129A40[];
extern char data_02129A50[];
extern char data_02129A60[];
extern char data_02129B1C[];
extern char data_02129B28[];
extern char data_02129B34[];

int sub_02099E60(NasHttp *http, NasHttpParams *params);
void sub_020996A4(NasHttp *http);
void sub_02099F88(int state);
int sub_02099DC8(NasHttp *http);
int sub_02004BF4(void *thread);
void sub_02099CFC(NasHttp *http, int priority);
void sub_02004ED4(void *thread);
int sub_02098C34(NasHttp *http, int headerOnly);
char *sub_02098BE0(NasHttp *http, char *label);
long sub_0201FB80(const char *s);
int sub_0201DCC0(const char *a, const char *b);
int sub_02098A90(AuthFields *fields);
int sub_02098484(NasHttp *http, AuthFields *fields, int withSsid);
int sub_020993C0(NasHttp *http, const char *label, const void *value, int len);
int sub_0201DB5C(const char *s);
char *sub_0201DC40(char *dst, const char *src, int n);
void sub_020A9970(AuthWiFiInfo *info);
int sub_02098324(AuthParams *params, NasHttp *http);
void sub_02098134(void);
int sub_020980E4(void);
void sub_02098050(AuthResult *out);
void sub_02098174(void);
u32 sub_02098B8C(NasHttp *http, char *label, char *out, u32 size);
int sub_02099324(NasHttp *http, const char *str);
void sub_02004B48(u32 ms);

void func_arm9_02099FD0(void *arg)
{
    char *response;
    int status;
    char number[4];
    AuthWiFiInfo wifi;
    AuthResult result;
    AuthFields auth;
    NasAllocFunc allocFunc = data_021F502C->alloc;
    NasFreeFunc freeFunc = data_021F502C->free;
    char *url = NULL;
    char *post = NULL;
    int urlLen, postLen, waitLen;
    char *wait = NULL;
    int n;
    int waitMs;
    char *copy;
    char *str;

    while (TRUE) {
        data_021F503C.url = data_021299D4;
        data_021F503C.method = 1;
        data_021F503C.bufferSize = 0x1000;
        data_021F503C.alloc = allocFunc;
        data_021F503C.free = freeFunc;
        data_021F503C.timeout = 20000;
        data_021F502C->error = -2;
        if (sub_02099E60(data_021F5038, &data_021F503C)) {
            sub_020996A4(data_021F5038);
            sub_02099F88(1);
            goto done;
        }
        if (sub_02099DC8(data_021F5038)) {
            sub_020996A4(data_021F5038);
            sub_02099F88(1);
            goto done;
        }
        sub_02099CFC(data_021F5038, sub_02004BF4(data_021308FC.current) - 1);
        if (data_021F5038->threadId != 0) {
            sub_02004ED4(data_021F5038->thread);
        }
        switch (data_021F5038->result) {
        case 2:
            data_021F502C->error = -1;
        default:
            sub_020996A4(data_021F5038);
            sub_02099F88(3);
            goto done;
        case 8:
            break;
        }
        if (sub_02098C34(data_021F5038, 0) != 1) {
            sub_020996A4(data_021F5038);
            sub_02099F88(2);
            goto done;
        }
        status = sub_0201FB80(sub_02098BE0(data_021F5038, data_02129A80));
        if (data_02134960 == 34) {
            sub_02099F88(2);
            goto done;
        }
        switch (status) {
        case 200:
            break;
        case 302:
            data_021F5034 = 1;
            if (data_021F502C->bodyWayport != NULL) {
                data_021F502C->error = -6;
                sub_020996A4(data_021F5038);
                data_021F503C.url = data_0212951C;
                data_021F503C.method = 0;
                data_021F503C.bufferSize = 0x200;
                data_021F503C.alloc = allocFunc;
                data_021F503C.free = freeFunc;
                data_021F503C.timeout = 20000;
                if (sub_0201DCC0(data_021F503C.url, data_02129A8C) != 0) {
                    data_021F503C.testServer = 1;
                }
                if (sub_02099E60(data_021F5038, &data_021F503C)) {
                    sub_020996A4(data_021F5038);
                    sub_02099F88(1);
                    goto done;
                }
                if (!sub_02098A90(&auth) || !sub_02098484(data_021F5038, &auth, 1)) {
                    sub_020996A4(data_021F5038);
                    sub_02099F88(8);
                    goto done;
                }
                if (sub_020993C0(data_021F5038, data_02129AAC, data_02129AB4, 7)
                    || (str = data_021F502C->bodyWayport, sub_020993C0(data_021F5038, data_02129ABC, str, sub_0201DB5C(str)))) {
                    sub_020996A4(data_021F5038);
                    sub_02099F88(8);
                    goto done;
                }
                freeFunc(data_02129ACC, data_021F502C->bodyWayport, 0);
                data_021F502C->bodyWayport = NULL;
                if (sub_02099DC8(data_021F5038)) {
                    sub_020996A4(data_021F5038);
                    sub_02099F88(1);
                    goto done;
                }
                sub_02099CFC(data_021F5038, sub_02004BF4(data_021308FC.current) - 1);
                if (data_021F5038->threadId != 0) {
                    sub_02004ED4(data_021F5038->thread);
                }
                switch (data_021F5038->result) {
                case 2:
                    data_021F502C->error = -1;
                default:
                    sub_020996A4(data_021F5038);
                    sub_02099F88(3);
                    goto done;
                case 8:
                    sub_020996A4(data_021F5038);
                    sub_02099F88(7);
                    goto done;
                }
            } else {
                response = data_021F5038->responseBuf;
                if (response == NULL) {
                    sub_020996A4(data_021F5038);
                    sub_02099F88(2);
                    goto done;
                }
                data_021F502C->body302 = allocFunc(data_021299FC, sub_0201DB5C(response) + 1);
                copy = data_021F502C->body302;
                if (copy == NULL) {
                    sub_020996A4(data_021F5038);
                    sub_02099F88(4);
                    goto done;
                }
                sub_0201DC40(copy, response, sub_0201DB5C(response));
            }
            break;
        default:
            sub_020996A4(data_021F5038);
            sub_02099F88(10);
            goto done;
        }
        sub_020996A4(data_021F5038);
        sub_020A9970(&wifi);
        if (wifi.userId == 0) {
            data_021F502C->error = -3;
            data_021F5058.ingamesn[0] = 0;
            data_021F5058.gsbrcd[0] = 0;
            data_021F5058.alloc = data_021F502C->alloc;
            data_021F5058.free = data_021F502C->free;
            if (sub_02098324(&data_021F5058, data_021F5038)) {
                sub_02099F88(5);
                goto done;
            }
            sub_02098134();
            if (sub_020980E4() != 21) {
                if (sub_020980E4() == 9) {
                    data_021F502C->error = -1;
                } else {
                    sub_02098050(&result);
                    if (data_021F5030 == 1 && (result.error == -23302 || sub_020980E4() == 11)) {
                        data_021F502C->error = 0;
                        sub_02098174();
                        sub_02099F88(11);
                        goto done;
                    }
                    data_021F502C->error = result.error;
                }
                sub_02098174();
                sub_02099F88(6);
                goto done;
            }
            sub_02098174();
        }
        if (status == 200) {
            data_021F502C->error = 0;
            sub_02099F88(11);
            goto done;
        }
        data_021F502C->error = -4;
        data_021F503C.url = data_0212951C;
        data_021F503C.method = 0;
        data_021F503C.bufferSize = 0x1000;
        data_021F503C.alloc = allocFunc;
        data_021F503C.free = freeFunc;
        data_021F503C.timeout = 40000;
        if (sub_0201DCC0(data_021F503C.url, data_02129A8C) != 0) {
            data_021F503C.testServer = 1;
        }
        if (sub_02099E60(data_021F5038, &data_021F503C)) {
            sub_020996A4(data_021F5038);
            sub_02099F88(1);
            goto done;
        }
        if (!sub_02098A90(&auth) || !sub_02098484(data_021F5038, &auth, 1)) {
            sub_020996A4(data_021F5038);
            sub_02099F88(8);
            goto done;
        }
        if (sub_020993C0(data_021F5038, data_02129AAC, data_02129AEC, 5)
            || (str = data_021F502C->body302, sub_020993C0(data_021F5038, data_02129AF4, str, sub_0201DB5C(str)))) {
            sub_020996A4(data_021F5038);
            sub_02099F88(8);
            goto done;
        }
        freeFunc(data_02129A18, data_021F502C->body302, 0);
        data_021F502C->body302 = NULL;
        if (sub_02099DC8(data_021F5038)) {
            sub_020996A4(data_021F5038);
            sub_02099F88(1);
            goto done;
        }
        sub_02099CFC(data_021F5038, sub_02004BF4(data_021308FC.current) - 1);
        if (data_021F5038->threadId != 0) {
            sub_02004ED4(data_021F5038->thread);
        }
        switch (data_021F5038->result) {
        case 3:
            sub_020996A4(data_021F5038);
            if (data_021F5030 == 1) {
                data_021F502C->error = 0;
                sub_02099F88(11);
            } else {
                sub_02099F88(3);
            }
            goto done;
        case 2:
            data_021F502C->error = -1;
        default:
            sub_020996A4(data_021F5038);
            sub_02099F88(3);
            goto done;
        case 8:
            break;
        }
        if (sub_02098C34(data_021F5038, 0) != 1) {
            sub_020996A4(data_021F5038);
            sub_02099F88(2);
            goto done;
        }
        status = sub_0201FB80(sub_02098BE0(data_021F5038, data_02129A80));
        if (data_02134960 == 34) {
            sub_020996A4(data_021F5038);
            sub_02099F88(2);
            goto done;
        }
        if (status != 200) {
            sub_020996A4(data_021F5038);
            if (data_021F5030 == 1 && status == 302) {
                data_021F502C->error = 0;
                sub_02099F88(11);
            } else {
                sub_02099F88(2);
            }
            goto done;
        }
        if ((int)sub_02098B8C(data_021F5038, data_02129AFC, number, 4) <= 0) {
            sub_020996A4(data_021F5038);
            sub_02099F88(9);
            goto done;
        }
        n = sub_0201FB80(number);
        if (data_02134960 == 34) {
            sub_020996A4(data_021F5038);
            sub_02099F88(9);
            goto done;
        }
        if (data_021F5030 == 1 && n == 114) {
            data_021F502C->error = 0;
            sub_02099F88(11);
            goto done;
        }
        if (n >= 100) {
            sub_020996A4(data_021F5038);
            sub_02099F88(6);
            goto done;
        }
        urlLen = sub_02098B8C(data_021F5038, data_02129B08, NULL, 0);
        if (urlLen <= 0) {
            sub_020996A4(data_021F5038);
            sub_02099F88(9);
            goto done;
        }
        postLen = sub_02098B8C(data_021F5038, data_02129B0C, NULL, 0);
        if (postLen <= 0) {
            sub_020996A4(data_021F5038);
            sub_02099F88(9);
            goto done;
        }
        waitLen = sub_02098B8C(data_021F5038, data_02129B14, NULL, 0);
        url = allocFunc(data_02129A34, urlLen + 1);
        if (url == NULL) {
            sub_020996A4(data_021F5038);
            sub_02099F88(4);
            goto done;
        }
        post = allocFunc(data_02129A40, postLen + 1);
        if (post == NULL) {
            sub_020996A4(data_021F5038);
            sub_02099F88(4);
            goto done;
        }
        if (waitLen > 0) {
            wait = allocFunc(data_02129A50, waitLen + 1);
            if (wait == NULL) {
                sub_020996A4(data_021F5038);
                sub_02099F88(4);
                goto done;
            }
        }
        n = sub_02098B8C(data_021F5038, data_02129B08, url, urlLen + 1);
        if (n < 0) {
            sub_020996A4(data_021F5038);
            sub_02099F88(9);
            goto done;
        }
        url[n] = 0;
        n = sub_02098B8C(data_021F5038, data_02129B0C, post, postLen + 1);
        if (n < 0) {
            sub_020996A4(data_021F5038);
            sub_02099F88(9);
            goto done;
        }
        post[n] = 0;
        waitMs = 0;
        if (waitLen > 0) {
            n = sub_02098B8C(data_021F5038, data_02129B14, wait, waitLen + 1);
            if (n < 0) {
                sub_020996A4(data_021F5038);
                sub_02099F88(9);
                goto done;
            }
            wait[n] = 0;
            n = sub_0201FB80(wait);
            if (data_02134960 == 34) {
                sub_020996A4(data_021F5038);
                sub_02099F88(9);
                goto done;
            }
            waitMs = n * 1000;
            if (waitMs > 180000) {
                waitMs = 180000;
            }
        }
        sub_020996A4(data_021F5038);
        data_021F502C->error = -5;
        data_021F503C.url = url;
        data_021F503C.method = 0;
        data_021F503C.bufferSize = 0x1000;
        data_021F503C.alloc = allocFunc;
        data_021F503C.free = freeFunc;
        data_021F503C.timeout = 120000;
        if (sub_02099E60(data_021F5038, &data_021F503C)) {
            sub_020996A4(data_021F5038);
            sub_02099F88(1);
            goto done;
        }
        if (sub_02099324(data_021F5038, post)) {
            sub_020996A4(data_021F5038);
            sub_02099F88(8);
            goto done;
        }
        if (sub_02099DC8(data_021F5038)) {
            sub_020996A4(data_021F5038);
            sub_02099F88(1);
            goto done;
        }
        sub_02099CFC(data_021F5038, sub_02004BF4(data_021308FC.current) - 1);
        if (data_021F5038->threadId != 0) {
            sub_02004ED4(data_021F5038->thread);
        }
        switch (data_021F5038->result) {
        case 2:
            data_021F502C->error = -1;
        default:
            sub_020996A4(data_021F5038);
            sub_02099F88(3);
            goto done;
        case 8:
            break;
        }
        if (sub_02098C34(data_021F5038, 1) != 1) {
            sub_020996A4(data_021F5038);
            sub_02099F88(2);
            goto done;
        }
        response = data_021F5038->responseBuf;
        if (response == NULL) {
            sub_020996A4(data_021F5038);
            sub_02099F88(2);
            goto done;
        }
        data_021F502C->bodyWayport = allocFunc(data_02129A60, sub_0201DB5C(response) + 1);
        copy = data_021F502C->bodyWayport;
        if (copy == NULL) {
            sub_020996A4(data_021F5038);
            sub_02099F88(4);
            goto done;
        }
        sub_0201DC40(copy, response, sub_0201DB5C(response));
        sub_020996A4(data_021F5038);
        sub_02004B48(waitMs);
    }
done:
    if (url != NULL) {
        freeFunc(data_02129B1C, url, 0);
    }
    if (post != NULL) {
        freeFunc(data_02129B28, post, 0);
    }
    if (wait != NULL) {
        freeFunc(data_02129B34, wait, 0);
    }
}
