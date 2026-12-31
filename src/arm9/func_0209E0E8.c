#include "types.h"

/* DWCi_StartAuth (NitroDWC dwc_login.c; hgss template) */
typedef unsigned long long u64;

typedef struct LoginId_0209E0E8 {
    u32 w[3];
} LoginId_0209E0E8;

typedef struct UserData_0209E0E8 {
    u8 pad_00[4];
    LoginId_0209E0E8 tempLoginId; /* 0x04 */
    LoginId_0209E0E8 loginId;     /* 0x10 */
    u8 pad_1c[0x24 - 0x1c];
    u32 gameCode;                 /* 0x24 */
} UserData_0209E0E8;

typedef struct State_0209E0E8 {
    u8 pad_00[0x0c];
    u32 gameCode;                 /* 0x0c */
    u16 *playerName;              /* 0x10 */
    u8 pad_14[0x1c - 0x14];
    UserData_0209E0E8 *userData;  /* 0x1c */
    u8 pad_20[0x24 - 0x20];
    void *auth;                   /* 0x24 */
    u64 authTick;                 /* 0x28 */
    u8 pad_30[0x3c - 0x30];
    LoginId_0209E0E8 loginId;     /* 0x3c */
    u8 pad_48[0x248 - 0x48];
    char userName[9];             /* 0x248 */
    char gsbrcd[12];              /* 0x251 */
} State_0209E0E8;

typedef struct AuthParams_0209E0E8 {
    u16 ingamesn[26];  /* 0x00 */
    char gsbrcd[12];   /* 0x34 */
    void *alloc;       /* 0x40 */
    void *free;        /* 0x44 */
} AuthParams_0209E0E8;

extern State_0209E0E8 *g_arm9_021F5264;
extern void *g_arm9_021F5268;
extern void *g_arm9_021F5260;

void func_02007528(void *p, u8 v, u32 n);
s32 func_02096FBC(UserData_0209E0E8 *u);
void func_020971A8(LoginId_0209E0E8 *id, u32 gameCode, char *userName);
s32 func_02096FCC(LoginId_0209E0E8 *id);
s32 func_02096FEC(LoginId_0209E0E8 *id);
void func_0209705C(LoginId_0209E0E8 *id);
u64 func_02006490(void);
void func_020974C4(LoginId_0209E0E8 *id, u32 pid);
s32 func_0209BFF0(const u16 *s);
void func_020075BC(const void *src, void *dst, u32 len);
char *func_0201DB78(char *dst, const char *src);
void *func_0209BAD8(s32 a, u32 size, s32 align);
void func_02098324(AuthParams_0209E0E8 *params, void *auth);
void func_0209BAF8(void);
void func_0209BAB8(void);

void func_arm9_0209E0E8(void *callback, void *param)
{
    AuthParams_0209E0E8 params;
    void *auth;

    func_02007528(&params, 0, sizeof(params));
    g_arm9_021F5268 = callback;
    g_arm9_021F5260 = param;
    if (func_02096FBC(g_arm9_021F5264->userData)) {
        func_020971A8(&g_arm9_021F5264->userData->loginId, g_arm9_021F5264->userData->gameCode, g_arm9_021F5264->userName);
    } else {
        if (!func_02096FCC(&g_arm9_021F5264->loginId)) {
            if (func_02096FEC(&g_arm9_021F5264->userData->tempLoginId)) {
                g_arm9_021F5264->loginId = g_arm9_021F5264->userData->tempLoginId;
            } else {
                func_0209705C(&g_arm9_021F5264->loginId);
            }
        } else {
            func_020974C4(&g_arm9_021F5264->loginId, (u32)((func_02006490() * 0x5D588B656C078965ULL + 0x269EC3) >> 32));
        }
        func_020971A8(&g_arm9_021F5264->loginId, g_arm9_021F5264->gameCode, g_arm9_021F5264->userName);
    }
    func_020075BC(g_arm9_021F5264->playerName, params.ingamesn, func_0209BFF0(g_arm9_021F5264->playerName) * 2 + 2);
    func_0201DB78(params.gsbrcd, g_arm9_021F5264->gsbrcd);
    params.alloc = (void *)func_0209BAF8;
    params.free = (void *)func_0209BAB8;
    auth = func_0209BAD8(0, 0x1c10, 4);
    g_arm9_021F5264->auth = auth;
    g_arm9_021F5264->authTick = func_02006490();
    func_02098324(&params, auth);
}
