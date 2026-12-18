// Reconstructed from RisingEagle.exe: code/nebula2/src/scene/noccludernode_main.cc
// Custom Rising Eagle occlusion culling scene node (inc/scene/noccludernode.h).

#include "nebula2_ext.h"

namespace re_n2 {

void nOccluderNode::SetBounds(const Vec3& bmin, const Vec3& bmax) {
    this->boundsMin = bmin;
    this->boundsMax = bmax;
    this->occluderEnabled = 1;
}

bool nOccluderNode::TestOccluded(const Vec3& p) const {
    if (!this->occluderEnabled) return false;
    return (p.x >= this->boundsMin.x && p.x <= this->boundsMax.x) &&
           (p.y >= this->boundsMin.y && p.y <= this->boundsMax.y) &&
           (p.z >= this->boundsMin.z && p.z <= this->boundsMax.z);
}

} // namespace re_n2
