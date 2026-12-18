// nopenalserver.h - Reconstructed OpenAL audio server for Rising Eagle (2008).
// Binary class size: sizeof(nOpenALServer) == 0x1D8 (verified from n_init @ 0x004271F7).
// Base class: nAudioServer3 (inherits from nRoot 0x50; isOpen @ +0x6C).
// All verified addresses from RisingEagle.exe decompiles; [?] marks inferred signatures.
#ifndef NOPENALSERVER_H
#define NOPENALSERVER_H

#include <stddef.h>
#include <stdint.h>
#include "../frontline/frontline_externs.h"
#include "../crowd/crowd_entities.h"

#define NOPENAL_MAIN_FILE   "\\Rising Eagle\\code\\nebula2\\src\\nopenal\\nopenalserver_main.cc"
#define NOPENAL_LOAD_FILE   "\\Rising Eagle\\code\\nebula2\\src\\nopenal\\nopenalserver_load.cc"
#define NOPENAL_UPDATE_FILE "\\Rising Eagle\\code\\nebula2\\src\\nopenal\\nopenalserver_update.cc"

// Minimal stand-in for Nebula2 nAudioServer3 base up to +0x11C.
class nAudioServer3 : public nRoot
{
public:
    virtual ~nAudioServer3() {}
    virtual void Close() {}
    virtual bool Open() { return false; }

protected:
    char m_audioBasePad50[0x1C];        // +0x50..+0x6B [?]
    bool isOpen;                        // +0x6C (verified in 0x004288E0 & 0x004283E0)
    char m_audioBasePad6D[0xAF];        // +0x6D..+0x11B [?]
};
typedef char nAudioServer3_size_is_0x11C[(sizeof(nAudioServer3) == 0x11C) ? 1 : -1];

// Opaque OpenAL / Nebula2 sound resource handles (no external OpenAL SDK headers required for -fsyntax-only)
typedef unsigned int ALuint;
typedef int          ALenum;
typedef int          ALint;
typedef float        ALfloat;
typedef char         ALboolean;
struct ALCdevice;
struct ALCcontext;

// Standard OpenAL 1.1 enum constants verified in 0x00427790 & 0x004288E0 & 0x00428680
enum
{
    RE_AL_SOURCE_RELATIVE    = 0x0202,
    RE_AL_CONE_INNER_ANGLE   = 0x1001,
    RE_AL_CONE_OUTER_ANGLE   = 0x1002,
    RE_AL_VELOCITY           = 0x1006,
    RE_AL_LOOPING            = 0x1007,
    RE_AL_BUFFER             = 0x1009,
    RE_AL_GAIN               = 0x100A,
    RE_AL_MIN_GAIN           = 0x100D,
    RE_AL_MAX_GAIN           = 0x100E,
    RE_AL_SOURCE_STATE       = 0x1010,
    RE_AL_REFERENCE_DISTANCE = 0x1020,
    RE_AL_ROLLOFF_FACTOR     = 0x1021,
    RE_AL_CONE_OUTER_GAIN    = 0x1022,
    RE_AL_MAX_DISTANCE       = 0x1023,
    RE_AL_INVERSE_DISTANCE_CLAMPED = 0xD002,
    RE_AL_LINEAR_DISTANCE    = 0xD003,
    RE_ALC_DEFAULT_DEVICE_SPECIFIER = 0x1004,
    RE_ALC_DEVICE_SPECIFIER  = 0x1005
};

// Reconstructed nOpenALServer (sizeof == 0x1D8)
class nOpenALServer : public nAudioServer3
{
public:
    virtual ~nOpenALServer() {}

    // nopenalserver_main.cc
    bool CreateSoundPool(ALuint* pSources, int iNumSources);                    // 0x00427790
    bool InitDevice(const char* szDeviceName);                                  // 0x004282F0
    virtual void Close();                                                       // 0x004283E0
    void RegisterStreamingSound(void* pSound, bool bRegister);                  // 0x00428550
    void EnumerateDevices();                                                    // 0x00428680
    virtual bool Open();                                                        // 0x004288E0

    // nopenalserver_load.cc
    void* NewSoundBuffer(const char* rsrcName);                                 // 0x0042C930

    // nopenalserver_update.cc
    void StartSound(void* sound);                                               // 0x0042BAD0
    void UpdateSound(void* sound);                                              // 0x0042BB00
    void StopSound(void* sound);                                                // 0x0042BB30
    void StopAllInList(nRoot* pFirst);                                          // 0x0042BB60
    void ReleaseSound(void* sound);                                             // 0x0042BBE0
    void StopAllSounds();                                                       // 0x0042BCC0
    void UpdateSoundList(nRoot* pFirst, float fDeltaTime);                      // 0x0042BE10
    void UpdateSounds(float fDeltaTime);                                        // 0x0042C110

public:
    NRef<nRoot>      m_refStock;             // +0x11C..+0x12B (targetObject @ +0x128 "stock")
    NRef<nRoot>      m_refVis;               // +0x12C..+0x13B (targetObject @ +0x138 "vis")
    NRef<nRoot>      m_refVus;               // +0x13C..+0x14B (targetObject @ +0x148 "vus")
    NRef<nRoot>      m_refAmbient;           // +0x14C..+0x15B (targetObject @ +0x158 "ambient")
    NArray<void*>    m_arrStreamingSounds;   // +0x15C..+0x16F (elements @ +0x16C, count @ +0x164)
    NArray<NStr>     m_arrDeviceNames;       // +0x170..+0x183 (elements @ +0x180, count @ +0x178)
    NStr             m_strDeviceName;        // +0x184..+0x197 (preferred OpenAL device)
    float            m_fDefGain;             // +0x198 AL_GAIN
    float            m_fDefMinGain;          // +0x19C AL_MIN_GAIN
    float            m_fDefMaxGain;          // +0x1A0 AL_MAX_GAIN
    float            m_fDefRefDistance;      // +0x1A4 AL_REFERENCE_DISTANCE
    float            m_fDefMaxDistance;      // +0x1A8 AL_MAX_DISTANCE
    float            m_fDefConeOuterGain;    // +0x1AC AL_CONE_OUTER_GAIN
    float            m_fDefRolloffFactor;    // +0x1B0 AL_ROLLOFF_FACTOR
    float            m_vDefVelocity[3];      // +0x1B4..+0x1BF AL_VELOCITY
    int              m_iDefConeInnerAngle;   // +0x1C0 AL_CONE_INNER_ANGLE
    int              m_iDefConeOuterAngle;   // +0x1C4 AL_CONE_OUTER_ANGLE
    int              m_iDefLooping;          // +0x1C8 AL_LOOPING
    int              m_iDefSourceState;      // +0x1CC AL_SOURCE_STATE
    int              m_iDefSourceRelative;   // +0x1D0 AL_SOURCE_RELATIVE
    int              m_iDefBuffer;           // +0x1D4 AL_BUFFER
};

