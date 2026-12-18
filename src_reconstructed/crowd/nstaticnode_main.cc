// nstaticnode_main.cc - reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\crowd\nstaticnode_main.cc)
#include "crowd_entities.h"
#include <string.h>

#define NSTATICNODE_FILE "\\Rising Eagle\\code\\nebula2\\src\\crowd\\nstaticnode_main.cc"

void* nStaticNode::m_pShapeNodeClass = 0; // 0x00A26B14

// UNVERIFIED subsystem externs
extern void* nPhysique_CreateStaticBox_004D3450(void* pServer, const float bounds[6]);  // [?] 0x004D3450
extern void* nPhysique_CreateStaticMesh_004D32E0(void* pServer, nRoot* pShape);         // [?] 0x004D32E0
extern void* nPhysique_GetMaterial_004719F0(int matIdx);                                // [?] 0x004719F0
extern void  nOde_SetGeomMaterial_0084E400(void* pGeom, void* pMat);                    // [?] 0x0084E400
extern void* nOde_GetGeomUserData_0084E3C0(void* pGeom);                                // [?] 0x0084E3C0
extern const float* nTransform_GetWorldMatrix_00468870(nRoot* pNode);                   // [?] 0x00468870
extern void  nMatrix_ToQuat_00426FB0(const float mat[16], float outQuat[4]);            // [?] 0x00426FB0
extern void  nSceneNode_Attach_0051DCA0(nRoot* pNode, void* pSceneServer, void* pCtx);  // [?] 0x0051DCA0
extern void  nTransformNode_Attach_0050F7C0(nRoot* pNode, void* pSceneServer, void* pCtx); // [?] 0x0050F7C0

// 0x004AEC20
nStaticNode::nStaticNode()
    : m_iStaticMode(0)
{
    m_strStaticTag.Init();
    m_pShapeNodeClass = nKernelServer_FindClass_00404700("nshapenode");
    if (!m_pShapeNodeClass) {
        n_assert_fail("this->m_pShapeNodeClass", NSTATICNODE_FILE, 0x16);
    }
}

// 0x004AEC80 - Recursively visit children invoking vtable +0x178 (CreateShapePhysics)
void nStaticNode::InitShapesRecursive(nRoot* pNode)
{
    void** pChildNode = *(void***)((char*)pNode + 0x38);
    while (pChildNode && *pChildNode) {
        nRoot* pChild = (nRoot*)((char*)pChildNode - 4);
        void** vtbl = *(void***)this;
        ((void (*)(nStaticNode*, nRoot*))vtbl[0x178 / 4])(this, pChild);
        InitShapesRecursive(pChild);
        void** pNext = (void**)((void**)pChild)[1];
        if (!pNext || !*pNext) return;
        pChildNode = pNext;
    }
}

// 0x004AEE70 - Create static physics collider (mesh or bounding box) for child nShapeNode
void* nStaticNode::CreateShapePhysics(nRoot* pShapeNode)
{
    if (!refPhysiqueServer.targetObject && refPhysiqueServer.targetName) {
        refPhysiqueServer.targetObject = nKernelServer_Lookup_00404270(refPhysiqueServer.targetName);
    }
    if (!refPhysiqueServer.targetObject) {
        n_assert_fail("this->refPhysiqueServer.isvalid()", NSTATICNODE_FILE, 0x46);
    }
    if (!pShapeNode) {
        n_assert_fail("node", NSTATICNODE_FILE, 0x47); // [?] DAT_00973cec
    }

    void* pClass = *(void**)((char*)pShapeNode + 0x30);
    if (pClass != m_pShapeNodeClass) {
        return 0;
    }

    void** pGeomSlot = (void**)((char*)pShapeNode + 0x280);
    if (*pGeomSlot != 0) {
        return *pGeomSlot;
    }

    if (*((unsigned char*)pShapeNode + 0xD0) == 0) {
        ((void (*)(nRoot*))(*(void***)pShapeNode)[0x18 / 4])(pShapeNode); // LoadResources()
    }
    if (*((unsigned char*)pShapeNode + 0x284) == 0) {
        return 0;
    }

    void* pGeom = 0;
    if (*((unsigned char*)pShapeNode + 0x285) == 0) {
        float bounds[6] = {0.0f};
        pGeom = nPhysique_CreateStaticBox_004D3450(refPhysiqueServer.targetObject, bounds);
    } else {
        pGeom = nPhysique_CreateStaticMesh_004D32E0(refPhysiqueServer.targetObject, pShapeNode);
    }

    *pGeomSlot = pGeom;
    int iMatIdx = *(int*)((char*)pShapeNode + 0x288);
    if (iMatIdx != 0) {
        nOde_SetGeomMaterial_0084E400(pGeom, nPhysique_GetMaterial_004719F0(iMatIdx));
    }

    void* pUserData = nOde_GetGeomUserData_0084E3C0(pGeom);
    if (pUserData) {
        *(nRoot**)((char*)pUserData + 4) = this;
        *(nRoot**)((char*)pUserData + 8) = pShapeNode;
    }
    return pGeom;
}

