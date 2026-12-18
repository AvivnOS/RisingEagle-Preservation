// Reconstructed from RisingEagle.exe: code/nebula2/src/scene/nhdrsceneserver_main.cc
// Verified functions: 0x0050CD00 (ComputeBloomWeights), 0x0050D190 (ComputeGaussBlur5x5),
//                     0x0050D750 (ReleaseHdrBuffers),   0x0050E4F0 (CreateHdrBuffers).

#include "nebula2_ext.h"
#include <cmath>
#include <cstdlib>

namespace re_n2 {

static const char* kHdrFile = "\\Rising Eagle\\code\\nebula2\\src\\scene\\nhdrsceneserver_main.cc";

static float HdrGaussian(float x, float y, float rho) {
    const float g = 1.0f / std::sqrt(2.0f * 3.14159265f * rho * rho);
    return g * std::exp(-(x * x + y * y) / (2.0f * rho * rho));
}

// 0x0050CD00
void nHdrSceneServer::ComputeBloomWeights(bool horizontal, int32_t texSize, float deviation, float multiplier) {
    if (texSize < 1) {
        n2_assert_fail("texSize > 0", kHdrFile, 0x218);
        return;
    }
    const float tu = 1.0f / static_cast<float>(texSize);
    const float w0 = HdrGaussian(0.0f, 0.0f, deviation) * multiplier;
    this->hdrSampleWeights[0] = { w0, w0, w0, 0.0f };
    this->hdrSampleOffsets[0] = { 0.0f, 0.0f, 0.0f, 0.0f };

    for (int i = 1; i < 8; ++i) {
        const float w = HdrGaussian(static_cast<float>(i), 0.0f, deviation) * multiplier;
        const float off = static_cast<float>(i) * tu;
        this->hdrSampleWeights[i] = { w, w, w, 0.0f };
        this->hdrSampleOffsets[i] = horizontal ? Vec4{ off, 0.0f, 0.0f, 0.0f } : Vec4{ 0.0f, off, 0.0f, 0.0f };
        this->hdrSampleWeights[i + 7] = { w, w, w, 0.0f };
        this->hdrSampleOffsets[i + 7] = horizontal ? Vec4{ -off, 0.0f, 0.0f, 0.0f } : Vec4{ 0.0f, -off, 0.0f, 0.0f };
    }
}

// 0x0050D190
void nHdrSceneServer::ComputeGaussBlur5x5(uint32_t texWidth, uint32_t texHeight, float multiplier) {
    if (static_cast<int32_t>(texWidth) < 1) {
        n2_assert_fail("texWidth > 0", kHdrFile, 0x240);
        return;
    }
    if (static_cast<int32_t>(texHeight) < 1) {
        n2_assert_fail("texHeight > 0", kHdrFile, 0x241);
        return;
    }
    const float tu = 1.0f / static_cast<float>(texWidth);
    const float tv = 1.0f / static_cast<float>(texHeight);
    float totalWeight = 0.0f;
    int idx = 0;
    for (int y = -2; y <= 2; ++y) {
        for (int x = -2; x <= 2; ++x) {
            if (std::abs(x) + std::abs(y) < 3 && idx < 13) {
                this->hdrSampleOffsets[idx] = { x * tu, y * tv, 0.0f, 0.0f };
                const float w = HdrGaussian(static_cast<float>(x), static_cast<float>(y), 1.0f);
                this->hdrSampleWeights[idx] = { w, w, w, 1.0f };
                totalWeight += w;
                ++idx;
            }
        }
    }
    if (totalWeight > 0.0f) {
        for (int i = 0; i < idx; ++i) {
            const float s = multiplier / totalWeight;
            this->hdrSampleWeights[i].x *= s;
            this->hdrSampleWeights[i].y *= s;
            this->hdrSampleWeights[i].z *= s;
        }
    }
}

// 0x0050D750
void nHdrSceneServer::ReleaseHdrBuffers() {
    this->hdrSceneBuffer = nullptr;
    this->hdrPostBuffer0 = nullptr;
    this->hdrPostBuffer1 = nullptr;
}

// 0x0050E4F0
bool nHdrSceneServer::CreateHdrBuffers(int32_t width, int32_t height) {
    void* gfx = n2_gfx_get_singleton();
    if (gfx == nullptr) {
        n2_assert_fail("Singleton", "../../code/nebula2/inc\\gfx2/ngfxserver2.h", 0x1D6);
        return false;
    }
    if (n2_gfx_get_feature_set(gfx) < 5) {
        n2_assert_fail("gfxServer->GetFeatureSet() >= nGfxServer2::DX9FLT", kHdrFile, 0x69);
    }
    if (this->hdrSceneBuffer == nullptr) {
        this->hdrSceneBuffer = n2_gfx_new_render_target(gfx, "hdrSceneBuffer", width, height, 0x0E, 8);
    }
    return this->hdrSceneBuffer != nullptr;
}

} // namespace re_n2
