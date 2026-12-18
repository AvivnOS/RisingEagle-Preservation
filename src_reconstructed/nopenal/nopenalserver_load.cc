// nopenalserver_load.cc - Reconstructed from RisingEagle.exe
// Verified function:
//   0x0042C930  nOpenALServer::NewSoundBuffer

#include "nopenalserver.h"

extern "C" {
    unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);
    int           __stdcall ReleaseMutex(void* hMutex);
}

// 0x0042C930: Acquire or create an "nsoundbuffer" resource (type 0x20), set filename under lock, and Load().
void* nOpenALServer::NewSoundBuffer(const char* rsrcName)
{
    if (!rsrcName) {
        n_assert_fail("rsrcName", NOPENAL_LOAD_FILE, 0x0E);
    }

    void* pRsrcServer = nResourceServer_Instance_00405E20();
    // nResourceServer::NewResource("nsoundbuffer", rsrcName, SoundResource=0x20) via vtable +0x1C
    typedef void* (*NewResourceFn)(void*, const char*, const char*, int);
    void** rsrcVtbl = *(void***)pRsrcServer;
    void* pBuf = ((NewResourceFn)rsrcVtbl[0x1C / 4])(pRsrcServer, "nsoundbuffer", rsrcName, 0x20);
    if (!pBuf) {
        return 0;
    }

    // Check nResource::IsLoaded() thread-safely: mutex @ +0xB8 (dword[0x2E]), state @ +0xBC (dword[0x2F])
    void* hMutex = *(void**)((char*)pBuf + 0xB8);
    WaitForSingleObject(hMutex, 0xFFFFFFFFUL);
    bool bLoaded = (*(unsigned char*)((char*)pBuf + 0xBC) != 0);
    ReleaseMutex(hMutex);

    if (!bLoaded) {
        // Assign filename NStr @ +0x90 (dword[0x24])
        NStr* pFilename = (NStr*)((char*)pBuf + 0x90);
        pFilename->Set(rsrcName);

        // nResource::Load() via vtable +0x20
        typedef bool (*LoadFn)(void*);
        typedef void (*ReleaseFn)(void*);
        void** bufVtbl = *(void***)pBuf;
        if (!((LoadFn)bufVtbl[0x20 / 4])(pBuf)) {
            nKernel_Printf_00403970("nOpenALServer: error loading sound buffer '%s'.", rsrcName);
            ((ReleaseFn)bufVtbl[1])(pBuf);
            return 0;
        }
    }

    return pBuf;
}
