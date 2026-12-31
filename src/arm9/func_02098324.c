#include "types.h"

/* NitroDWC auth_client.c: DWCi_Auth_Start (hgss template) */

typedef void *(*NasAllocFunc_)(void *, u32);

typedef struct {
    u16 ingamesn[26]; /* 0x00 */
    char gsbrcd[12]; /* 0x34 */
    NasAllocFunc_ alloc; /* 0x40 */
    void *free; /* 0x44 */
} AuthParams_;

typedef struct {
    s32 error;
    u8 rest[0x1c4 - 4];
} AuthResult_;

typedef struct {
    u8 pad0[0x1004];
    s32 result; /* 0x1004 */
    AuthResult_ response; /* 0x1008 */
    AuthParams_ params; /* 0x11cc */
    u8 pad1214[0x1314 - 0x1214];
    void *request; /* 0x1314 */
    u8 pad1318[0x13f4 - 0x1318];
} AuthWork_;

extern AuthWork_ *g_arm9_021F5010; /* gDwcAuthState.work */
extern s32 g_arm9_021F500C; /* gDwcAuthState.state */
extern s32 g_arm9_021F5008; /* gDwcAuthState.mode */
extern char data_0212963C[];
extern void sub_02007528(void *a, u8 b, s32 c);
extern s32 sub_02097F44(s32 a);
extern void sub_02098270(void);

s32 func_arm9_02098324(AuthParams_ *params, void *request) {
    AuthWork_ *work;
    NasAllocFunc_ alloc = params->alloc;
    if (g_arm9_021F5010) {
        return 2;
    }
    g_arm9_021F5010 = alloc(data_0212963C, 0x13F4);
    if (!g_arm9_021F5010) {
        return 2;
    }
    sub_02007528(g_arm9_021F5010, 0, 0x13F4);
    g_arm9_021F5010->request = request;
    g_arm9_021F500C = 0;
    sub_02007528(&g_arm9_021F5010->response, 0, 0x1C4);
    g_arm9_021F5010->response.error = 20100;
    work = g_arm9_021F5010;
    work->params = *params;
    work->params.ingamesn[25] = 0;
    g_arm9_021F5010->params.gsbrcd[11] = 0;
    g_arm9_021F5010->result = sub_02097F44(1);
    if (g_arm9_021F5010->result) {
        return g_arm9_021F5010->result;
    }
    g_arm9_021F5008 = 0;
    sub_02098270();
    return 0;
}
