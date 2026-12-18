// nswingshapenode_main.cc - Reconstructed from RisingEagle.exe
// Verified functions (vtable 0x009800C0):
//   0x004F05B0  n_init(nSwingShapeNode) -> sizeof 0x888, parent "nshapenode"
//   0x004F0620  nSwingShapeNode::LoadResources
//   0x004F06A0  nSwingShapeNode::UnloadResources
//   0x004F0710  nSwingShapeNode::~nSwingShapeNode
//   0x004F0740  nSwingShapeNode::RenderGeometry (XREF 0x004F07C5)
//   0x004F0850  nSwingShapeNode::RenderShader   (XREFs 0x004F08A8, 0x004F0A83)

#include "nswingshapenode.h"
#include <math.h>
#include <string.h>

static const double RE_TWO_PI        = 6.2831854820251465; // 0x0097AEA8
static const float  RE_SWING_BIAS    = 0.3f;               // 0x0097B928
static const float  RE_SWING_DYNAMIC = 0.7f;               // 0x00979474

// Shader parameter indices observed in 0x004F0740 and 0x004F0850 (nShaderState::Param)
enum
{
    RE_SHD_WIND         = 0x45,
    RE_SHD_SWING        = 0x46,
    RE_SHD_BOX_MIN      = 0x49,
    RE_SHD_BOX_MAX      = 0x4A,
    RE_SHD_BOX_CENTER   = 0x4B
};

nSwingShapeNode::nSwingShapeNode()
    : m_iTimeVarHandle(-1)
    , m_iWindVarHandle(-1)
    , m_fSwingAngle(0.0f)
    , m_fSwingTime(1.0f)
{
}

// 0x004F0710: Destructor
nSwingShapeNode::~nSwingShapeNode()
{
    nShapeNode_Dtor_004F77E0(this);
}

// 0x004F0620: Acquire "time" and "wind" variable handles from nVariableServer.
bool nSwingShapeNode::LoadResources()
{
    if (!nShapeNode_LoadResources_004F7940(this)) {
        return false;
    }

    if (!g_nVariableServer) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\variable/nvariableserver.h", 0x6F);
    }
    m_iTimeVarHandle = nVariableServer_GetHandle_00519E20("time");

    if (!g_nVariableServer) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\variable/nvariableserver.h", 0x6F);
    }
    m_iWindVarHandle = nVariableServer_GetHandle_00519E20("wind");
    return true;
}

// 0x004F06A0: Invalidate variable handles and unload base nShapeNode resources.
void nSwingShapeNode::UnloadResources()
{
    m_iTimeVarHandle = -1;
    m_iWindVarHandle = -1;
    nShapeNode_UnloadResources_004F37F0(this);
}

// 0x004F0740: Push local bounding box extents (params 0x49, 0x4A, 0x4B) to active nShader2.
bool nSwingShapeNode::RenderGeometry(void* sceneServer, void* renderContext)
{
    (void)sceneServer;
    if (!nShapeNode_RenderGeometry_004FACE0(this, renderContext)) {
        return false;
    }

    if (!g_nGfxServer2) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\gfx2/ngfxserver2.h", 0x1D6);
    }

    // Active nShader2 lives in nRef at g_nGfxServer2 + 0x338
    void* pShader = *(void**)((char*)g_nGfxServer2 + 0x338);
    if (!pShader) {
        n_assert_fail("shader", NSWINGSHAPENODE_FILE, 0x6D);
        return false;
    }

    typedef bool (*IsParamUsedFn)(void*, int);
    typedef void (*SetVec3Fn)(void*, int, const void*);
    void** vtbl = *(void***)pShader;
    IsParamUsedFn isParamUsed = (IsParamUsedFn)vtbl[0x48 / 4];
    SetVec3Fn     setVec3     = (SetVec3Fn)vtbl[0x58 / 4];

    if (isParamUsed(pShader, RE_SHD_BOX_MIN)) {
        setVec3(pShader, RE_SHD_BOX_MIN, (char*)this + 0x8C);
    }
    if (isParamUsed(pShader, RE_SHD_BOX_MAX)) {
        setVec3(pShader, RE_SHD_BOX_MAX, (char*)this + 0x98);
    }
    if (isParamUsed(pShader, RE_SHD_BOX_CENTER)) {
        float vCenter[3];
        void* pCenter = nBBox3_Center_004D20E0(this, vCenter);
        setVec3(pShader, RE_SHD_BOX_CENTER, pCenter);
    }
    return true;
}

