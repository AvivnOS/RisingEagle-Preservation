// Reconstructed from RisingEagle.exe: code/nebula2/src/gfx2/nd3d9rendertotexture_main.cc
// Verified functions: 0x004185B0 (Load), 0x00418503 (Unload), 0x00418742 (CreateRenderTargets).

#include "nebula2_ext.h"
#include <windows.h>

namespace re_n2 {

static const char* kRttFile = "\\Rising Eagle\\code\\nebula2\\src\\gfx2\\nd3d9rendertotexture_main.cc";

// 0x004185B0
bool nD3D9RenderToTexture::Load() {
    if (this->mutexHandle) WaitForSingleObject(static_cast<HANDLE>(this->mutexHandle), INFINITE);
    uint8_t valid = this->isValid;
    if (this->mutexHandle) ReleaseMutex(static_cast<HANDLE>(this->mutexHandle));

    if (valid != 0) {
        n2_assert_fail("!this->IsValid()", kRttFile, 0xD1);
    }
    bool ok = CreateRenderTargets(2);
    if (this->mutexHandle) WaitForSingleObject(static_cast<HANDLE>(this->mutexHandle), INFINITE);
    this->isValid = ok ? 1 : 0;
    if (this->mutexHandle) ReleaseMutex(static_cast<HANDLE>(this->mutexHandle));
    return ok;
}

// 0x00418503
void nD3D9RenderToTexture::Unload() {
    if (!this->isValid) {
        n2_assert_fail("this->IsValid()", kRttFile, 0x90);
    }
    for (int i = 0; i < 20; ++i) {
        this->colorSurfaces[i] = nullptr;
        this->depthSurfaces[i] = nullptr;
    }
    this->refTexture = nullptr;
    if (this->mutexHandle) WaitForSingleObject(static_cast<HANDLE>(this->mutexHandle), INFINITE);
    this->isValid = 0;
    if (this->mutexHandle) ReleaseMutex(static_cast<HANDLE>(this->mutexHandle));
}

// 0x00418742
bool nD3D9RenderToTexture::CreateRenderTargets(int32_t format) {
    void* gfx = n2_gfx_get_singleton();
    if (gfx == nullptr) {
        n2_assert_fail("Singleton", "../../code/nebula2/inc\\gfx2/ngfxserver2.h", 0x1D6);
        return false;
    }
    this->refTexture = n2_gfx_new_render_target(gfx, "RTT", this->texSize, this->texSize, format, 2);
    return this->refTexture != nullptr;
}

} // namespace re_n2
