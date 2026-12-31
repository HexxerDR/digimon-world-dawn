#include "types.h"

/* DWCi_GPGetInfoCallback (NitroDWC dwc_login.c; older than the pokebw2 template) */
typedef struct LoginId_0209DD10 {
    u32 w[3];
} LoginId_0209DD10;

typedef struct UserData_0209DD10 {
    u8 pad_00[4];
    LoginId_0209DD10 pseudo;      /* 0x04 */
} UserData_0209DD10;

typedef struct State_0209DD10 {
    u8 pad_00[4];
    int state;                    /* 0x04 */
    u8 pad_08[0x0c - 0x08];
    u32 gameCode;                 /* 0x0c */
    u8 pad_10[0x1c - 0x10];
    UserData_0209DD10 *userdata;  /* 0x1c */
    u8 pad_20[0x3c - 0x20];
    LoginId_0209DD10 tempLoginId; /* 0x3c */
    u8 a[0x100];                  /* 0x48 */
    u8 b[1];                      /* 0x148 */
} State_0209DD10;

typedef struct GetInfoArg_0209DD10 {
    int result;          /* 0x00 */
    int profile;         /* 0x04 */
    u8 pad_08[0x8e - 0x08];
    char lastname[1];    /* 0x8e */
} GetInfoArg_0209DD10;

extern State_0209DD10 *g_arm9_021F5264;
extern void *g_arm9_021F5260;
extern void (*g_arm9_021F5268)(void *, void *, void *);
extern u8 g_arm9_0209E368[];

void func_020971A8(LoginId_0209DD10 *id, u32 gameCode, char *userName);
int func_020B24EC(void *connection, int info, char *value);
int func_0209E498(int error);
int func_020B2558(void *connection, int profile, int a, int b, void *callback, void *param);
void func_020B2710(void *connection);
void func_0209E0E8(void *callback, void *param);
int func_0201DCC0(const char *a, const char *b);
void func_02096E50(UserData_0209DD10 *userdata, LoginId_0209DD10 *id, int profile);

void func_arm9_0209DD10(void *connection, GetInfoArg_0209DD10 *arg, void *param)
{
    char loginName[0x15];
    char userName[0x15];
    char tempName[0x15];

    if (arg->result == 0) {
        if (g_arm9_021F5264->state == 3) {
            if (arg->lastname[0] == 0) {
                func_020971A8(&g_arm9_021F5264->userdata->pseudo, g_arm9_021F5264->gameCode, loginName);
                if (func_0209E498(func_020B24EC(connection, 0x705, loginName)) != 0) {
                    return;
                }
                g_arm9_021F5264->state = 4;
                if (func_0209E498(func_020B2558(connection, arg->profile, 0, 0, (void *)func_arm9_0209DD10, NULL)) != 0) {
                    return;
                }
            } else {
                func_020B2710(connection);
                func_0209E0E8(g_arm9_0209E368, NULL);
                g_arm9_021F5264->state = 1;
            }
        } else if (g_arm9_021F5264->state == 4) {
            func_020971A8(&g_arm9_021F5264->userdata->pseudo, g_arm9_021F5264->gameCode, userName);
            if (func_0201DCC0(arg->lastname, userName) == 0) {
                func_020971A8(&g_arm9_021F5264->tempLoginId, g_arm9_021F5264->gameCode, tempName);
                func_02096E50(g_arm9_021F5264->userdata, &g_arm9_021F5264->tempLoginId, arg->profile);
                func_020B2710(connection);
                g_arm9_021F5268(g_arm9_021F5264->a, g_arm9_021F5264->b, g_arm9_021F5260);
                return;
            }
            if (func_0209E498(func_020B2558(connection, arg->profile, 0, 0, (void *)func_arm9_0209DD10, NULL)) != 0) {
                return;
            }
        }
    }
}
