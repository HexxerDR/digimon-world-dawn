/* MD5 under the names of the network library, handed on to the MD5 of the NitroSDK. arm9 0x020939BC.
 * Public code: ntrtwl, NitroWiFi/libraries/stubs/md5/src/dummy_md5.c */
#include <ninet/nwbase/md5.h>

void MD5Init (MD5_CTX * context)
{
    MATH_MD5Init((MATHMD5Context *)context);
}

void MD5Update (MD5_CTX * context, unsigned char * buf, unsigned int len)
{
    MATH_MD5Update((MATHMD5Context *)context, (const void *)buf, len);
}

void MD5Final (unsigned char digest[16], MD5_CTX * context)
{
    MATH_MD5GetHash((MATHMD5Context *)context, (void *)digest);
}
