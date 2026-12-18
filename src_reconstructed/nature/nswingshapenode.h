// nswingshapenode.h - Reconstructed wind-driven foliage/prop swing scene node for Rising Eagle (2008).
// Binary class size: sizeof(nSwingShapeNode) == 0x888 (verified from n_init @ 0x004F05B0).
// Base class: nShapeNode (sizeof == 0x878; verified against nStaticTerrain @ 0x004F0B00).
// Vtable: 0x009800C0 (slots +0x14 dtor 0x004F0710, +0x18 LoadResources 0x004F0620,
//         +0x1C UnloadResources 0x004F06A0, +0x98 RenderGeometry 0x004F0740,
//         +0x9C RenderShader 0x004F0850).
#ifndef NSWINGSHAPENODE_H
#define NSWINGSHAPENODE_H

#include <stddef.h>
#include <stdint.h>
#include "../frontline/frontline_externs.h"

#define NSWINGSHAPENODE_FILE "\\Rising Eagle\\code\\nebula2\\src\\nature\\nswingshapenode_main.cc"

// Minimal Nebula2 nShapeNode base up to +0x878.
// Bounding box / shader vector fields at +0x8C and +0x98 verified in 0x004F0740.
class nShapeNode : public nSceneNode
{
public:
    virtual ~nShapeNode() {}
    virtual bool LoadResources() { return true; }
    virtual void UnloadResources() {}
    virtual bool RenderGeometry(void* sceneServer, void* renderContext) { (void)sceneServer; (void)renderContext; return true; }
    virtual bool RenderShader(void* sceneServer, void* renderContext) { (void)sceneServer; (void)renderContext; return true; }

protected:
    char m_shapePad134[0x878 - sizeof(nSceneNode)];
};
typedef char nShapeNode_size_is_0x878[(sizeof(nShapeNode) == 0x878) ? 1 : -1];

// Reconstructed nSwingShapeNode (sizeof == 0x888)
class nSwingShapeNode : public nShapeNode
{
public:
    nSwingShapeNode();
    virtual ~nSwingShapeNode();                                                 // 0x004F0710

    virtual bool LoadResources();                                               // 0x004F0620
    virtual void UnloadResources();                                             // 0x004F06A0
    virtual bool RenderGeometry(void* sceneServer, void* renderContext);        // 0x004F0740
    virtual bool RenderShader(void* sceneServer, void* renderContext);          // 0x004F0850

public:
    int   m_iTimeVarHandle;     // +0x878 nVariable::Handle ("time")
    int   m_iWindVarHandle;     // +0x87C nVariable::Handle ("wind")
    float m_fSwingAngle;        // +0x880 max swing amplitude (radians)
    float m_fSwingTime;         // +0x884 swing period (seconds)
};

// Verified binary layout assertions
typedef char nSwingShapeNode_size_is_0x888[(sizeof(nSwingShapeNode) == 0x888) ? 1 : -1];
typedef char nSwingShapeNode_time_is_0x878[(offsetof(nSwingShapeNode, m_iTimeVarHandle) == 0x878) ? 1 : -1];
typedef char nSwingShapeNode_wind_is_0x87C[(offsetof(nSwingShapeNode, m_iWindVarHandle) == 0x87C) ? 1 : -1];
typedef char nSwingShapeNode_angle_is_0x880[(offsetof(nSwingShapeNode, m_fSwingAngle) == 0x880) ? 1 : -1];
typedef char nSwingShapeNode_period_is_0x884[(offsetof(nSwingShapeNode, m_fSwingTime) == 0x884) ? 1 : -1];

// Verified globals & externs referenced by nSwingShapeNode
extern void* g_nVariableServer;                                                 // 0x00A30948
extern float g_matIdentity_009F3A80[16];                                        // 0x009F3A80

extern bool  nShapeNode_LoadResources_004F7940(nShapeNode* self);               // 0x004F7940 [?]
extern void  nShapeNode_UnloadResources_004F37F0(nShapeNode* self);             // 0x004F37F0 [?]
extern void  nShapeNode_Dtor_004F77E0(nShapeNode* self);                        // 0x004F77E0 [?]
extern bool  nShapeNode_RenderGeometry_004FACE0(nShapeNode* self, void* ctx);   // 0x004FACE0 [?]
extern bool  nShapeNode_RenderShader_004FB340(nShapeNode* self, void* s, void* c, void* a); // 0x004FB340 [?]
extern int   nVariableServer_GetHandle_00519E20(const char* name);              // 0x00519E20 [?]
extern void* nRenderContext_GetVariable_004230D0(void* ctx, int handle);        // 0x004230D0 [?]
extern void* nBBox3_Center_004D20E0(void* self, float outCenter[3]);            // 0x004D20E0 [?]
extern void  nMatrix44_RotateAxis_004F04B0(float mat[16], const float axis[3], float angle); // 0x004F04B0 [?]

#endif // NSWINGSHAPENODE_H
