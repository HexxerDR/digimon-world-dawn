#include "types.h"

/* DWCi_Http_ParseResponse (NitroDWC auth_http.c; hgss lib/NitroDWC template written literally). Parses the
   status code as "httpresult", then (only for 200 and !headerOnly) the header lines "label: value" and the
   body fields "label=value&...". */
typedef struct NasHttpEntryList {
    void *entry;
    int max;
    int count;
} NasHttpEntryList;

typedef struct NasHttp {
    u8 pad0[0x1a04];
    char *buffer;    /* 0x1a04 response.buffer */
    u8 pad1a08[0x1a34 - 0x1a08];
    u8 entry[0x100]; /* 0x1a34 */
} NasHttp;

extern char g_arm9_021297B0[]; /* "\r\n\r\n" */
extern char g_arm9_021297B8[]; /* " " */
extern char g_arm9_021297BC[]; /* "httpresult" */
extern char g_arm9_021297C8[]; /* "200" */
extern char g_arm9_021297CC[]; /* "\r\n" */
extern char g_arm9_021297D0[]; /* ": " */
extern char g_arm9_021297D4[]; /* "=" */
extern char g_arm9_021297D8[]; /* "&" */

void func_02007528(void *dst, u8 v, u32 n);                 /* MI_CpuFill8 */
char *func_0201DE44(const char *s, const char *pat);         /* strstr */
u32 func_0201DB5C(const char *s);                            /* strlen */
int func_0201DDD4(const char *a, const char *b, u32 n);      /* strncmp */
int func_02098EE4(NasHttp *http, NasHttpEntryList *list, char *label, char *value); /* DWCi_Http_AddEntry */

int func_arm9_02098C34(NasHttp *http, int headerOnly)
{
    char *vp1;
    char *vp7;
    char vc0;
    NasHttpEntryList list;
    char vc2;
    int vi0;
    char *vp3;
    char *vp4;
    char *vp5;
    char *vp0;
    char *vp2;
    char *vp6;
    char *status;
    char vc1;
    list.entry = http->entry;
    list.max = 0x20;
    list.count = 0;
    func_02007528(http->entry, 0, 0x100);
    vp3 = http->buffer;
    vp7 = func_0201DE44(vp3, g_arm9_021297B0);
    if (vp7 == NULL) {
        return 0;
    }
    vp6 = vp7 + 4 + func_0201DB5C(vp7 + 4);
    vp5 = func_0201DE44(vp3, g_arm9_021297B8);
    if (vp5 == NULL) {
        return 0;
    }
    status = vp5 + 1;
    vc1 = status[3];
    status[3] = 0;
    vi0 = func_02098EE4(http, &list, g_arm9_021297BC, status);
    if (vi0 != 1) {
        status[3] = vc1;
        return 0;
    }
    status[3] = vc1;
    if (headerOnly == 1 || func_0201DDD4(status, g_arm9_021297C8, 3) != 0) {
        return 1;
    }
    vp2 = func_0201DE44(status + 4, g_arm9_021297CC);
    if (vp2 == NULL) {
        return 0;
    }
    vp2 += 2;
    while (vp2[0] != '\r' && vp2[1] != '\n') {
        vp4 = func_0201DE44(vp2, g_arm9_021297D0);
        if (vp4 == NULL) {
            break;
        }
        vc0 = *vp4;
        *vp4 = 0;
        vp5 = vp4 + 2;
        vp1 = func_0201DE44(vp5, g_arm9_021297CC);
        if (vp1 == NULL) {
            *vp4 = vc0;
            break;
        }
        vc2 = *vp1;
        *vp1 = 0;
        if (func_02098EE4(http, &list, vp2, vp5) != 1) {
            *vp4 = vc0;
            *vp1 = vc2;
            return 0;
        }
        vp2 = vp5 + func_0201DB5C(vp5);
        *vp4 = vc0;
        *vp1 = vc2;
        vp2 += 2;
    }
    vp2 = vp7 + 4;
    if (vp2 < vp6) {
        do {
            vp0 = func_0201DE44(vp2, g_arm9_021297D4);
            if (vp0 == NULL) {
                break;
            }
            vc0 = *vp0;
            *vp0 = 0;
            vp3 = vp0 + 1;
            vp1 = func_0201DE44(vp3, g_arm9_021297D8);
            if (vp1 == NULL) {
                vp1 = func_0201DE44(vp3, g_arm9_021297CC);
            }
            if (vp1 != NULL) {
                vc2 = *vp1;
                *vp1 = 0;
            }
            if (func_02098EE4(http, &list, vp2, vp3) != 1) {
                *vp0 = vc0;
                if (vp1 != NULL) {
                    *vp1 = vc2;
                }
                return 0;
            }
            vp2 = vp3 + func_0201DB5C(vp3);
            *vp0 = vc0;
            vp2++;
            if (vp1 != NULL) {
                *vp1 = vc2;
            }
        } while (vp2 < vp6);
    }
    return 1;
}
