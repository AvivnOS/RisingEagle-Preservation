// Phase 7 Integration Smoke Test (build/RisingEagle_re_smoke.exe)
// Exercises real runtime execution across:
//   1. Genuine compiled Radon Labs Nebula2 nKernelServer / nFileServer2 / nTimeServer
//   2. Live re_nebula_bridge forwarding (Lookup, TimeServer, Math, nCrc16File)
//   3. Reconstructed frontline/ (nCrc16, nCrc32, CCryptBlowfish)
//   4. Reconstructed custom Nebula2 extensions (nMesh2Fls, nIntersectServer,
//      nEditSceneServer, nHdrSceneServer, nOccluderNode, nWireframeRenderer)
// with full clean construction AND clean destruction (zero UB/crash).

#include "kernel/nkernelserver.h"
#include "kernel/nfileserver2.h"
#include "kernel/ntimeserver.h"

#include "../frontline/crc.h"
#include "../frontline/crypt_blowfish.h"
#include "nebula2_ext.h"

#include <cmath>
#include <cstdio>
#include <cstring>

struct re_nRoot;
extern re_nRoot*      nKernelServer_Lookup_00404270(const char* path);
extern double         nTimeServer_GetTime();
extern float          nVec3_DistanceTo(const float a[3], const float b[3]);
extern void           nMat44_Invert(float mat[16]);
extern unsigned short nCrc16File(const char* szPath, int bResolveAssign);
extern void*          g_nSceneServer;
extern void           nIntersect_ExcludeNode(void* pServer, void* pNode);
extern void           nIntersect_ClearExclusions(void* pServer);