// 0x004F0850: Compute per-instance wind-sway rotation matrix and bind Swing (0x46) & Wind (0x45) shader params.
bool nSwingShapeNode::RenderShader(void* sceneServer, void* renderContext)
{
    if (!nShapeNode_RenderShader_004FB340(this, sceneServer, renderContext, 0)) {
        return false;
    }

    void* timeVar = nRenderContext_GetVariable_004230D0(renderContext, m_iTimeVarHandle);
    void* windVar = nRenderContext_GetVariable_004230D0(renderContext, m_iWindVarHandle);
    if (!timeVar || !windVar) {
        n_assert_fail("timeVar && windVar", NSWINGSHAPENODE_FILE, 0x8D);
        return false;
    }

    // nVariable::Type: 2 == Float, 3 == Float4
    if (*(int*)((char*)timeVar + 4) != 2) {
        n_assert_fail("Float == this->type", "../../code/nebula2/inc\\variable/nvariable.h", 0x154);
    }
    double dTime = (double)(*(float*)((char*)timeVar + 8));

    if (*(int*)((char*)windVar + 4) != 3) {
        n_assert_fail("Float4 == this->type", "../../code/nebula2/inc\\variable/nvariable.h", 0x16A);
    }
    float windX = *(float*)((char*)windVar + 8);
    float windY = *(float*)((char*)windVar + 12);
    float windZ = *(float*)((char*)windVar + 16);

    if (!g_nGfxServer2) {
        n_assert_fail("Singleton", "../../code/nebula2/inc\\gfx2/ngfxserver2.h", 0x1D6);
    }

    // Current Model transform translation components at nGfxServer2 +0x3C4, +0x3C8, +0x3CC
    float modelX = *(float*)((char*)g_nGfxServer2 + 0x3C4);
    float modelY = *(float*)((char*)g_nGfxServer2 + 0x3C8);
    float modelZ = *(float*)((char*)g_nGfxServer2 + 0x3CC);

    double phase = ((double)modelZ + (double)modelY + (double)modelX + dTime) * RE_TWO_PI / (double)m_fSwingTime;
    float fAngle = m_fSwingAngle * RE_SWING_BIAS + (float)sin(phase) * m_fSwingAngle * RE_SWING_DYNAMIC;

    // Cross product of wind vector with static up-vector (0, 1, 0) yields swing rotation axis
    static const float s_vUp[3] = { 0.0f, 1.0f, 0.0f };
    float vAxis[3];
    vAxis[0] = windY * s_vUp[2] - windZ * s_vUp[1];
    vAxis[1] = windZ * s_vUp[0] - s_vUp[2] * windX;
    vAxis[2] = s_vUp[1] * windX - windY * s_vUp[0];

    float matSwing[16];
    memcpy(matSwing, g_matIdentity_009F3A80, sizeof(matSwing));
    nMatrix44_RotateAxis_004F04B0(matSwing, vAxis, fAngle);

    void* pShader = *(void**)((char*)g_nGfxServer2 + 0x338);
    if (!pShader) {
        n_assert_fail("shader", NSWINGSHAPENODE_FILE, 0xA1);
        return false;
    }

    typedef bool (*IsParamUsedFn)(void*, int);
    typedef void (*SetVec4Fn)(void*, int, const void*);
    typedef void (*SetMat4Fn)(void*, int, const void*);
    void** vtbl = *(void***)pShader;
    IsParamUsedFn isParamUsed = (IsParamUsedFn)vtbl[0x48 / 4];
    SetVec4Fn     setVec4     = (SetVec4Fn)vtbl[0x5C / 4];
    SetMat4Fn     setMat4     = (SetMat4Fn)vtbl[0x60 / 4];

    if (isParamUsed(pShader, RE_SHD_SWING)) {
        setMat4(pShader, RE_SHD_SWING, matSwing);
    }
    if (isParamUsed(pShader, RE_SHD_WIND)) {
        setVec4(pShader, RE_SHD_WIND, (char*)windVar + 8);
    }
    return true;
}
