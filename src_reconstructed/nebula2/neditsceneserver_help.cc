// Reconstructed from RisingEagle.exe: code/nebula2/src/scene/neditsceneserver_help.cc
// Verified functions: 0x0054B530 (ComputeBloomWeights), 0x0054B9C0 (ComputeGaussBlur5x5),
//                     0x0054C3E0 (ReleaseHdrBuffers),   0x0054D0C0 (EnsureEffectRenderBuffer),
//                     0x0054DFF0 (FindOrLoadShader),    0x0054F420 (AddGrassState).

#include "nebula2_ext.h"
#include <cmath>
#include <cstdlib>

namespace re_n2 {

static const char* kEditHelpFile = "\\Rising Eagle\\code\\nebula2\\src\\scene\\neditsceneserver_help.cc";

static float GaussianDistribution(float x, float y, float rho) {
    const float g = 1.0f / std::sqrt(2.0f * 3.14159265f * rho * rho);
    return g * std::exp(-(x * x + y * y) / (2.0f * rho * rho));
}

// 0x0054B530
void nEditSceneServer::ComputeBloomWeights(bool horizontal, int32_t texSize, float deviation, float multiplier) {
    if (texSize < 1) {
        n2_assert_fail("texSize > 0", kEditHelpFile, 0x142);
        return;
    }
    const float tu = 1.0f / static_cast<float>(texSize);
    const float w0 = GaussianDistribution(0.0f, 0.0f, deviation) * multiplier;
    this->hdrSampleWeights[0] = { w0, w0, w0, 0.0f };
    this->hdrSampleOffsets[0] = { 0.0f, 0.0f, 0.0f, 0.0f };

    for (int i = 1; i < 8; ++i) {
        const float w = GaussianDistribution(static_cast<float>(i), 0.0f, deviation) * multiplier;
        const float off = static_cast<float>(i) * tu;
        this->hdrSampleWeights[i] = { w, w, w, 0.0f };
        this->hdrSampleOffsets[i] = horizontal ? Vec4{ off, 0.0f, 0.0f, 0.0f } : Vec4{ 0.0f, off, 0.0f, 0.0f };
        this->hdrSampleWeights[i + 7] = { w, w, w, 0.0f };
        this->hdrSampleOffsets[i + 7] = horizontal ? Vec4{ -off, 0.0f, 0.0f, 0.0f } : Vec4{ 0.0f, -off, 0.0f, 0.0f };
    }
}

// 0x0054B9C0
void nEditSceneServer::ComputeGaussBlur5x5(uint32_t texWidth, uint32_t texHeight, float multiplier) {
    if (static_cast<int32_t>(texWidth) < 1) {
        n2_assert_fail("texWidth > 0", kEditHelpFile, 0x16A);
        return;
    }
    if (static_cast<int32_t>(texHeight) < 1) {
        n2_assert_fail("texHeight > 0", kEditHelpFile, 0x16B);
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
                const float w = GaussianDistribution(static_cast<float>(x), static_cast<float>(y), 1.0f);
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

// 0x0054C3E0
void nEditSceneServer::ReleaseHdrBuffers() {
    this->hdrSceneBuffer = nullptr;
    this->hdrPostBuffer0 = nullptr;
    this->hdrPostBuffer1 = nullptr;
}

// 0x0054D0C0
bool nEditSceneServer::EnsureEffectRenderBuffer(int32_t width, int32_t height) {
    void* gfx = n2_gfx_get_singleton();
    if (gfx == nullptr) {
        n2_assert_fail("Singleton", "../../code/nebula2/inc\\gfx2/ngfxserver2.h", 0x1D6);
        return false;
    }
    if (n2_gfx_get_feature_set(gfx) < 5) {
        n2_assert_fail("gfxServer->GetFeatureSet() >= nGfxServer2::DX9FLT", kEditHelpFile, 0xF8);
    }
    if (this->renderBuffer == nullptr) {
        this->renderBuffer = n2_gfx_new_render_target(gfx, "EffectRenderBuffer", width, height, 1, 0x38);
    }
    return this->renderBuffer != nullptr;
}

// 0x0054DFF0
void* nEditSceneServer::FindOrLoadShader(const char* shaderName) {
    void* gfx = n2_gfx_get_singleton();
    if (!gfx || !shaderName) return nullptr;
    return n2_gfx_new_shader(gfx, shaderName);
}

// 0x0054F420
void nEditSceneServer::AddGrassState(void* grassDesc) {
    if (this->grassActiveState == nullptr) {
        this->grassActiveState = grassDesc;
    }
}

} // namespace re_n2
