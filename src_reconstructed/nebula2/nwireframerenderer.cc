// Reconstructed from RisingEagle.exe: code/nebula2/src/gfx2/nwireframerenderer.cc
// Verified functions: 0x005497D0 (DrawLine), 0x005499D0 (DrawTriangle),
//                     0x0054A560 (InitShader), 0x0054A820 (Begin), 0x0054ADD0 (End).

#include "nebula2_ext.h"

namespace re_n2 {

static const char* kWireFile = "\\Rising Eagle\\code\\nebula2\\src\\gfx2\\nwireframerenderer.cc";
static nWireframeVertex* g_wireBatchBuf = nullptr; // DAT_00A30BB4 (512KB = 0x80000 bytes)

// 0x0054A560
void nWireframeRenderer::InitShader(const char* shaderFilename) {
    void* gfx = n2_gfx_get_singleton();
    if (gfx == nullptr) {
        n2_assert_fail("refGfxServer.get()", kWireFile, 0xF0);
    }
    if (shaderFilename == nullptr) {
        n2_assert_fail("shaderFilename", kWireFile, 0xF1);
    }
    if (g_wireBatchBuf == nullptr) {
        g_wireBatchBuf = static_cast<nWireframeVertex*>(n2_alloc(0x80000));
    }
    this->refShader = n2_gfx_new_shader(gfx, shaderFilename);
}

// 0x0054A820
void nWireframeRenderer::Begin(uint32_t, uint32_t, uint32_t, uint32_t, int32_t mode, uint32_t prim) {
    this->batchMode = mode;
    void* gfx = n2_gfx_get_singleton();
    if (gfx == nullptr) {
        n2_assert_fail("Singleton", "../../code/nebula2/inc\\gfx2/ngfxserver2.h", 0x1D6);
    }
    if (!this->initialized) {
        this->primType = prim;
        const char* name = this->shaderNamePtr ? this->shaderNamePtr :
            (this->shaderNameLocal[0] ? this->shaderNameLocal : "shaders:wireframe.fx");
        InitShader(name);
        this->initialized = 1;
    }
    this->batchedCount = 0;
    if (this->refShader == nullptr) {
        n2_assert_fail("this->refShader.isvalid()", kWireFile, 0x11C);
    }
    this->inBegin = 1;
}

// 0x005497D0
void nWireframeRenderer::DrawLine(const Vec3& a, const Vec3& b) {
    if (!this->inBegin) {
        n2_assert_fail("this->inBegin", kWireFile, 0x139);
    }
    if (this->batchMode == 0) {
        if (this->curVerts == nullptr) return;
        if (this->curVertCount + 2 >= this->maxVerts) {
            this->curVertCount = 0;
        }
        nWireframeVertex* dst = &this->curVerts[this->curVertCount];
        dst[0] = { a.x, a.y, a.z, this->color.x, this->color.y, this->color.z, this->color.w };
        dst[1] = { b.x, b.y, b.z, this->color.x, this->color.y, this->color.z, this->color.w };
        this->curVertCount += 2;
        return;
    }
    if (g_wireBatchBuf != nullptr) {
        nWireframeVertex* dst = &g_wireBatchBuf[this->batchedCount];
        dst[0] = { a.x, a.y, a.z, this->color.x, this->color.y, this->color.z, this->color.w };
        dst[1] = { b.x, b.y, b.z, this->color.x, this->color.y, this->color.z, this->color.w };
        this->batchedCount += 2;
    }
}

// 0x005499D0
void nWireframeRenderer::DrawTriangle(const Vec3& a, const Vec3& b, const Vec3& c) {
    if (!this->inBegin) {
        n2_assert_fail("this->inBegin", kWireFile, 0x1B0);
    }
    if (this->batchMode == 0) {
        if (this->curVerts == nullptr) return;
        if (this->curVertCount + 3 >= this->maxVerts) {
            this->curVertCount = 0;
        }
        nWireframeVertex* dst = &this->curVerts[this->curVertCount];
        dst[0] = { a.x, a.y, a.z, this->color.x, this->color.y, this->color.z, this->color.w };
        dst[1] = { b.x, b.y, b.z, this->color.x, this->color.y, this->color.z, this->color.w };
        dst[2] = { c.x, c.y, c.z, this->color.x, this->color.y, this->color.z, this->color.w };
        this->curVertCount += 3;
        return;
    }
    if (g_wireBatchBuf != nullptr) {
        nWireframeVertex* dst = &g_wireBatchBuf[this->batchedCount];
        dst[0] = { a.x, a.y, a.z, this->color.x, this->color.y, this->color.z, this->color.w };
        dst[1] = { b.x, b.y, b.z, this->color.x, this->color.y, this->color.z, this->color.w };
        dst[2] = { c.x, c.y, c.z, this->color.x, this->color.y, this->color.z, this->color.w };
        this->batchedCount += 3;
    }
}

// 0x0054ADD0
void nWireframeRenderer::End() {
    if (!this->inBegin) {
        n2_assert_fail("this->inBegin", kWireFile, 0x1DB);
    }
    this->curVertCount = 0;
    this->batchedCount = 0;
    this->inBegin = 0;
}

} // namespace re_n2
