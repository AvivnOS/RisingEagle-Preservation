// Reconstructed from RisingEagle.exe: code/nebula2/src/gfx2/nd3d9server_device.cc
// Verified binary delta: 0x00411090 (UpdateFeatureSet) + extended nD3D9Server layout.

#include "nebula2_ext.h"

namespace re_n2 {

static const char* kD3dDevFile = "\\Rising Eagle\\code\\nebula2\\src\\gfx2\\nd3d9server_device.cc";

struct IDirect3D9VtblMinimal {
    void* slots[15];
};
struct IDirect3D9Minimal {
    IDirect3D9VtblMinimal* vtbl;
};

// 0x00411090
void nD3D9ServerDelta::UpdateFeatureSet() {
    if (this->m_pD3D9 != nullptr) {
        using GetDeviceCapsFn = int32_t (__stdcall*)(void*, uint32_t, uint32_t, void*);
        using CheckDeviceFormatFn = int32_t (__stdcall*)(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
        auto* d3d = static_cast<IDirect3D9Minimal*>(this->m_pD3D9);
        auto getCaps = reinterpret_cast<GetDeviceCapsFn>(d3d->vtbl->slots[14]); // +0x38
        int32_t hr = getCaps(this->m_pD3D9, 0, 1 /*D3DDEVTYPE_HAL*/, this->devCaps);
        if (hr < 0) {
            n2_d3d9_log_hr(kD3dDevFile, 0x112, hr,
                "GetDeviceCaps() in nD3D9Server::UpdateFeatureSet() failed!", 1);
        }
        auto checkFmt = reinterpret_cast<CheckDeviceFormatFn>(d3d->vtbl->slots[10]); // +0x28
        if (this->pixelShaderVersion < 0xFFFE0200u) {
            if (this->pixelShaderVersion < 0xFFFE0101u) {
                this->featureSet = 1; // DX7
            } else {
                hr = checkFmt(this->m_pD3D9, 0, 1, 0x16, 0, 3, 0x4B);
                this->featureSet = (hr < 0) ? 2u : 3u; // DX8 / DX8SB
            }
        } else {
            hr = checkFmt(this->m_pD3D9, 0, 1, 0x16, 1, 3, 0x72);
            this->featureSet = (hr < 0) ? 4u : 5u; // DX9 / DX9FLT
        }
    } else {
        this->featureSet = 4; // Headless fallback (DX9)
    }

    static const char* kNames[6] = { "invalid", "dx7", "dx8", "dx8sb", "dx9", "dx9flt" };
    const uint32_t idx = (this->featureSet <= 5u) ? this->featureSet : 0u;
    n2_printf("nD3D9Server detected feature set '%s' (pre-override)\n", kNames[idx]);
}

} // namespace re_n2
