#include "types.h"

// DWCi_MatchedCallback (NitroDWC dwc_main; pokebw2 template, older version: looks up the own aid after a match)

typedef void (*MatchedCallback)(s32, s32, void *);
typedef void (*MatchedSCCallback)(s32, s32, s32, s32, s32, void *);

typedef struct {
    u8 pad00[0x24];
    s32 state;                          // 0x24
    u8 pad28[4];
    u8 aid;                             // 0x2c
    u8 pad2d[0x64 - 0x2d];
    s32 profileID;                      // 0x64
    u8 pad68[0x80 - 0x68];
    MatchedCallback matchedCallback;    // 0x80
    void *matchedParam;                 // 0x84
    MatchedSCCallback matchedSCCallback; // 0x88
    void *matchedSCParam;               // 0x8c
    u8 pad90[0x361 - 0x90];
    u8 numHosts;                        // 0x361
    u8 pad362[0x369 - 0x362];
    volatile u8 matchType;                     // 0x369
    u8 pad36a[0x448 - 0x36a];
    s32 pidList[0x2b];                  // 0x448
    s32 matchState;                     // 0x4f4
    u8 pad4f8[0x624 - 0x4f8];
    u8 aidList[0x20];                   // 0x624
    s32 aidBitmap;                      // 0x644
} DWCFriendsMatchControl;

extern DWCFriendsMatchControl *g_arm9_021F50D8;

void func_020A64F4(void);
void func_0209CD20(s32 a);
s32 func_0209CC84(u8 *p, s32 n);
void func_020A5F0C(void);

void func_arm9_0209C880(s32 error, s32 cancel, s32 self, s32 isServer, s32 index)
{
    s32 i;

    if (error == 0 && cancel) {
        if (g_arm9_021F50D8->matchState == 0) {
            func_020A64F4();
            func_0209CD20(3);
        }
    } else if (error == 0) {
        func_0209CD20(6);
        for (i = 0; i <= g_arm9_021F50D8->numHosts; i++) {
            if (g_arm9_021F50D8->profileID == g_arm9_021F50D8->pidList[i]) {
                g_arm9_021F50D8->aid = g_arm9_021F50D8->aidList[i];
                break;
            }
        }
    }
    g_arm9_021F50D8->aidBitmap = func_0209CC84(g_arm9_021F50D8->aidList, g_arm9_021F50D8->numHosts + 1);
    func_020A5F0C();
    if (g_arm9_021F50D8->matchType == 2 || g_arm9_021F50D8->matchType == 3) {
        g_arm9_021F50D8->matchedSCCallback(error, cancel, self, isServer, index, g_arm9_021F50D8->matchedSCParam);
    } else {
        g_arm9_021F50D8->matchedCallback(error, cancel, g_arm9_021F50D8->matchedParam);
    }
    if (error != 0 && g_arm9_021F50D8 != NULL && g_arm9_021F50D8->state == 5) {
        func_0209CD20(3);
    }
}
