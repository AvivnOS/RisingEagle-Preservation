// crc.h - reconstructed from RisingEagle.exe, original \Rising Eagle\code\nebula2\src\frontline\crc.cc
// Verified against decompiles: 0x0083BCA0 (CRC16 buffer), 0x0083BD20 (CRC32 buffer), 0x0083BD90 / 0x0083C040 (file wrappers).
#ifndef FRONTLINE_CRC_H
#define FRONTLINE_CRC_H

// 0x0083BD00/0x0083BD10: both classes only store their vtable (PTR_LAB_009B1BB0) at +0; running state lives at +4.
class nCrc16
{
public:
    nCrc16() : m_state(0) {}
    virtual ~nCrc16() {}
    unsigned short Compute(const unsigned char* data, int len);          // 0x0083BCA0
    unsigned short FileCrc(const char* path, bool textMode);             // 0x0083BD90
private:
    unsigned short m_state;                                              // +0x04
};

class nCrc32
{
public:
    nCrc32() : m_state(0) {}
    virtual ~nCrc32() {}
    unsigned int Compute(const unsigned char* data, int len);            // 0x0083BD20
    unsigned int FileCrc(const char* path, bool textMode);               // 0x0083C040
private:
    unsigned int m_state;                                                // +0x04
};

#endif
