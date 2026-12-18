// crypt_blowfish.cc - minimal reconstruction wrapping blowfish_tables.h
// Original source: \Rising Eagle\code\nebula2\src\frontline\crypt_blowfish.cc (0x00845730..0x00845B50)
#include "crypt_blowfish.h"
#include "blowfish_tables.h"
#include "frontline_externs.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define CRYPT_BF_FILE "\\Rising Eagle\\code\\nebula2\\src\\frontline\\crypt_blowfish.cc"

// 0x00845730
CCryptBlowfish::CCryptBlowfish()
    : m_pad04(0),
      m_bInit(false),
      m_ucKey(0),
      m_keyLen(0),
      m_seedTime(0.0),
      m_seedKey(0.0)
{
    memset(m_pad09, 0, sizeof(m_pad09));
    memset(m_S, 0, sizeof(m_S));
    memset(m_P, 0, sizeof(m_P));
    memset(m_pad1059, 0, sizeof(m_pad1059));

    m_ucKey = (unsigned char*)malloc(0x11);
    if (!m_ucKey) {
        n_assert_fail("this->ucKey", CRYPT_BF_FILE, 0x0b);
    }
    m_seedTime = nTimeServer_GetTime();
}

// 0x00845790
CCryptBlowfish::~CCryptBlowfish()
{
    if (m_ucKey) {
        free(m_ucKey);
        m_ucKey = 0;
    }
}

unsigned int CCryptBlowfish::F(unsigned int x) const
{
    unsigned int a = (x >> 24) & 0xFF;
    unsigned int b = (x >> 16) & 0xFF;
    unsigned int c = (x >> 8) & 0xFF;
    unsigned int d = x & 0xFF;
    return ((m_S[0][a] + m_S[1][b]) ^ m_S[2][c]) + m_S[3][d];
}

// 0x008457B0
void CCryptBlowfish::Encipher(unsigned int* xl, unsigned int* xr)
{
    unsigned int Xl = *xl;
    unsigned int Xr = *xr;
    for (int i = 0; i < 16; ++i) {
        Xl ^= m_P[i];
        Xr ^= F(Xl);
        unsigned int tmp = Xl;
        Xl = Xr;
        Xr = tmp;
    }
    unsigned int tmp = Xl;
    Xl = Xr;
    Xr = tmp;
    Xr ^= m_P[16];
    Xl ^= m_P[17];
    *xl = Xl;
    *xr = Xr;
}

// 0x008458A0
void CCryptBlowfish::Decipher(unsigned int* xl, unsigned int* xr)
{
    unsigned int Xl = *xl;
    unsigned int Xr = *xr;
    for (int i = 17; i > 1; --i) {
        Xl ^= m_P[i];
        Xr ^= F(Xl);
        unsigned int tmp = Xl;
        Xl = Xr;
        Xr = tmp;
    }
    unsigned int tmp = Xl;
    Xl = Xr;
    Xr = tmp;
    Xr ^= m_P[1];
    Xl ^= m_P[0];
    *xl = Xl;
    *xr = Xr;
}

// 0x00804750: standard Blowfish key schedule using kBlowfishP / kBlowfishS (blowfish_tables.h)
void CCryptBlowfish::SetKey(const unsigned char* key, int keyLen)
{
    memcpy(m_P, kBlowfishP, sizeof(m_P));
    memcpy(m_S, kBlowfishS, sizeof(m_S));
    if (keyLen <= 0 || !key) {
        m_bInit = true;
        return;
    }

    int k = 0;
    for (int i = 0; i < 18; ++i) {
        unsigned int data = 0;
        for (int b = 0; b < 4; ++b) {
            data = (data << 8) | key[k];
            k = (k + 1) % keyLen;
        }
        m_P[i] ^= data;
    }

    unsigned int datal = 0;
    unsigned int datar = 0;
    for (int i = 0; i < 18; i += 2) {
        Encipher(&datal, &datar);
        m_P[i] = datal;
        m_P[i + 1] = datar;
    }
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 256; j += 2) {
            Encipher(&datal, &datar);
            m_S[i][j] = datal;
            m_S[i][j + 1] = datar;
        }
    }
    m_bInit = true;
}

// 0x008459A0
bool CCryptBlowfish::Encrypt(void* buf, unsigned short* len)
{
    if (!m_bInit) return false;
    unsigned short origLen = *len;
    if (origLen != 0) {
        unsigned short padded = (unsigned short)(origLen + 2);
        if ((padded & 7) != 0) {
            padded = (unsigned short)(padded + (8 - (padded & 7)));
        }
        unsigned char* bytes = (unsigned char*)buf;
        *(unsigned short*)(bytes + padded - 2) = origLen;
        *len = padded;

        unsigned int blocks = (unsigned int)(padded >> 3);
        for (unsigned int i = 0; i < blocks; ++i) {
            unsigned int* blk = (unsigned int*)(bytes + i * 8);
            Encipher(&blk[0], &blk[1]);
        }
    }
    return true;
}

// 0x00845A60
bool CCryptBlowfish::Decrypt(void* buf, unsigned short* len)
{
    if (!m_bInit) return false;
    unsigned short encLen = *len;
    if ((encLen & 7) != 0) return false;
    if (encLen == 0) return true;

    unsigned char* bytes = (unsigned char*)buf;
    unsigned int blocks = (unsigned int)(encLen >> 3);
    for (unsigned int i = 0; i < blocks; ++i) {
        unsigned int* blk = (unsigned int*)(bytes + i * 8);
        Decipher(&blk[0], &blk[1]);
    }
    *len = *(unsigned short*)(bytes + encLen - 2);
    return true;
}

// 0x00845B50
bool CCryptBlowfish::CreateRandomKey(char keyLen)
{
    if (keyLen > 8) return false;
    srand((unsigned int)time(0));
    unsigned short tmpKey[4];
    tmpKey[0] = (unsigned short)rand();
    tmpKey[1] = (unsigned short)rand();
    tmpKey[2] = (unsigned short)rand();
    tmpKey[3] = (unsigned short)rand();
    SetKey((const unsigned char*)tmpKey, 8);

    double t = nTimeServer_GetTime();
    unsigned int* tl = (unsigned int*)&t;
    Encipher(&tl[0], &tl[1]);

    unsigned long long r0 = (unsigned long long)(unsigned int)rand();
    m_seedKey = (double)(long long)(r0 ^ *(unsigned long long*)&t);
    unsigned int* sk = (unsigned int*)&m_seedKey;
    Encipher(&sk[0], &sk[1]);

    m_keyLen = keyLen;
    unsigned int* out = (unsigned int*)m_ucKey;
    out[0] = sk[0];
    out[1] = sk[1];
    SetKey(m_ucKey, (int)m_keyLen);
    return true;
}
