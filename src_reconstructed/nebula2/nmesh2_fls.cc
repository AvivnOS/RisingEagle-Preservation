// Reconstructed from RisingEagle.exe: code/nebula2/src/gfx2/nmesh2_fls.cc
// Verified functions: 0x00544F80 (BeginBuild), 0x00545020 (SetVertex),
//                     0x00545090 (SetFace),    0x00545310 (EndBuild).

#include "nebula2_ext.h"
#include <cmath>
#include <cstdlib>

namespace re_n2 {

static const char* kFlsFile = "\\Rising Eagle\\code\\nebula2\\src\\gfx2\\nmesh2_fls.cc";

// 0x00544F80
void nMesh2Fls::BeginBuild(int32_t verts, int32_t faces) {
    if (this->vertexData != nullptr) {
        n2_assert_fail("!this->vertexData", kFlsFile, 0x3F);
    }
    if (this->faceData != nullptr) {
        n2_assert_fail("!this->faceData", kFlsFile, 0x40);
    }
    if (this->normalData != nullptr) {
        n2_assert_fail("!this->normalData", kFlsFile, 0x41);
    }
    this->numVertices = verts;
    this->activeFaceCount = 0;
    this->numFaces = faces;
    this->vertexData = static_cast<Vec3*>(std::malloc(static_cast<size_t>(verts) * sizeof(Vec3)));
    this->faceData   = static_cast<int32_t*>(std::malloc(static_cast<size_t>(faces) * 3 * sizeof(int32_t)));
    this->normalData = static_cast<Vec3*>(std::malloc(static_cast<size_t>(faces) * sizeof(Vec3)));
}

// 0x00545020
void nMesh2Fls::SetVertex(int32_t index, const Vec3& v) {
    if (this->vertexData == nullptr) {
        n2_assert_fail("this->vertexData", kFlsFile, 0x4E);
    }
    if (index < 0 || index >= this->numVertices) {
        n2_assert_fail("(index >= 0) && (index < this->numVertices)", kFlsFile, 0x4F);
    }
    this->vertexData[index] = v;
}

// 0x00545090
void nMesh2Fls::SetFace(int32_t index, int32_t p0, int32_t p1, int32_t p2) {
    if (this->faceData == nullptr) {
        n2_assert_fail("this->faceData", kFlsFile, 0x5A);
    }
    if (index < 0 || index >= this->numFaces) {
        n2_assert_fail("(index >= 0) && (index < this->numFaces)", kFlsFile, 0x5B);
    }
    if (p0 < 0 || p0 >= this->numVertices) {
        n2_assert_fail("(p0Index >= 0) && (p0Index < this->numVertices)", kFlsFile, 0x5C);
    }
    if (p1 < 0 || p1 >= this->numVertices) {
        n2_assert_fail("(p1Index >= 0) && (p1Index < this->numVertices)", kFlsFile, 0x5D);
    }
    if (p2 < 0 || p2 >= this->numVertices) {
        n2_assert_fail("(p2Index >= 0) && (p2Index < this->numVertices)", kFlsFile, 0x5E);
    }

    int32_t* tri = &this->faceData[index * 3];
    tri[0] = p0;
    tri[1] = p1;
    tri[2] = p2;

    const Vec3& v0 = this->vertexData[p0];
    const Vec3& v1 = this->vertexData[p1];
    const Vec3& v2 = this->vertexData[p2];
    Vec3 e1{ v1.x - v0.x, v1.y - v0.y, v1.z - v0.z };
    Vec3 e2{ v2.x - v0.x, v2.y - v0.y, v2.z - v0.z };
    Vec3 n{
        e1.y * e2.z - e1.z * e2.y,
        e1.z * e2.x - e1.x * e2.z,
        e1.x * e2.y - e1.y * e2.x
    };
    float len = std::sqrt(n.x * n.x + n.y * n.y + n.z * n.z);
    if (len > 1e-6f) {
        n.x /= len; n.y /= len; n.z /= len;
    }
    this->normalData[index] = n;
    this->activeFaceCount++;
}

// 0x00545310
void nMesh2Fls::EndBuild() {
    if (this->numVertices < 1 || this->numFaces < 1) {
        n2_assert_fail("(this->numVertices > 0) && (this->numFaces > 0)", kFlsFile, 0x82);
    }
    if (this->faceData == nullptr || this->vertexData == nullptr) {
        n2_assert_fail("this->faceData && this->vertexData", kFlsFile, 0x83);
    }
    if (this->activeFaceCount != 0) {
        this->opcodeTriCount = this->activeFaceCount;
        this->opcodeVertCount = this->numVertices;
        n2_opcode_set_pointers(this->faceData, this->vertexData);
        n2_opcode_set_strides(12, 12);
        n2_opcode_build_tree(this->opcodeModel, &this->opcodeTriCount);
    }
}

void nMesh2Fls::Release() {
    std::free(this->vertexData); this->vertexData = nullptr;
    std::free(this->faceData);   this->faceData = nullptr;
    std::free(this->normalData); this->normalData = nullptr;
    this->numVertices = 0;
    this->numFaces = 0;
    this->activeFaceCount = 0;
}

} // namespace re_n2
