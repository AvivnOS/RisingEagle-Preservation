// nopenalserver_main.cc - Reconstructed from RisingEagle.exe
// Verified functions:
//   0x00427790  nOpenALServer::CreateSoundPool
//   0x004282F0  nOpenALServer::InitDevice
//   0x004283E0  nOpenALServer::Close
//   0x00428550  nOpenALServer::RegisterStreamingSound
//   0x00428680  nOpenALServer::EnumerateDevices
//   0x004288E0  nOpenALServer::Open

#include "nopenalserver.h"
#include <stdio.h>
#include <string.h>

static void nOpenAL_BindRef(NRef<nRoot>& ref, nRoot* target)
{
    if (ref.targetObject && ref.succ) {
        void** pred = (void**)ref.pred;
        void** succ = (void**)ref.succ;
        if (succ) succ[1] = pred;
        if (pred) *pred = succ;
        ref.succ = 0;
        ref.pred = 0;
    }
    ref.targetObject = target;
    if (target) {
        nRef_AttachNode_00403CD0((char*)target + 0x28, &ref);
    }
}

static int nOpenAL_FindDeviceIndex(const NArray<NStr>& arr, const char* name)
{
    if (!name) return -1;
    for (int i = 0; i < arr.numElements; ++i) {
        const char* cur = NStr_CStr(&arr.elements[i]);
        if (cur && strcmp(cur, name) == 0) {
            return i;
        }
    }
    return -1;
}

// 0x00427790: Query default AL source parameters from source 0 and populate /sounds/stock/sound_<i> nodes.
bool nOpenALServer::CreateSoundPool(ALuint* pSources, int iNumSources)
{
    if (iNumSources <= 0) {
        return false;
    }

    alGetSourcef(pSources[0], RE_AL_MAX_DISTANCE,       &m_fDefMaxDistance);
    alGetSourcef(pSources[0], RE_AL_MIN_GAIN,           &m_fDefMinGain);
    alGetSourcef(pSources[0], RE_AL_MAX_GAIN,           &m_fDefMaxGain);
    alGetSourcef(pSources[0], RE_AL_GAIN,               &m_fDefGain);
    alGetSourcef(pSources[0], RE_AL_REFERENCE_DISTANCE, &m_fDefRefDistance);
    alGetSourcef(pSources[0], RE_AL_ROLLOFF_FACTOR,     &m_fDefRolloffFactor);
    alGetSourcef(pSources[0], RE_AL_CONE_OUTER_GAIN,    &m_fDefConeOuterGain);
    alGetSourcefv(pSources[0], RE_AL_VELOCITY,          m_vDefVelocity);
    alGetSourcei(pSources[0], RE_AL_CONE_OUTER_ANGLE,   &m_iDefConeOuterAngle);
    alGetSourcei(pSources[0], RE_AL_CONE_INNER_ANGLE,   &m_iDefConeInnerAngle);
    alGetSourcei(pSources[0], RE_AL_SOURCE_STATE,       &m_iDefSourceState);
    alGetSourcei(pSources[0], RE_AL_LOOPING,            &m_iDefLooping);
    alGetSourcei(pSources[0], RE_AL_SOURCE_RELATIVE,    &m_iDefSourceRelative);
    alGetSourcei(pSources[0], RE_AL_BUFFER,             &m_iDefBuffer);

    if (!m_refStock.targetObject) {
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xFC);
    }

    nKernel_PushCwd_00404C30(m_refStock.targetObject);
    for (int i = 0; i < iNumSources; ++i) {
        char szNodeName[32];
        snprintf(szNodeName, sizeof(szNodeName), "sound_%d", i);
        nRoot* soundnode = nKernel_New_00404770("nsoundnode", szNodeName);
        if (!soundnode) {
            n_assert_fail("soundnode", NOPENAL_MAIN_FILE, 0xD1);
            continue;
        }
        *(ALuint*)((char*)soundnode + 0x354) = pSources[i];
    }
    nKernel_PopCwd_00405130();
    return true;
}

// 0x004282F0: Open OpenAL device, create & bind context, allocate max sources and build stock pool.
bool nOpenALServer::InitDevice(const char* szDeviceName)
{
    alGetError();
    ALCdevice* dev = alcOpenDevice(szDeviceName);
    if (!dev) {
        return false;
    }

    ALCcontext* ctx = alcCreateContext(dev, 0);
    if (!ctx) {
        return false;
    }

    alcGetError(dev);
    alcMakeContextCurrent(ctx);
    if (alcGetError(dev) != 0) {
        return false;
    }

    ALuint aSources[256];
    ALuint uCount = 0;
    if (nOpenAL_GenMaxSources_00427230(aSources, &uCount)) {
        return CreateSoundPool(aSources, (int)uCount);
    }
    return false;
}

