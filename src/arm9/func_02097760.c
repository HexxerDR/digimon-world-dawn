#include "types.h"

/* DWCi_Auth_ReadResponse (NitroDWC auth_request.c; hgss lib/NitroDWC template written literally).
   Reads httpresult, returncd and the auth fields of the response. */
typedef struct AuthResponse {
    s32 error;          /* 0x1008 */
    char returncd[4];   /* 0x100c */
    char datetime[0xf]; /* 0x1010 */
    char locator[0x33]; /* 0x101f */
    char token[0x12d];  /* 0x1052 */
    char challenge[9];  /* 0x117f */
    char cookie[0x41];  /* 0x1188 */
    u8 pad[3];
} AuthResponse;

typedef struct AuthWork {
    u8 pad0[0x1008];
    AuthResponse response; /* 0x1008 */
    u8 pad11cc[0x1314 - 0x11cc];
    void *request;         /* 0x1314 */
} AuthWork;

extern AuthWork *g_arm9_021F5010; /* gDwcAuthState.work */
extern s32 g_arm9_021F500C;       /* gDwcAuthState.state */
extern int g_arm9_02134960;       /* errno */
extern char g_arm9_0212959C[];    /* "Date" */
extern char g_arm9_021295A4[];    /* "httpresult" */
extern char g_arm9_021295B0[];    /* "returncd" */
extern char g_arm9_021295BC[];    /* "token" */
extern char g_arm9_021295C4[];    /* "locator" */
extern char g_arm9_021295CC[];    /* "challenge" */
extern char g_arm9_021295D8[];    /* "datetime" */
extern char g_arm9_021295E4[];    /* "Set-Cookie" */

char *func_02098BE0(void *http, const char *label);                       /* DWCi_Http_GetEntry */
void func_0209B2DC(char *date);                                           /* DWCi_ParseServerDate */
long func_0201FB80(const char *s);                                        /* atol */
int func_02098B8C(void *http, const char *label, char *dst, int size);    /* DWCi_Http_GetBase64Entry */
int func_02098B4C(void *http, const char *label, char *dst, int size);    /* DWCi_Http_GetStringEntry */
long func_0201FAB8(const char *s, char **end, int base);                  /* strtol */
u32 func_0201DB5C(const char *s);                                         /* strlen */

int func_arm9_02097760(void)
{
    char *end = NULL;
    long code;
    long value;
    AuthWork *work;
    end = func_02098BE0(g_arm9_021F5010->request, g_arm9_0212959C);
    if (end != NULL) {
        func_0209B2DC(end);
    }
    end = NULL;
    g_arm9_02134960 = 0;
    code = func_0201FB80(func_02098BE0(g_arm9_021F5010->request, g_arm9_021295A4));
    if (g_arm9_02134960 == 0x22) {
        g_arm9_021F5010->response.error = 20101;
        return 12;
    }
    if (code != 200) {
        g_arm9_021F5010->response.error = code + 23000;
        return 18;
    }
    if ((int)func_02098B8C(g_arm9_021F5010->request, g_arm9_021295B0, g_arm9_021F5010->response.returncd, 4) <= 0) {
        g_arm9_021F5010->response.error = 20101;
        return 14;
    }
    value = func_0201FAB8(g_arm9_021F5010->response.returncd, &end, 10);
    work = g_arm9_021F5010;
    if (end != work->response.returncd + func_0201DB5C(work->response.returncd)) {
        work->response.error = 20101;
        return 12;
    }
    work->response.error = value + 20000;
    if (value < 100) {
        g_arm9_021F5010->response.token[0] = 0;
        g_arm9_021F5010->response.locator[0] = 0;
        g_arm9_021F5010->response.challenge[0] = 0;
        g_arm9_021F5010->response.datetime[0] = 0;
        g_arm9_021F5010->response.cookie[0] = 0;
        func_02098B8C(g_arm9_021F5010->request, g_arm9_021295BC, g_arm9_021F5010->response.token, 0x12d);
        func_02098B8C(g_arm9_021F5010->request, g_arm9_021295C4, g_arm9_021F5010->response.locator, 0x33);
        func_02098B8C(g_arm9_021F5010->request, g_arm9_021295CC, g_arm9_021F5010->response.challenge, 9);
        func_02098B8C(g_arm9_021F5010->request, g_arm9_021295D8, g_arm9_021F5010->response.datetime, 0xf);
        func_02098B4C(g_arm9_021F5010->request, g_arm9_021295E4, g_arm9_021F5010->response.cookie, 0x41);
        g_arm9_021F5010->response.cookie[0x2B] = 0;
        if (value != 40) {
            g_arm9_021F500C = 1;
        } else {
            g_arm9_021F500C = 2;
        }
    }
    return 0;
}
