#include "types.h"

/* NitroWiFi CPS: check_frag (shape of hgss cps_ip_frag.c) */
typedef struct {
    u8 versionAndLength;
    u8 tos;
    u16 totalLength;
    u16 id;
    u16 fragment;
    u8 pad8[4];
    u16 source[2];
    u16 dest[2];
} CpsIpHeader;

typedef struct {
    u32 source;
    u16 count;
    u16 id;
    u16 end;
    u16 total;
    u16 start[8];
    u16 stop[8];
    u32 tick;
    u8 *data;
    u8 *buffer;
} CpsFragment;

extern CpsFragment data_021F3ABC[];
extern u8 *(*data_021F3464)(u32);
extern void (*data_021F3490)(void *);

unsigned long long func_02006490(void);
void sub_020075bc(const void *, void *, u32);

static inline u16 Swap(u16 x)
{
    return (u16)((x >> 8) | (x << 8));
}

static inline u32 SourceKey(const CpsIpHeader *ip)
{
    u16 low = Swap(ip->source[1]);
    u16 high = Swap(ip->source[0]);
    return ((u32)high << 16) | low;
}

CpsIpHeader *func_arm9_02087AC0(CpsIpHeader *ip, s32 *allocated)
{
    u16 id;
    u32 offset;
    u32 header;
    CpsFragment *unused;
    CpsFragment *fragment;
    u32 key;
    u32 flags;
    u32 length;
    u32 size;
    u32 last;
    u32 i;
    u32 count;
    u32 end;
    u32 index;
    u32 covered;

    unused = NULL;
    *allocated = FALSE;
    flags = Swap(ip->fragment);
    if (!(flags & 0x3FFF)) {
        return ip;
    }
    id = ip->versionAndLength;
    header = (id & 15) * 4;
    key = SourceKey(ip);
    id = ip->id;
    for (i = 0, fragment = data_021F3ABC; i < 8; i++, fragment++) {
        if (fragment->count && fragment->source == key && fragment->id == id) {
            break;
        }
        if (!fragment->count && !unused) {
            unused = fragment;
        }
    }
    length = Swap(ip->totalLength) - header;
    offset = flags & 0x1FFF;
    size = length + (offset << 3);
    if (i == 8) {
        if (!unused || size > 4096) {
            return NULL;
        }
        fragment = unused;
        fragment->buffer = data_021F3464(header + 14 + 4096);
        if (!fragment->buffer) {
            return NULL;
        }
        fragment->source = key;
        fragment->id = id;
        fragment->end = 0;
        fragment->tick = (u32)(func_02006490() >> 16);
        fragment->data = fragment->buffer + 14 + header;
        sub_020075bc(ip, fragment->buffer + 14, header);
    }
    if (fragment->count == 8 || size > 4096) {
        fragment->count = 0;
        data_021F3490(fragment->buffer);
        return NULL;
    }
    last = offset + ((length + 7) >> 3);
    if (!(flags & 0x2000)) {
        fragment->total = size;
        fragment->end = last;
    }
    fragment->start[fragment->count] = offset;
    fragment->stop[fragment->count] = last;
    fragment->count++;
    sub_020075bc((u8 *)ip + header, fragment->data + (offset << 3), length);
    end = fragment->end;
    if (!end) {
        return NULL;
    }
    count = fragment->count;
    covered = 0;
    index = 0;
    while (index < count) {
        if (fragment->start[index] <= covered && covered < fragment->stop[index]) {
            covered = fragment->stop[index];
            index = 0;
        } else {
            index++;
        }
    }
    if (covered < end) {
        return NULL;
    }
    {
        CpsIpHeader *out = (CpsIpHeader *)(fragment->buffer + 14);
        u16 total = fragment->total + ((out->versionAndLength & 15) * 4);
        out->totalLength = (total >> 8) | (total << 8);
        fragment->count = 0;
        *allocated = TRUE;
        return out;
    }
}