// 0x004283E0: Stop all active sounds, unload audio resources, release stock/vis/vus/ambient roots and OpenAL context.
void nOpenALServer::Close()
{
    if (!isOpen) {
        n_assert_fail("this->isOpen", NOPENAL_MAIN_FILE, 0x132);
    }

    // Virtual slot +0xBC (StopStreaming/Cleanup [?]) and +0x34 (StopAllSounds)
    StopAllSounds();

    if (!g_nResourceServer) {
        n_assert_fail("0 != Singleton", "../../code/nebula2/inc\\resource/nresourceserver.h", 0x61);
    }
    // nResourceServer::UnloadResources(SoundResource = 0x20) via vtable +0x24
    typedef void (*UnloadResourcesFn)(void*, int);
    void** rsrcVtbl = *(void***)g_nResourceServer;
    ((UnloadResourcesFn)rsrcVtbl[0x24 / 4])(g_nResourceServer, 0x20);

    NRef<nRoot>* aRoots[4] = { &m_refStock, &m_refVis, &m_refVus, &m_refAmbient };
    for (int i = 0; i < 4; ++i) {
        if (!aRoots[i]->targetObject) {
            n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
        } else {
            // nRoot::Release() via vtable +0x04
            typedef void (*ReleaseFn)(nRoot*);
            void** vtbl = *(void***)aRoots[i]->targetObject;
            ((ReleaseFn)vtbl[1])(aRoots[i]->targetObject);
        }
    }

    ALCcontext* ctx = alcGetCurrentContext();
    ALCdevice*  dev = alcGetContextsDevice(ctx);
    alcMakeContextCurrent(0);
    alcDestroyContext(ctx);
    alcCloseDevice(dev);

    nOggVorbis_Shutdown_0084C110();

    void* pRsrc = nResourceServer_Instance_00405E20();
    if (pRsrc) {
        void** vtbl2 = *(void***)pRsrc;
        ((UnloadResourcesFn)vtbl2[0x24 / 4])(pRsrc, 0x60);
    }

    nAudioServer3_Close_00532680(this);
}

// 0x00428550: Add or remove a streaming sound instance from m_arrStreamingSounds.
void nOpenALServer::RegisterStreamingSound(void* pSound, bool bRegister)
{
    if (!pSound) return;

    int found = -1;
    for (int i = 0; i < m_arrStreamingSounds.numElements; ++i) {
        if (m_arrStreamingSounds.elements[i] == pSound) {
            found = i;
            break;
        }
    }

    if (bRegister) {
        if (found == -1) {
            m_arrStreamingSounds.Append(pSound);
        }
    } else {
        if (found != -1) {
            m_arrStreamingSounds.Erase(found);
        }
    }
}

// 0x00428680: Enumerate available OpenAL devices via ALC_ENUMERATION_EXT and test-open each one.
void nOpenALServer::EnumerateDevices()
{
    m_arrDeviceNames.Clear();

    if (!alcIsExtensionPresent(0, "ALC_ENUMERATION_EXT")) {
        return;
    }

    const char* pList = alcGetString(0, RE_ALC_DEVICE_SPECIFIER);
    (void)alcGetString(0, RE_ALC_DEFAULT_DEVICE_SPECIFIER);

    while (pList && *pList != '\0') {
        ALCdevice* dev = alcOpenDevice(pList);
        if (dev) {
            ALCcontext* ctx = alcCreateContext(dev, 0);
            if (ctx) {
                alcMakeContextCurrent(ctx);
                const char* actualName = alcGetString(dev, RE_ALC_DEVICE_SPECIFIER);
                if (actualName && nOpenAL_FindDeviceIndex(m_arrDeviceNames, actualName) == -1) {
                    NStr s;
                    s.Init();
                    s.Set(actualName);
                    m_arrDeviceNames.Append(s);
                }
                alcDestroyContext(ctx);
            }
            alcCloseDevice(dev);
        }
        pList += strlen(pList) + 1;
    }
}

// 0x004288E0: Create sounds/{stock,vis,vus,ambient}, enumerate OpenAL devices, select preferred/fallback, init distance model.
bool nOpenALServer::Open()
{
    if (isOpen) {
        n_assert_fail("!this->isOpen", NOPENAL_MAIN_FILE, 0x33);
    }

    nKernel_PushCwd_00404C30(this);
    nRoot* soundsRoot = nKernel_New_00404770("nroot", "sounds");
    nKernel_PopCwd_00405130();

    nKernel_PushCwd_00404C30(soundsRoot);
    nOpenAL_BindRef(m_refStock,   nKernel_New_00404770("nroot", "stock"));
    nOpenAL_BindRef(m_refVis,     nKernel_New_00404770("nroot", "vis"));
    nOpenAL_BindRef(m_refVus,     nKernel_New_00404770("nroot", "vus"));
    nOpenAL_BindRef(m_refAmbient, nKernel_New_00404770("nroot", "ambient"));
    nKernel_PopCwd_00405130();

    EnumerateDevices();
    if (m_arrDeviceNames.numElements == 0) {
        return false;
    }

    const char* selected = "Generic Hardware";
    const char* configured = NStr_CStr(&m_strDeviceName);
    if (nOpenAL_FindDeviceIndex(m_arrDeviceNames, configured) != -1) {
        selected = configured;
    } else if (nOpenAL_FindDeviceIndex(m_arrDeviceNames, "Generic Hardware") == -1) {
        selected = NStr_CStr(&m_arrDeviceNames[0]);
        m_strDeviceName.Set(selected);
    }

    bool ok = InitDevice(selected);
    if (!ok) {
        for (int i = 0; i < m_arrDeviceNames.numElements; ++i) {
            const char* candidate = NStr_CStr(&m_arrDeviceNames[i]);
            if (InitDevice(candidate)) {
                selected = candidate;
                ok = true;
                break;
            }
        }
    }

    if (!ok) {
        return false;
    }

    nKernel_Printf_00403970("OpenALServer: using \"%s\" device.", selected);

    // Default listener setup: pos=(0,0,0), vel=(0,0,0), at=(0,0,-1), up=(0,1,0) via vtable +0x7C [?]
    alDistanceModel(RE_AL_LINEAR_DISTANCE);
    return nAudioServer3_Open_00532650(this);
}
