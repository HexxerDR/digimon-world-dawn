/* link.c, 19 functions, arm9 0x020D9A2C-0x020D9D24: what the jobs of two connected consoles use: Link_ for the connection itself,
 * LinkPartner_ for what is known of the other player, LinkTraining_ for the Digimon that come back from the training at a friend's:
 * one record as the Digimon was before the training, one as it is after it. */
#include "types.h"
#include "shared/heap.h"
#include "shared/nitro_sdk.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/wireless.h"

/* ---- constants ---- */

enum {
    ROSTER_CHANGED = 0x200          /* place of FriendRoster.changed in SaveData.friendRoster */
};

/* ---- variables ---- */

/* 0x021F819C result of the training, 0 = none */
WirelessPair *gLinkTrainingResult;
/* 0x021F8198 the partner's Digimon, farms and goods, 0 = none */
WirelessParty *gLinkPartnerFarms;
/* 0x021F81A0 */
WirelessProfile gLinkPartnerProfile;

/* ---- functions ---- */

/* 0x020D9A2C The job is broken off */
void Link_SetFailed(void)
{
    Flag_Set(FLAG_LINK_FAILED);
}

/* 0x020D9A40 Before a job */
void Link_ClearFailed(void)
{
    Flag_Clear(FLAG_LINK_FAILED);
}

/* 0x020D9A54 1 = the job was broken off */
s32 Link_HasFailed(void)
{
    return Flag_Test(FLAG_LINK_FAILED) != 0;
}

/* 0x020D9A74 1 = the partner has set its receive function, so that a block can be sent */
s32 Link_IsPartnerReady(void)
{
    return Session_Test(WIRELESS_IS_PARTNER_READY);
}

/* 0x020D9A84 Sends a block, which has to stay where it is until Link_IsSending says 0. tag: number that says what it is. Answer: 0 = not
 * accepted, another one is still on its way */
s32 Link_Send(const void *data, s32 size, s32 tag)
{
    return Session_Send(data, size, tag);
}

/* 0x020D9A90 1 = a block is being sent */
u32 Link_IsSending(void)
{
    return Session_IsSending();
}

/* 0x020D9A9C Sets the function that runs when a block has arrived, 0 = none */
void Link_SetReceiver(void *onReceive)
{
    Session_SetReceiver(onReceive);
}

/* 0x020D9AA8 The block that has arrived */
void *Link_GetReceived(void)
{
    return Session_GetReceived();
}

/* 0x020D9AB4 1 for one of the two consoles, 0 for the other: by local wireless the one that has waited for a player is the host, over the
 * Wi-Fi Connection the one with the lower number */
s32 Link_IsHost(void)
{
    return Session_Test(WIRELESS_IS_HOST);
}

/* 0x020D9AC4 The connection screens save the game before they close */
void Link_RequestSave(void)
{
    gSaveData.friendRoster[ROSTER_CHANGED] = 1;
}

/* 0x020D9AD8 Keeps the partner's profile, a WirelessProfile; 0 = empties it */
void LinkPartner_SetProfile(void *profile)
{
    if (profile == 0) {
        MI_CpuFill8(&gLinkPartnerProfile, 0, sizeof(WirelessProfile));
        gLinkPartnerProfile.received = 0;
        return;
    }
    MI_CpuCopy8(profile, &gLinkPartnerProfile, sizeof(WirelessProfile));
    gLinkPartnerProfile.received = 1;
}

/* 0x020D9B24 The partner's profile, a WirelessProfile */
void *LinkPartner_GetProfile(void)
{
    return &gLinkPartnerProfile;
}

/* 0x020D9B30 1 = the session is one of DS Wireless Communications, 0 = of the Wi-Fi Connection, or there is none */
s32 Link_IsLocal(void)
{
    return Session_GetMode() == WIRELESS_MODE_LOCAL;
}

/* 0x020D9B48 Makes the empty block for LinkTraining_GetResult */
void LinkTraining_CreateResult(void)
{
    if (gLinkTrainingResult != 0) {
        LinkTraining_FreeResult();
    }
    gLinkTrainingResult = HeapAlloc(sizeof(WirelessPair), 4);
    MI_CpuFill8(gLinkTrainingResult, 0, sizeof(WirelessPair));
    gLinkTrainingResult->received = 0;
}

/* 0x020D9BE0 Frees it */
void LinkTraining_FreeResult(void)
{
    if (gLinkTrainingResult != 0) {
        HeapFree(gLinkTrainingResult);
        gLinkTrainingResult = 0;
    }
}

/* 0x020D9C24 The two records of the Digimon that came back, before and after the training, a WirelessPair; 0 = none.
 * TradeScreen_OfferReturn of overlay 12 fills them */
void *LinkTraining_GetResult(void)
{
    return gLinkTrainingResult;
}

/* 0x020D9C34 Makes the empty block for LinkPartner_GetFarms */
void LinkPartner_CreateFarms(void)
{
    if (gLinkPartnerFarms != 0) {
        LinkPartner_FreeFarms();
    }
    gLinkPartnerFarms = HeapAlloc(sizeof(WirelessParty), 4);
    MI_CpuFill8(gLinkPartnerFarms, 0, sizeof(WirelessParty));
    gLinkPartnerFarms->received = 0;
}

/* 0x020D9CD0 Frees it */
void LinkPartner_FreeFarms(void)
{
    if (gLinkPartnerFarms != 0) {
        HeapFree(gLinkPartnerFarms);
        gLinkPartnerFarms = 0;
    }
}

/* 0x020D9D14 The partner's Digimon, farms and goods, a WirelessParty; 0 = none */
void *LinkPartner_GetFarms(void)
{
    return gLinkPartnerFarms;
}
