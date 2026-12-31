#include "types.h"

/* GameSpy GP: gpiProcessGetInfo (older version: assert on the profile id, cache cleared after the lookup) */
typedef struct {
    void *callback;
    void *param;
} GPICallback;

typedef struct {
    s32 type;
    u8 pad4[8];
    GPICallback callback;
} GPIOperation;

typedef struct GPIPeer {
    s32 state;
    u8 pad4[8];
    s32 profile;
    u8 pad10[0x3c - 0x10];
    struct GPIPeer *pnext;
} GPIPeer;

typedef struct {
    u8 pad0[0x100];
    s32 infoCaching;
    u8 pad104[0x434 - 0x104];
    GPIPeer *peerList;
} GPIConnection;

typedef struct {
    u8 pad0[0x18];
    char *peerSig;
} GPIProfile;

typedef struct {
    char *nick;
    char *uniquenick;
    char *email;
    char *firstname;
    char *lastname;
    char *homepage;
    s32 icquin;
    char zipcode[11];
    char countrycode[3];
    u8 pad2a[2];
    float longitude;
    float latitude;
    char place[128];
    s32 birthday;
    s32 birthmonth;
    s32 birthyear;
    s32 sex;
    s32 publicmask;
    char *aimname;
    s32 pic;
    s32 occupationid;
    s32 industryid;
    s32 incomeid;
    s32 marriedid;
    s32 childcount;
    s32 interests1;
    s32 ownership1;
    s32 conntypeid;
} GPIInfoCache;

typedef struct {
    s32 result;
    s32 profile;
    u8 pad8[0x204 - 8];
} GPGetInfoResponseArg;

extern char data_0212BF6C[];
extern char data_0212BF94[];
extern char data_0212BFC4[];
extern char data_0212BFE0[];
extern char data_0212BFE8[];
extern char data_0212BFF8[];
extern char data_0212C00C[];
extern char data_0212C018[];
extern char data_0212C024[];
extern char data_0212C030[];
extern char data_0212C054[];
extern char data_0212C070[];
extern char data_0212C078[];
extern char data_0212C0B8[];
extern char data_0212C0C0[];
extern char data_0212C0C8[];
extern char data_0212C0D0[];
extern char data_0212C0D8[];
extern char data_0212C0E0[];
extern char data_0212C0E8[];
extern char data_0212C0F0[];
extern char data_0212C1C4[];
extern char data_0212C1CC[];
extern char data_0212C1FC[];
extern char data_0212C20C[];
extern char data_0212C218[];
extern char data_0212C220[];
extern char data_0212C228[];
extern char data_0212C230[];
extern char data_0212C238[];
extern char data_0212C240[];
extern char data_0212C248[];

void sub_02019ad4(void *, void *, s32, s32);
s32 sub_020bccb4(GPIConnection **, const char *, s32);
s32 sub_0201ddd4(const char *, const char *, s32);
void sub_020bc8bc(GPIConnection **, s32, char *);
void sub_020b4ebc(GPIConnection **, s32, s32);
s32 sub_020bcbac(const char *, const char *, char *, s32);
s32 sub_0201fb80(const char *);
s32 sub_020b9fa4(GPIConnection **, s32, GPIProfile **);
double sub_0201f1dc(const char *);
s32 sub_020b8294(GPIConnection **, s32, s32 *, s32 *, s32 *);
GPIProfile *sub_020b9fe0(GPIConnection **, s32);
void sub_0209b9e0(void *);
char *sub_020b1bc4(const char *);
void sub_020b6744(GPIConnection **, GPIProfile *, GPIInfoCache *);
void *sub_0209ba14(u32);
void sub_020bc8a8(GPIConnection **, char *);
void sub_020b8090(GPIInfoCache *, GPGetInfoResponseArg *);
s32 sub_020b4e10(GPIConnection **, GPICallback, void *, GPIOperation *, s32);
void sub_020b8640(GPIConnection **, GPIOperation *);

