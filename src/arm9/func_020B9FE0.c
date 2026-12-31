#include "types.h"

/* GameSpy gpiProfileListAdd (gpiProfile.c, older version with an assert) */

typedef struct {
    s32 profileId;
    s32 userId;
    s32 unk_08;
    void *cache;
    void *authSig;
    s32 requestCount;
    void *peerSig;
} GPIProfile;

typedef struct {
    void *profileTable;
    s32 num;
} GPIProfileList;

void sub_02019ad4(void *, void *, s32, s32);
s32 sub_020b9fa4(s32 **, s32, GPIProfile **);
void sub_020b0e50(void *, void *);

extern u8 data_0212C560[];
extern u8 data_0212C568[];

GPIProfile *func_arm9_020B9FE0(s32 **connection, s32 id)
{
    GPIProfileList *profileList = (GPIProfileList *)((u8 *)*connection + 0x428);
    GPIProfile *profile;

    if (!(id > 0)) {
        sub_02019ad4(data_0212C560, data_0212C568, 0, 0x2b5);
    }
    if (id <= 0) {
        return NULL;
    }
    if (sub_020b9fa4(connection, id, &profile)) {
        return profile;
    }
    {
    GPIProfile newProfile = { 0 };

    newProfile.profileId = id;
    newProfile.userId = 0;
    newProfile.cache = NULL;
    newProfile.authSig = NULL;
    newProfile.peerSig = NULL;
    newProfile.requestCount = 0;
    sub_020b0e50(profileList->profileTable, &newProfile);
    profileList->num++;
    if (sub_020b9fa4(connection, id, &profile)) {
        return profile;
    }
    return NULL;
    }
}
