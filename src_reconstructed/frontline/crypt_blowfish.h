// crypt_blowfish.h - reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\frontline\crypt_blowfish.cc)
// Layout and methods verified against 0x00845730 (ctor), 0x00845790 (dtor), 0x008457B0, 0x008458A0, 0x008459A0, 0x00845A60, 0x00845B50.
// Class name CCryptBlowfish is [?] (MSVC /GR- stripped non-nRoot RTTI).
#ifndef FRONTLINE_CRYPT_BLOWFISH_H
#define FRONTLINE_CRYPT_BLOWFISH_H

#include <stddef.h>

class CCryptBlowfish
{
public:
    CCryptBlowfish();                                                           // 0x00845730
    virtual ~CCryptBlowfish();                                                  // 0x00845790 / 0x00845B10

    void SetKey(const unsigned char* key, int keyLen);                          // 0x00804750 (inlined standard Blowfish key schedule)
    void Encipher(unsigned int* xl, unsigned int* xr);                          // 0x008457B0
    void Decipher(unsigned int* xl, unsigned int* xr);                          // 0x008458A0
    bool Encrypt(void* buf, unsigned short* len);                               // 0x008459A0
    bool Decrypt(void* buf, unsigned short* len);                               // 0x00845A60
    bool CreateRandomKey(char keyLen);                                          // 0x00845B50

    const unsigned char* GetKey() const { return m_ucKey; }
    char GetKeyLength() const { return m_keyLen; }

    static void CheckLayout()
    {
        typedef char check_ucKey[(offsetof(CCryptBlowfish, m_ucKey) == 0x1054) ? 1 : -1];
        (void)sizeof(check_ucKey);
    }

private:
    unsigned int F(unsigned int x) const;

    unsigned int   m_pad04;             // +0x04 UNVERIFIED
    bool           m_bInit;             // +0x08
    unsigned char  m_pad09[3];          // +0x09..+0x0B alignment
    unsigned int   m_S[4][256];         // +0x0C..+0x100B
    unsigned int   m_P[18];             // +0x100C..+0x1053
    unsigned char* m_ucKey;             // +0x1054 (17-byte buffer)
    char           m_keyLen;            // +0x1058
    unsigned char  m_pad1059[7];        // +0x1059..+0x105F alignment
    double         m_seedTime;          // +0x1060
    double         m_seedKey;           // +0x1068
};

typedef char CCryptBlowfish_size_is_0x1070[(sizeof(CCryptBlowfish) == 0x1070) ? 1 : -1];

#endif
