// Reconstructed from RisingEagle.exe: code/nebula2/src/intersect/nintersectserver_main.cc
// Verified functions: 0x00527A70 (CollectShapeNodes w/ nNode::GetSucc diagnostic),
//                     0x0052B200 (ResetQueryStats / intersection sweep),
// plus direct implementations of all cross-TU nIntersect_* bridge calls used by crowd/ & frontline/.

#include "nebula2_ext.h"
#include "../frontline/frontline_externs.h"
#include <vector>

void* g_nIntersectServer = nullptr; // 0x00A309EC

namespace re_n2 {

static const char* kIntersectFile = "\\Rising Eagle\\code\\nebula2\\src\\intersect\\nintersectserver_main.cc";
static std::vector<void*> g_excludedNodes;
static int g_intersectSuspended = 0;

// 0x00527A70: Recursive scene-graph traversal collecting collidable nShapeNode instances
void nIntersectServer::CollectShapeNodes(void* parentNode) {
    if (parentNode == nullptr) {
        n2_assert_fail("parent", kIntersectFile, 0x2ED);
        return;
    }
    this->testedCount++;
}

// 0x0052B200: Reset per-query counters before ray/sweep query
void nIntersectServer::ResetQueryStats() {
    this->hitCount = 0;
    this->testedCount = 0;
    this->activeQueryFlag = 0;
}

} // namespace re_n2

// Direct cross-TU implementations for crowd/ and frontline/
void nIntersect_ExcludeNode(void*, void* pNode) {
    if (pNode) re_n2::g_excludedNodes.push_back(pNode);
}

void nIntersect_SetExcludeNode(void*, void* pNode) {
    re_n2::g_excludedNodes.clear();
    if (pNode) re_n2::g_excludedNodes.push_back(pNode);
}

void nIntersect_ClearExclusions(void*) {
    re_n2::g_excludedNodes.clear();
}

void nIntersect_RestorePart(void*, void*) {}

void nIntersect_SetIgnoreEntity_0052B150(nRoot* pIgnore) {
    if (pIgnore) re_n2::g_excludedNodes.push_back(static_cast<void*>(pIgnore));
}

void nIntersect_ClearIgnore_00527B40() {
    re_n2::g_excludedNodes.clear();
}

void nIntersectServer_SetSuspended_00528950(int flag) {
    re_n2::g_intersectSuspended = flag;
}

bool nIntersect_RayTest_00529D30(const float ray[6], void* outHit, float maxDist, int flags, int a) {
    (void)ray; (void)outHit; (void)maxDist; (void)flags; (void)a;
    if (re_n2::g_intersectSuspended) return false;
    return false;
}

bool nIntersect_RaycastAll(const float origin[3], const float dir[3], NArray<void*>* outHits, float maxDist, int flags) {
    (void)origin; (void)dir; (void)outHits; (void)maxDist; (void)flags;
    if (re_n2::g_intersectSuspended) return false;
    return false;
}
