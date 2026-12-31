#include "types.h"

/* NitroWiFi CPS: CPS_Startup (shape of hgss cps_startup.c) */
typedef unsigned long long u64_t;

typedef struct {
    u32 staticIp;
    void *(*alloc)(u32);
    void (*free)(void *);
    void (*addressCallback)(void);
    s32 (*linkIsOn)(void);
    u64_t randomSeed;
    void *work;
    u32 workSize;
    u32 mss;
    u32 dhcpRequestIp;
    u32 yieldSleep;
} CpsConfig;

typedef struct {
    u64_t x;
    u64_t mul;
    u64_t add;
} CpsRandom;

extern char data_02000BA4[];
extern CpsRandom data_021F34C0;
extern void *(*data_021F3464)(u32);
extern void (*data_021F3490)(void *);
extern u32 data_021F3460;
extern u16 data_021F344C;
extern u32 data_021F3484;
extern u32 data_021F3474;
extern void (*data_021F3468)(void);
extern s32 (*data_021F3498)(void);
extern void *data_021F34A8;
/* sLanBufLen, sLanRead, sLanWrite: shared with the wireless driver's receive callback at interrupt time (volatile in the
   reference library source, pokebw2 lib/nitrowifi/src/cps/cps.c:189-203) */
extern volatile u32 data_021F34AC;
extern volatile u32 data_021F3480;
extern volatile u32 data_021F3478;
extern u16 data_021F3458;
extern u8 data_021F34B0[];
extern u8 data_021F3448;
extern u32 data_0212919C;
extern u8 data_021F36FC[];
extern u8 data_021F363C[];
extern u8 data_021F4C80[];
extern u8 data_021F4480[];

void sub_02000b60(void *);
u64_t func_02006490(void);
void sub_02006e00(u8 *);
void sub_02005104(void *, void (*)(void *), void *, void *, u32, u32);
void sub_02004db8(void *);
void func_0208AB6C(void);
s32 func_0208AB64(void);
void func_02087850(void *);
void func_02086520(void *);

static inline void InitRand64(CpsRandom *random, u64_t seed)
{
    random->x = seed;
    random->mul = (1566083941LL << 32) + 1812433253LL;
    random->add = 2531011;
}

static inline u32 Rand32(CpsRandom *random, u32 max)
{
    random->x = random->mul * random->x + random->add;

    if (max == 0) {
        return (u32)(random->x >> 32);
    } else {
        return (u32)(((random->x >> 32) * max) >> 32);
    }
}

void func_arm9_0208A8A8(CpsConfig *config)
{
    sub_02000b60(data_02000BA4);
    if (config->randomSeed) {
        InitRand64(&data_021F34C0, config->randomSeed);
    } else {
        InitRand64(&data_021F34C0, func_02006490());
    }
    if (config->alloc && config->free) {
        data_021F3464 = config->alloc;
        data_021F3490 = config->free;
    } else {
        data_021F3464 = (void *(*)(u32))func_0208AB6C;
        data_021F3490 = (void (*)(void *))func_0208AB6C;
    }
    data_021F3460 = config->staticIp;
    if (config->mss) {
        data_021F344C = config->mss;
    } else {
        data_021F344C = 1460;
    }
    data_021F3484 = config->dhcpRequestIp;
    data_021F3474 = config->yieldSleep;
    if (config->addressCallback) {
        data_021F3468 = config->addressCallback;
    } else {
        data_021F3468 = func_0208AB6C;
    }
    if (config->linkIsOn) {
        data_021F3498 = config->linkIsOn;
    } else {
        data_021F3498 = func_0208AB64;
    }
    data_021F34A8 = config->work;
    data_021F34AC = config->workSize;
    data_021F3480 = 0;
    data_021F3478 = 0;
    data_021F3458 = Rand32(&data_021F34C0, 3976) + 1024;
    sub_02006e00(data_021F34B0);
    data_021F3448 = 0;
    sub_02005104(data_021F36FC, func_02087850, NULL, data_021F4C80, 2048, data_0212919C);
    sub_02005104(data_021F363C, func_02086520, NULL, data_021F4480, 2048, data_0212919C);
    sub_02004db8(data_021F36FC);
    sub_02004db8(data_021F363C);
}
