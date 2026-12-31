#include "types.h"

/* NitroDWC auth_request.c: DWCi_Auth_HandleResponse (hgss template) */

typedef void *(*NasAllocFunc_)(void *, u32);
typedef void (*NasFreeFunc_)(void *, void *, u32);

typedef struct {
    u16 ingamesn[26]; /* 0x00 */
    char gsbrcd[12]; /* 0x34 */
    NasAllocFunc_ alloc; /* 0x40 */
    NasFreeFunc_ free; /* 0x44 */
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
extern u8 data_021F5014[];
extern char data_02129600[];
extern char data_021295F0[];
extern s32 sub_02098C34(void *request, s32 b);
extern s32 sub_02097760(void);
extern s32 sub_020AA1B8(u8 *a, void *b);
extern void sub_020AA018(u8 *a);
extern void sub_020AA208(void *a);

int func_arm9_02097A68(void) {
    NasAllocFunc_ alloc = g_arm9_021F5010->params.alloc;
    NasFreeFunc_ free = g_arm9_021F5010->params.free;
    void *block;
    s32 error;
    if (sub_02098C34(g_arm9_021F5010->request, 0) != 1) {
        g_arm9_021F5010->response.error = 20100;
        return 14;
    }
    if (sub_02097760() != 0) {
        return 14;
    }
    error = g_arm9_021F5010->response.error;
    if (error < 20100) {
        if (error == 20002) {
            block = alloc(data_021295F0, 0x71f);
            if (!block) {
                g_arm9_021F5010->response.error = 20100;
                return 2;
            }
            if (sub_020AA1B8(data_021F5014, (void *)(((u32)block + 31) & ~31u)) != 1) {
                free(data_02129600, block, 0);
                g_arm9_021F5010->response.error = 20100;
                return 15;
            }
            free(data_02129600, block, 0);
        }
        return 21;
    }
    switch (error) {
    case 20104: {
        sub_020AA018(data_021F5014);
        g_arm9_021F5010->response.error = 20104;
        return 16;
    }
    case 20108: {
        block = alloc(data_021295F0, 0x700);
        if (!block) {
            g_arm9_021F5010->response.error = 20108;
            return 17;
        }
        sub_020AA208((void *)(((u32)block + 31) & ~31u));
        free(data_02129600, block, 0);
        g_arm9_021F5010->response.error = 20108;
        return 17;
    }
    default:
        return 18;
    }
}