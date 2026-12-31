#include "types.h"

/* NitroDWC auth: DWCi_Http_Thread (older version: no hostip store, 11 root CAs) */
typedef unsigned long long u64_t;

typedef struct {
    u8 pad0[0x800];
    char *hostname;
    u8 pad804[0xc];
    s32 (*validateCertificate)(void *, void *, s32);
    u8 pad814[0x830 - 0x814];
} DWCHttpSslConnection;

typedef struct {
    u8 pad0[0xc];
    DWCHttpSslConnection *con;
    u8 pad10[0x64 - 0x10];
} CPSSoc;

typedef struct {
    u8 *buffer;
    u8 *write_index;
    u8 *buffer_tail;
    s32 length;
} DWCHttpBuffer;

typedef struct {
    u8 pad0[0x101c];
    s32 timeout; /* 0x101c */
    s32 error; /* 0x1020 */
    u8 pad1024[0x1124 - 0x1024];
    char *hostname; /* 0x1124 */
    u8 pad1128[4];
    s32 ssl_enabled; /* 0x112c */
    u16 port; /* 0x1130 */
    u8 pad1132[2];
    CPSSoc soc; /* 0x1134 */
    DWCHttpSslConnection con; /* 0x1198 */
    u8 pad19c8[0x19f4 - 0x19c8];
    char *reqbuffer; /* 0x19f4 */
    u8 pad19f8[0x1a04 - 0x19f8];
    DWCHttpBuffer rep; /* 0x1a04 */
    u8 content_len_mutex[0x18]; /* 0x1a14 */
    s32 content_len; /* 0x1a2c */
    s32 receivedbody_len; /* 0x1a30 */
} DWCHttp;

extern u32 data_021F34A0; /* CPSMyIp */
extern u8 data_0212974C[];

void sub_02099bb4(DWCHttp *);
u32 sub_02099ba0(DWCHttp *);
void sub_02087658(void);
void sub_02007528(void *, s32, u32);
s32 func_02099318(void *, void *, s32);
void sub_020915f8(void *, s32);
void sub_0208e25c(s32);
void sub_0208768c(u16, u16, u32);
s32 sub_02087448(void);
void sub_02087638(void);
void sub_02087724(void);
u32 sub_0201db5c(const char *);
u32 sub_02086b44(u8 *, u32);
void sub_02086a60(void);
s32 sub_02099c10(DWCHttp *);
u64_t func_02006490(void);
s32 sub_02086ab0(void);
u8 *sub_0208714c(u32 *);
void sub_020075bc(const void *, void *, u32);
void sub_02005b98(void *);
void sub_02005b28(void *);
s32 sub_02099aa0(DWCHttp *);
void sub_02087040(u32);
void sub_02087354(void);
void sub_020872c0(void);

void func_arm9_02099770(DWCHttp *http)
{
    int size;
    int room;
    char *request;
    u8 *data;
    int timeout;
    u32 length;
    CPSSoc *soc;
    DWCHttpSslConnection *con;
    u32 ip;
    DWCHttpBuffer *response;
    u64_t lastData;
    int headersDone;

    soc = &http->soc;
    con = &http->con;
    response = &http->rep;
    headersDone = 0;
    if (http->timeout > 0) {
        timeout = http->timeout;
    } else {
        timeout = 60000;
    }
    sub_02099bb4(http);
    ip = sub_02099ba0(http);
    if (ip == 0) {
        http->error = 2;
        return;
    }
    sub_02087658();
    if (http->ssl_enabled == 1) {
        sub_02007528(con, 0, sizeof(DWCHttpSslConnection));
        con->validateCertificate = func_02099318;
        con->hostname = http->hostname;
        soc->con = con;
        sub_020915f8(data_0212974C, 11);
        sub_0208e25c(TRUE);
    }
    sub_0208768c(0, http->port, ip);
    if (sub_02087448() != 0) {
        http->error = 3;
        sub_02087638();
        sub_02087724();
        return;
    }
    request = http->reqbuffer;
    length = sub_02086b44((u8 *)request, sub_0201db5c(request));
    if ((s32)length <= 0) {
        http->error = 5;
        goto cleanup;
    }
    sub_02086a60();
    if (!sub_02099c10(http)) {
        http->error = 7;
        goto cleanup;
    }
    response->write_index = response->buffer;
    response->buffer_tail = response->buffer + response->length;
    lastData = func_02006490();
    for (;;) {
        if (data_021F34A0 == 0) {
            http->error = 5;
            goto cleanup;
        }
        length = sub_02086ab0();
        if ((s32)length < 0) {
            break;
        }
        if ((s32)length > 0) {
            lastData = func_02006490();
            data = sub_0208714c(&length);
            if (data == NULL) {
                break;
            }
            room = response->buffer_tail - 1 - response->write_index;
            size = (int)length < room ? length : room;
            sub_020075bc(data, response->write_index, size);
            response->write_index += size;
            *response->write_index = 0;
            if (headersDone == 1) {
                sub_02005b98(http->content_len_mutex);
                http->receivedbody_len += size;
                sub_02005b28(http->content_len_mutex);
            } else {
                headersDone = sub_02099aa0(http);
            }
            if (length > size) {
                sub_02087040(length);
                break;
            }
            sub_02087040(size);
        }
        if (http->content_len >= 0 && http->receivedbody_len >= http->content_len) {
            break;
        }
        if (((func_02006490() - lastData) * 64) / 33514 > timeout) {
            http->error = 6;
            goto cleanup;
        }
        if (!sub_02099c10(http)) {
            http->error = 7;
            goto cleanup;
        }
    }
    sub_02087354();
    sub_020872c0();
    sub_02087638();
    sub_02087724();
    http->error = 8;
    return;
cleanup:
    sub_02087354();
    sub_020872c0();
    sub_02087638();
    sub_02087724();
}
