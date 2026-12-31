#include "types.h"

// DWCi_Http_ParseUrl (NitroDWC auth_http; hgss template): splits url ("http://" or "https://", host,
// optional ":port", "/path") into the connection

typedef struct {
    u8 pad[0x1024];
    char url[0x100];    // 0x1024
    char *host;         // 0x1124
    char *path;         // 0x1128
    s32 secure;         // 0x112c
    u16 port;           // 0x1130
} NasHttp;

u32 sub_0201db5c(const char *p);
char *sub_0201dc40(char *a, const char *b, u32 c);
char *sub_0201de44(const char *a, const char *b);
s32 sub_0201fb80(const char *p);
extern char data_02129854[];
extern char data_0212985C[];
extern char data_02129868[];
extern char data_0212986C[];

s32 func_arm9_02099040(NasHttp *http, const char *url)
{
    char *port = 0, *p;
    if (sub_0201db5c(url) >= 256) {
        return 0;
    }
    sub_0201dc40(http->url, url, 256);
    if (sub_0201db5c(url) != sub_0201db5c(http->url)) {
        return 0;
    }
    if (sub_0201de44(http->url, data_02129854)) {
        http->host = http->url + 7;
        http->secure = 0;
        http->port = 80;
    } else {
        p = sub_0201de44(http->url, data_0212985C);
        if (!p) {
            return 0;
        }
        http->host = p + 8;
        http->secure = 1;
        http->port = 443;
    }
    p = sub_0201de44(http->host, data_02129868);
    if (p) {
        *p = 0;
        port = p + 1;
    }
    p = sub_0201de44(http->host, data_0212986C);
    if (!p) {
        http->path = 0;
    } else {
        *p = 0;
        http->path = p + 1;
    }
    if (port) {
        http->port = sub_0201fb80(port);
    }
    return 1;
}