// Verified binary layout assertions
typedef char nOpenALServer_size_is_0x1D8[(sizeof(nOpenALServer) == 0x1D8) ? 1 : -1];
typedef char nOpenALServer_stock_is_0x11C[(offsetof(nOpenALServer, m_refStock) == 0x11C) ? 1 : -1];
typedef char nOpenALServer_vis_is_0x12C[(offsetof(nOpenALServer, m_refVis) == 0x12C) ? 1 : -1];
typedef char nOpenALServer_vus_is_0x13C[(offsetof(nOpenALServer, m_refVus) == 0x13C) ? 1 : -1];
typedef char nOpenALServer_ambient_is_0x14C[(offsetof(nOpenALServer, m_refAmbient) == 0x14C) ? 1 : -1];
typedef char nOpenALServer_stream_is_0x15C[(offsetof(nOpenALServer, m_arrStreamingSounds) == 0x15C) ? 1 : -1];
typedef char nOpenALServer_devs_is_0x170[(offsetof(nOpenALServer, m_arrDeviceNames) == 0x170) ? 1 : -1];
typedef char nOpenALServer_devname_is_0x184[(offsetof(nOpenALServer, m_strDeviceName) == 0x184) ? 1 : -1];
typedef char nOpenALServer_gain_is_0x198[(offsetof(nOpenALServer, m_fDefGain) == 0x198) ? 1 : -1];
typedef char nOpenALServer_buf_is_0x1D4[(offsetof(nOpenALServer, m_iDefBuffer) == 0x1D4) ? 1 : -1];

// External OpenAL32 API imports
extern "C" {
    ALenum      alGetError();
    void        alGetSourcef(ALuint sid, ALenum param, ALfloat* value);
    void        alGetSourcefv(ALuint sid, ALenum param, ALfloat* values);
    void        alGetSourcei(ALuint sid, ALenum param, ALint* value);
    void        alDistanceModel(ALenum distanceModel);
    ALboolean   alcIsExtensionPresent(ALCdevice* device, const char* extname);
    const char* alcGetString(ALCdevice* device, ALenum param);
    ALCdevice*  alcOpenDevice(const char* devicename);
    ALCcontext* alcCreateContext(ALCdevice* device, const ALint* attrlist);
    ALboolean   alcMakeContextCurrent(ALCcontext* context);
    ALenum      alcGetError(ALCdevice* device);
    ALCcontext* alcGetCurrentContext();
    ALCdevice*  alcGetContextsDevice(ALCcontext* context);
    void        alcDestroyContext(ALCcontext* context);
    ALboolean   alcCloseDevice(ALCdevice* device);
}

// Verified engine externs used by nOpenALServer (UNVERIFIED signatures marked [?])
extern void   nKernel_PushCwd_00404C30(nRoot* node);                            // 0x00404C30
extern void   nKernel_PopCwd_00405130();                                        // 0x00405130
extern nRoot* nKernel_New_00404770(const char* cls, const char* name);          // 0x00404770
extern void   nKernel_Printf_00403970(const char* fmt, ...);                    // 0x00403970
extern void*  nResourceServer_Instance_00405E20();                              // 0x00405E20 [?]
extern void   nRef_AttachNode_00403CD0(void* listHead, void* refNode);          // 0x00403CD0 [?]
extern bool   nOpenAL_GenMaxSources_00427230(ALuint* outBuf, ALuint* outCount); // 0x00427230 [?]
extern bool   nAudioServer3_Open_00532650(nAudioServer3* self);                 // 0x00532650 [?]
extern void   nAudioServer3_Close_00532680(nAudioServer3* self);                // 0x00532680 [?]
extern void   nOggVorbis_Shutdown_0084C110();                                   // 0x0084C110 [?]
extern void   nSoundNode_Start_007EF280(void* sound);                           // 0x007EF280 [?]
extern void   nSoundNode_Stop_007EF5A0(void* sound);                            // 0x007EF5A0 [?]
extern void   nSoundNode_Reset_007EF690(void* sound);                           // 0x007EF690 [?]
extern bool   nSoundNode_Update_007F02D0(void* sound, float dt);                // 0x007F02D0 [?]

#endif // NOPENALSERVER_H