s32 func_arm9_020B7878(GPIConnection **connection, GPIOperation *operation, const char *input)
{
    char buffer[0x40];
    char nick[31];
    char uniquenick[21];
    char email[51];
    char firstname[31];
    char lastname[31];
    char aimname[51];
    GPIInfoCache cache;
    char homepage[76];
    GPIProfile *profile;
    GPICallback callback;
    GPGetInfoResponseArg *arg;
    int pid;
    GPIConnection *iconnection;
    GPIPeer *peer;
    s32 saveSig;
    int result;

    iconnection = *connection;
    if (sub_020bccb4(connection, input, 1)) {
        return 4;
    }
    if (sub_0201ddd4(input, data_0212C1C4, 4) != 0) {
        sub_020bc8bc(connection, 1, data_0212C1CC);
        sub_020b4ebc(connection, 3, 1);
        return 3;
    }
    if (!sub_020bcbac(input, data_0212BF94, buffer, 0x40)) {
        sub_020bc8bc(connection, 1, data_0212C1CC);
        sub_020b4ebc(connection, 3, 1);
        return 3;
    }
    pid = sub_0201fb80(buffer);
    if (!(pid > 0)) {
        sub_02019ad4(data_0212C1FC, data_0212C20C, 0, 0x15a);
    }
    sub_020b9fa4(connection, pid, &profile);
    __clear(&cache, sizeof(cache));
    cache.nick = nick;
    cache.uniquenick = uniquenick;
    cache.email = email;
    cache.firstname = firstname;
    cache.lastname = lastname;
    cache.homepage = homepage;
    cache.aimname = aimname;
    if (!sub_020bcbac(input, data_0212BFE0, cache.nick, 31)) {
        cache.nick[0] = '\0';
    }
    if (!sub_020bcbac(input, data_0212BFE8, cache.uniquenick, 21)) {
        cache.uniquenick[0] = '\0';
    }
    if (!sub_020bcbac(input, data_0212BFF8, cache.email, 51)) {
        cache.email[0] = '\0';
    }
    if (!sub_020bcbac(input, data_0212C00C, cache.firstname, 31)) {
        cache.firstname[0] = '\0';
    }
    if (!sub_020bcbac(input, data_0212C018, cache.lastname, 31)) {
        cache.lastname[0] = '\0';
    }
    if (!sub_020bcbac(input, data_0212C078, buffer, 0x40)) {
        cache.icquin = -1;
    } else {
        cache.icquin = sub_0201fb80(buffer);
    }
    if (!sub_020bcbac(input, data_0212C024, cache.homepage, 76)) {
        cache.homepage[0] = '\0';
    }
    if (!sub_020bcbac(input, data_0212C030, cache.zipcode, 11)) {
        cache.zipcode[0] = '\0';
    }
    if (!sub_020bcbac(input, data_0212C054, cache.countrycode, 3)) {
        cache.countrycode[0] = '\0';
    }
    if (!sub_020bcbac(input, data_0212C218, buffer, 0x40)) {
        cache.longitude = 0;
    } else {
        cache.longitude = (float)sub_0201f1dc(buffer);
    }
    if (!sub_020bcbac(input, data_0212C220, buffer, 0x40)) {
        cache.latitude = 0;
    } else {
        cache.latitude = (float)sub_0201f1dc(buffer);
    }
    if (!sub_020bcbac(input, data_0212C228, cache.place, 128)) {
        cache.place[0] = '\0';
    }
    if (!sub_020bcbac(input, data_0212BFC4, buffer, 0x40)) {
        cache.birthday = 0;
        cache.birthmonth = 0;
        cache.birthyear = 0;
    } else {
        result = sub_020b8294(connection, sub_0201fb80(buffer), &cache.birthday, &cache.birthmonth, &cache.birthyear);
        if (result != 0) {
            return result;
        }
    }
    if (!sub_020bcbac(input, data_0212C070, buffer, 0x40)) {
        cache.sex = 0x502;
    } else if (buffer[0] == '0') {
        cache.sex = 0x500;
    } else if (buffer[0] == '1') {
        cache.sex = 0x501;
    } else {
        cache.sex = 0x502;
    }
    if (!sub_020bcbac(input, data_0212C230, buffer, 0x40)) {
        cache.publicmask = -1;
    } else {
        cache.publicmask = sub_0201fb80(buffer);
    }
    if (!sub_020bcbac(input, data_0212C0B8, cache.aimname, 51)) {
        cache.aimname[0] = '\0';
    }
    if (!sub_020bcbac(input, data_0212C0C0, buffer, 0x40)) {
        cache.pic = 0;
    } else {
        cache.pic = sub_0201fb80(buffer);
    }
    if (!sub_020bcbac(input, data_0212C0C8, buffer, 0x40)) {
        cache.occupationid = 0;
    } else {
        cache.occupationid = sub_0201fb80(buffer);
    }
    if (!sub_020bcbac(input, data_0212C0D0, buffer, 0x40)) {
        cache.industryid = 0;
    } else {
        cache.industryid = sub_0201fb80(buffer);
    }
    if (!sub_020bcbac(input, data_0212C0D8, buffer, 0x40)) {
        cache.incomeid = 0;
    } else {
        cache.incomeid = sub_0201fb80(buffer);
    }
    if (!sub_020bcbac(input, data_0212C0E0, buffer, 0x40)) {
        cache.marriedid = 0;
    } else {
        cache.marriedid = sub_0201fb80(buffer);
    }
    if (!sub_020bcbac(input, data_0212C0E8, buffer, 0x40)) {
        cache.childcount = 0;
    } else {
        cache.childcount = sub_0201fb80(buffer);
    }
    if (!sub_020bcbac(input, data_0212C0F0, buffer, 0x40)) {
        cache.interests1 = 0;
    } else {
        cache.interests1 = sub_0201fb80(buffer);
    }
    if (!sub_020bcbac(input, data_0212C238, buffer, 0x40)) {
        cache.ownership1 = 0;
    } else {
        cache.ownership1 = sub_0201fb80(buffer);
    }
    if (!sub_020bcbac(input, data_0212C240, buffer, 0x40)) {
        cache.conntypeid = 0;
    } else {
        cache.conntypeid = sub_0201fb80(buffer);
    }
    if (!sub_020bcbac(input, data_0212C248, buffer, 0x40)) {
        sub_020bc8bc(connection, 1, data_0212C1CC);
        sub_020b4ebc(connection, 3, 1);
        return 3;
    }
    saveSig = iconnection->infoCaching;
    for (peer = iconnection->peerList; peer != NULL; peer = peer->pnext) {
        if (peer->profile == pid && peer->state == 0x65) {
            if (profile == NULL) {
                profile = sub_020b9fe0(connection, pid);
            }
            peer->state = 0x66;
            saveSig = 1;
        }
    }
    if (profile == NULL && iconnection->infoCaching) {
        profile = sub_020b9fe0(connection, pid);
    }
    if (saveSig) {
        sub_0209b9e0(profile->peerSig);
        profile->peerSig = NULL;
        profile->peerSig = sub_020b1bc4(buffer);
    }
    if (iconnection->infoCaching) {
        sub_020b6744(connection, profile, &cache);
    }
    callback = operation->callback;
    if (callback.callback != NULL) {
        arg = sub_0209ba14(sizeof(GPGetInfoResponseArg));
        if (arg == NULL) {
            sub_020bc8a8(connection, data_0212BF6C);
            return 1;
        }
        sub_020b8090(&cache, arg);
        arg->result = 0;
        arg->profile = pid;
        result = sub_020b4e10(connection, callback, arg, operation, 0);
        if (result != 0) {
            return result;
        }
    }
    sub_020b8640(connection, operation);
    return 0;
}
