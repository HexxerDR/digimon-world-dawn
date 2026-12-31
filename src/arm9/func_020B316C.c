#include "types.h"

/* GameSpy GP: gpiDeleteBuddy (older version: always sends the request, no buddyStatusInfo)
   its callback gpiFixBuddyIndices (0x020B331C, static in the original) is the library unit gpiBuddy */
typedef struct {
    s32 buddyIndex;
    u8 pad4[4];
    char *statusString;
    char *locationString;
} GPIBuddyStatus;

typedef struct {
    s32 profileId;
    u8 pad4[4];
    GPIBuddyStatus *buddyStatus;
} GPIProfile;

typedef struct {
    u8 pad0[0x198];
    s32 sessKey;
    u8 pad19c[0x1f4 - 0x19c];
    u8 outputBuffer[0x430 - 0x1f4];
    s32 numBuddies;
} GPIConnection;

extern char data_0212B750[];
extern char data_0212B764[];
extern char data_0212B770[];
extern char data_0212B77C[];
extern char data_0212B78C[];
extern char data_0212B794[];
extern char data_0212B7A0[];
extern char data_0212B7AC[];

void sub_02019ad4(void *, void *, s32, s32);
s32 sub_020b9fa4(GPIConnection **, s32, GPIProfile **);
void sub_020bc8a8(GPIConnection **, char *);
void sub_020b4958(GPIConnection **, void *, char *);
void sub_020b4920(GPIConnection **, void *, s32);
void sub_0209b9e0(void *);
s32 sub_020b9da8(GPIProfile *);
void sub_020b9f5c(GPIConnection **, GPIProfile *);
void sub_020b9e48(GPIConnection **, s32 (*)(GPIConnection **, GPIProfile *, void *), void *);

extern s32 gpiFixBuddyIndices(GPIConnection **connection, GPIProfile *profile, void *data);

s32 func_arm9_020B316C(GPIConnection **connection, s32 profile)
{
    GPIConnection *iconnection = *connection;
    GPIProfile *pProfile;
    GPIBuddyStatus *buddyStatus;
    s32 index;

    if (!sub_020b9fa4(connection, profile, &pProfile)) {
        sub_020bc8a8(connection, data_0212B750);
        return 2;
    }
    sub_020b4958(connection, &iconnection->outputBuffer, data_0212B764);
    sub_020b4958(connection, &iconnection->outputBuffer, data_0212B770);
    sub_020b4920(connection, &iconnection->outputBuffer, iconnection->sessKey);
    sub_020b4958(connection, &iconnection->outputBuffer, data_0212B77C);
    sub_020b4920(connection, &iconnection->outputBuffer, pProfile->profileId);
    sub_020b4958(connection, &iconnection->outputBuffer, data_0212B78C);
    buddyStatus = pProfile->buddyStatus;
    if (buddyStatus != NULL) {
        index = buddyStatus->buddyIndex;
        if (!(index >= 0)) {
            sub_02019ad4(data_0212B794, data_0212B7A0, 0, 0x1fd);
        }
        sub_0209b9e0(pProfile->buddyStatus->statusString);
        pProfile->buddyStatus->statusString = NULL;
        sub_0209b9e0(pProfile->buddyStatus->locationString);
        pProfile->buddyStatus->locationString = NULL;
        sub_0209b9e0(pProfile->buddyStatus);
        pProfile->buddyStatus = NULL;
        if (sub_020b9da8(pProfile)) {
            sub_020b9f5c(connection, pProfile);
        }
        iconnection->numBuddies--;
        if (!(iconnection->numBuddies >= 0)) {
            sub_02019ad4(data_0212B7AC, data_0212B7A0, 0, 0x204);
        }
        sub_020b9e48(connection, gpiFixBuddyIndices, (void *)index);
    }
    return 0;
}