#define RE_CHECK(cond, msg) do { \
    if (!(cond)) { \
        std::fprintf(stderr, "[SMOKE FAIL] %s (%s:%d)\n", (msg), __FILE__, __LINE__); \
        return 1; \
    } \
} while (0)

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    std::printf("=== Rising Eagle (2008) Phase 7 Integration Smoke Test ===\n");

    // 1. Boot genuine Radon Labs Nebula2 nKernelServer (construct + destroy cleanly)
    {
        nKernelServer ks;
        RE_CHECK(nKernelServer::Instance() == &ks, "nKernelServer::Instance()");
        RE_CHECK(nFileServer2::Instance() != nullptr, "nFileServer2 auto-instantiated");
        RE_CHECK(nTimeServer::Instance() != nullptr, "nTimeServer auto-instantiated");

        // Live bridge calls into genuine vendor Nebula2 NOH & TimeServer
        re_nRoot* fsObj = nKernelServer_Lookup_00404270("/sys/servers/file2");
        RE_CHECK(fsObj != nullptr, "Bridge Lookup('/sys/servers/file2') != nullptr");
        RE_CHECK(reinterpret_cast<void*>(fsObj) == static_cast<void*>(nFileServer2::Instance()),
                 "Bridge Lookup matches genuine nFileServer2::Instance()");

        double t0 = nTimeServer_GetTime();
        RE_CHECK(t0 >= 0.0, "Bridge nTimeServer_GetTime() >= 0");

        // Math bridge via vendor vector3 & matrix44
        const float a[3] = { 1.0f, 2.0f, 3.0f };
        const float b[3] = { 4.0f, 6.0f, 3.0f };
        float dist = nVec3_DistanceTo(a, b);
        RE_CHECK(std::fabs(dist - 5.0f) < 1e-4f, "Bridge nVec3_DistanceTo(3-4-5)");

        float mat[16] = {
            2,0,0,0,
            0,4,0,0,
            0,0,5,0,
            0,0,0,1
        };
        nMat44_Invert(mat);
        RE_CHECK(std::fabs(mat[0] - 0.5f) < 1e-4f && std::fabs(mat[5] - 0.25f) < 1e-4f,
                 "Bridge nMat44_Invert(diag)");
        std::printf("[PASS] Genuine Nebula2 nKernelServer + live bridge (Lookup/Time/Math)\n");
    }

    // 2. Reconstructed frontline/crc.cc (buffer + live file wrapper bridge)
    {
        const unsigned char vec[] = "123456789";
        nCrc16 crc16;
        nCrc32 crc32;
        unsigned short c16 = crc16.Compute(vec, 9);
        unsigned int   c32 = crc32.Compute(vec, 9);
        RE_CHECK(c16 == 0x914Bu, "nCrc16('123456789') == 0x914B");
        RE_CHECK(c32 == 0xCBF43926u, "nCrc32('123456789') == 0xCBF43926");

        const char* tmpPath = "build/crc_smoke_tmp.bin";
        FILE* fp = std::fopen(tmpPath, "wb");
        RE_CHECK(fp != nullptr, "open tmp crc file");
        std::fwrite(vec, 1, 9, fp);
        std::fclose(fp);
        unsigned short fc16 = nCrc16File(tmpPath, 0);
        std::remove(tmpPath);
        RE_CHECK(fc16 == 0x914Bu, "Bridge nCrc16File('123456789') == 0x914B");
        std::printf("[PASS] Reconstructed nCrc16 (0x%04X), nCrc32 (0x%08X), nCrc16File bridge\n", c16, c32);
    }

    // 3. Reconstructed frontline/crypt_blowfish.cc encrypt/decrypt round-trip
    {
        CCryptBlowfish bf;
        const unsigned char key[16] = {
            0x52,0x69,0x73,0x69,0x6E,0x67,0x45,0x61,
            0x67,0x6C,0x65,0x32,0x30,0x30,0x38,0x21
        };
        bf.SetKey(key, 16);
        unsigned char buf[32] = "RisingEagle2008";
        unsigned char orig[16];
        std::memcpy(orig, buf, 16);
        unsigned short len = 16;
        // CCryptBlowfish appends 2-byte original length trailer & rounds up to 8-byte blocks (16 -> 24)
        RE_CHECK(bf.Encrypt(buf, &len) && len == 24, "Blowfish Encrypt succeeded (16 -> 24 bytes)");
        RE_CHECK(std::memcmp(buf, orig, 16) != 0, "Blowfish ciphertext differs from plaintext");
        RE_CHECK(bf.Decrypt(buf, &len) && len == 16, "Blowfish Decrypt succeeded (24 -> 16 bytes)");
        RE_CHECK(std::memcmp(buf, orig, 16) == 0, "Blowfish round-trip matches plaintext");
        std::printf("[PASS] Reconstructed CCryptBlowfish 16-byte round-trip\n");
    }

    // 4. Reconstructed Custom Nebula2 Extensions (full lifecycle + clean destroy)
    {
        // nMesh2Fls
        re_n2::nMesh2Fls fls{};
        fls.BeginBuild(3, 1);
        fls.SetVertex(0, { 0.0f, 0.0f, 0.0f });
        fls.SetVertex(1, { 1.0f, 0.0f, 0.0f });
        fls.SetVertex(2, { 0.0f, 1.0f, 0.0f });
        fls.SetFace(0, 0, 1, 2);
        fls.EndBuild();
        RE_CHECK(fls.activeFaceCount == 1 && fls.opcodeTriCount == 1, "nMesh2Fls build");
        RE_CHECK(std::fabs(fls.normalData[0].z - 1.0f) < 1e-4f, "nMesh2Fls normal Z==1");
        fls.Release();

        // nIntersectServer + cross-TU nIntersect_*
        auto* isrv = new re_n2::nIntersectServer{};
        isrv->ResetQueryStats();
        int dummyNode = 42;
        isrv->CollectShapeNodes(&dummyNode);
        RE_CHECK(isrv->testedCount == 1, "nIntersectServer::CollectShapeNodes");
        nIntersect_ExcludeNode(isrv, &dummyNode);
        nIntersect_ClearExclusions(isrv);
        delete isrv;

        // nEditSceneServer + nHdrSceneServer + nOccluderNode + nWireframeRenderer
        auto* editSrv = new re_n2::nEditSceneServer{};
        g_nSceneServer = editSrv;
        re_n2::nBatchSample batch{};
        batch.sample = &dummyNode;
        editSrv->ComputeBatchVertexFormat(&batch, 8, 0x01u, true, false);
        RE_CHECK(batch.vertexWidth == 19 && (batch.vertexComponents & 0x900u) == 0x900u,
                 "nEditSceneServer::ComputeBatchVertexFormat");
        editSrv->ComputeBloomWeights(true, 256, 1.5f, 1.0f);
        RE_CHECK(editSrv->hdrSampleWeights[0].x > 0.0f, "nEditSceneServer::ComputeBloomWeights");
        editSrv->ComputeGaussBlur5x5(256, 256, 1.0f);
        RE_CHECK(editSrv->EnsureEffectRenderBuffer(800, 600), "nEditSceneServer::EnsureEffectRenderBuffer");
        editSrv->ReleaseHdrBuffers();
        delete editSrv;

        auto* hdrSrv = new re_n2::nHdrSceneServer{};
        hdrSrv->ComputeBloomWeights(false, 128, 1.2f, 1.0f);
        RE_CHECK(hdrSrv->CreateHdrBuffers(800, 600), "nHdrSceneServer::CreateHdrBuffers");
        hdrSrv->ReleaseHdrBuffers();
        delete hdrSrv;

        re_n2::nOccluderNode occ{};
        occ.SetBounds({ -1.0f, -1.0f, -1.0f }, { 1.0f, 1.0f, 1.0f });
        RE_CHECK(occ.TestOccluded({ 0.0f, 0.0f, 0.0f }) && !occ.TestOccluded({ 5.0f, 0.0f, 0.0f }),
                 "nOccluderNode::TestOccluded");

        re_n2::nWireframeRenderer wf{};
        wf.color = { 1.0f, 0.0f, 0.0f, 1.0f };
        re_n2::nWireframeVertex vbuf[16]{};
        wf.curVerts = vbuf;
        wf.maxVerts = 16;
        g_nSceneServer = &dummyNode;
        wf.Begin(0, 0, 0, 0, 0, 1);
        wf.DrawLine({ 0, 0, 0 }, { 1, 2, 3 });
        RE_CHECK(wf.curVertCount == 2, "nWireframeRenderer::DrawLine");
        wf.End();
        g_nSceneServer = nullptr;

        std::printf("[PASS] Reconstructed Nebula2 extensions (nMesh2Fls, nIntersect, nEditScene, nHdr, nOccluder, nWireframe)\n");
    }

    std::printf("SMOKE_PASS\n");
    return 0;
}
