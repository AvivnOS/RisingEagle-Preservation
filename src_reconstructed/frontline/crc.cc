// crc.cc - reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\frontline\crc.cc)
#include "crc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Tables at 0x009FC5B0 (u16[256]) and 0x009FC7B0 (u32[256]) were read from the binary and compared:
//   CRC32 table == standard reflected poly 0xEDB88320 (verified), CRC16 table == MSB-first CCITT poly 0x1021 (verified).
// NOTE: the original consumes the MSB-first CRC16 table with a reflected-style loop (crc>>8 ^ T[(crc&0xFF)^b]), which is
// not a standard CRC-16. The loop below reproduces that exactly.
static unsigned short g_crc16Table[256];
static unsigned int   g_crc32Table[256];
static bool           g_tablesBuilt = false;

static void BuildTables()
{
    if (g_tablesBuilt) return;
    for (int i = 0; i < 256; i++) {
        unsigned int c = (unsigned int)i << 8;
        for (int k = 0; k < 8; k++) c = (c & 0x8000) ? (((c << 1) ^ 0x1021) & 0xFFFF) : ((c << 1) & 0xFFFF);
        g_crc16Table[i] = (unsigned short)c;
        unsigned int d = (unsigned int)i;
        for (int k = 0; k < 8; k++) d = (d & 1) ? ((d >> 1) ^ 0xEDB88320u) : (d >> 1);
        g_crc32Table[i] = d;
    }
    g_tablesBuilt = true;
}

extern void n_assert_fail(const char* exp, const char* file, int line);        // 0x00403B60
extern void n_ResolveHomeAssign(const char* path, char* out, int outSize);      // 0x00407470/0x007DFFA0/0x0042F0A0 chain [?]
#define CRC_FILE "\\Rising Eagle\\code\\nebula2\\src\\frontline\\crc.cc"

// 0x0083BCA0
unsigned short nCrc16::Compute(const unsigned char* data, int len)
{
    BuildTables();
    if (len == 0) return 0;
    m_state = 0xFFFF;
    for (; len != 0; len--)
        m_state = (unsigned short)((m_state >> 8) ^ g_crc16Table[(m_state & 0xFF) ^ *data++]);
    return (unsigned short)~m_state;
}

// 0x0083BD20
unsigned int nCrc32::Compute(const unsigned char* data, int len)
{
    BuildTables();
    if (len == 0) return 0;
    m_state = 0xFFFFFFFFu;
    for (; len != 0; len--)
        m_state = (m_state >> 8) ^ g_crc32Table[(m_state & 0xFF) ^ *data++];
    return ~m_state;
}

// Shared file loader. textMode: fopen "r" and size counted by getc-until-EOF (minus 1 for the EOF read), then rewind+fread;
// binary: fopen "r+b" and size from _filelength. Returns NULL buffer on open failure / empty text file.
static unsigned char* LoadForCrc(const char* path, bool textMode, int* outLen, int assertLineText, int assertLineBin)
{
    char resolved[512];
    if (strstr(path, "home:")) n_ResolveHomeAssign(path, resolved, sizeof(resolved));
    else { strncpy(resolved, path, sizeof(resolved) - 1); resolved[sizeof(resolved) - 1] = 0; }
    *outLen = 0;
    FILE* f;
    if (textMode) {
        f = fopen(resolved, "r");                      // DAT_0096F5D8 == "r"
        if (!f) return 0;
        int n = 0;
        while (getc(f) != EOF) n++;                    // original loops until the EOF flag (0x10) is set, then uses n
        if (n == 0) return 0;
        unsigned char* buf = (unsigned char*)malloc(n);   // 0x004D4A10
        if (!buf) n_assert_fail("cBuffer", CRC_FILE, assertLineText);
        rewind(f);
        *outLen = (int)fread(buf, 1, n, f);
        fclose(f);
        return buf;
    }
    f = fopen(resolved, "r+b");                        // DAT_009B1BB4 == "r+b"
    if (!f) return 0;
    fseek(f, 0, SEEK_END); int n = (int)ftell(f); fseek(f, 0, SEEK_SET);   // _filelength
    unsigned char* buf = (unsigned char*)malloc(n);
    if (!buf) n_assert_fail("cBuffer", CRC_FILE, assertLineBin);
    *outLen = (int)fread(buf, 1, n, f);
    fclose(f);
    return buf;
}

// 0x0083BD90 - asserts at crc.cc:0x7B (text) / 0x87 (binary)
unsigned short nCrc16::FileCrc(const char* path, bool textMode)
{
    int len; unsigned char* buf = LoadForCrc(path, textMode, &len, 0x7B, 0x87);
    if (!buf) return 0;
    unsigned short r = Compute(buf, len);
    free(buf);                                         // 0x004D4A60
    return r;
}

// 0x0083C040 - asserts at crc.cc:0x112 (text) / 0x11E (binary)
unsigned int nCrc32::FileCrc(const char* path, bool textMode)
{
    int len; unsigned char* buf = LoadForCrc(path, textMode, &len, 0x112, 0x11E);
    if (!buf) return 0;
    unsigned int r = Compute(buf, len);
    free(buf);
    return r;
}