// 0x004AF020 - Propagate world transform to child nodes when m_iStaticMode == 1
void nStaticNode::AttachToScene(void* pSceneServer, void* pRenderCtx)
{
    if (m_iStaticMode == 1) {
        if ((m_ucTransformFlags & 1) != 0) {
            float worldMat[16];
            memcpy(worldMat, nTransform_GetWorldMatrix_00468870(this), sizeof(worldMat));
            float q[4];
            nMatrix_ToQuat_00426FB0(worldMat, q);

            void** pChildNode = *(void***)((char*)this + 0x38);
            while (pChildNode && *pChildNode) {
                nRoot* pChild = (nRoot*)((char*)pChildNode - 4);
                // Copy translation (+0x1A4..+0x1AC) and quaternion (+0x1BC..+0x1C8)
                memcpy((char*)pChild + 0x1A4, &worldMat[12], 12);
                memcpy((char*)pChild + 0x1BC, q, 16);
                *((unsigned char*)pChild + 0x218) = (unsigned char)((*((unsigned char*)pChild + 0x218) & 0xFD) | 1);
                *((unsigned char*)pChild + 0x278) = 1;

                void** pNext = (void**)((void**)pChild)[1];
                pChildNode = (pNext && *pNext) ? pNext : 0;
            }
        }
        nSceneNode_Attach_0051DCA0(this, pSceneServer, pRenderCtx);
        return;
    }
    nTransformNode_Attach_0050F7C0(this, pSceneServer, pRenderCtx);
}

// 0x004AF260 - Convert unit quaternion (x,y,z,w) to 4x4 rotation matrix
void nStaticNode::QuatToMatrix44(float outMat[16], const float quat[4])
{
    float x2 = quat[0] + quat[0];
    float y2 = quat[1] + quat[1];
    float z2 = quat[2] + quat[2];

    float xx = x2 * quat[0];
    float yy = y2 * quat[1];
    float zz = z2 * quat[2];
    float xy = y2 * quat[0];
    float xz = z2 * quat[0];
    float yz = z2 * quat[1];
    float wx = x2 * quat[3];
    float wy = y2 * quat[3];
    float wz = z2 * quat[3];

    outMat[0]  = 1.0f - (zz + yy);
    outMat[1]  = wz + xy;
    outMat[2]  = xz - wy;
    outMat[3]  = 0.0f;
    outMat[4]  = xy - wz;
    outMat[5]  = 1.0f - (zz + xx);
    outMat[6]  = wx + yz;
    outMat[7]  = 0.0f;
    outMat[8]  = wy + xz;
    outMat[9]  = yz - wx;
    outMat[10] = 1.0f - (yy + xx);
    outMat[11] = 0.0f;
    outMat[12] = 0.0f;
    outMat[13] = 0.0f;
    outMat[14] = 0.0f;
    outMat[15] = 1.0f;
}
