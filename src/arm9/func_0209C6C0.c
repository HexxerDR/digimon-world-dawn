#include "types.h"

// DWCi_GPRecvBuddyMessageCallback (NitroDWC dwc_main; pokebw2 template, older version with a leading check)

typedef struct {
    u8 pad00[0x24];
    s32 state;              // 0x24
    u8 pad28[0x369 - 0x28];
    volatile u8 matchType;  // 0x369
} DWCFriendsMatchControl;

typedef struct {
    s32 profile;
    s32 date;
    char *message;
} GPRecvBuddyMessageArg;

extern DWCFriendsMatchControl *g_arm9_021F50D8;
extern char g_arm9_0212A8CC[];
extern char g_arm9_0212A8D4[];

s32 func_0209F76C(void *connection, void *arg, void *param);
u32 func_0201DB5C(const char *p);
s32 func_0201A1C0(const void *a, const void *b, u32 n);
char *func_0201DE08(const char *p, s32 c);
char *func_0201DC40(char *dst, const char *src, u32 n);
u32 func_0201FA20(const char *p, char **end, s32 base);
void func_020A6628(void *connection, s32 profile, const char *text);

/* GameSpy callback: connection, message and the user parameter, all three handed on to the authorisation callback. */
void func_arm9_0209C6C0(void *connection, void *arg, void *param)
{
    GPRecvBuddyMessageArg *message = arg;
    char version[12] = { 0 };
    const char *text = message->message;
    u32 len;

    if (func_0209F76C(connection, message, param) != 0) {
        return;
    }
    if (func_0201A1C0(text, g_arm9_0212A8CC, func_0201DB5C(g_arm9_0212A8CC)) == 0) {
        text += func_0201DB5C(g_arm9_0212A8CC);
        len = func_0201DE08(text, 'v') - text;
        func_0201DC40(version, text, len);
        if (len <= 10 && func_0201FA20(version, NULL, 10) == 3) {
            text += len + 1;
            if (func_0201A1C0(text, g_arm9_0212A8D4, func_0201DB5C(g_arm9_0212A8D4)) == 0) {
                if (g_arm9_021F50D8->state == 5 ||
                    (g_arm9_021F50D8->state == 6 &&
                     (g_arm9_021F50D8->matchType == 2 || g_arm9_021F50D8->matchType == 3))) {
                    text += func_0201DB5C(g_arm9_0212A8D4);
                    func_020A6628(connection, message->profile, text);
                }
            }
        }
    }
}
