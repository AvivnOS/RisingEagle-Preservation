// nguiskin_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguiskin_main.cc)
// Verified functions (vtable 0x009ACA40, sizeof 0x198):
//   0x007E1C20 nGuiSkin
//   0x007E0120 FindBrush
//   0x007E02B0 FindResource
//   0x007E1F90 AddBrush
//   0x007E2310 SetTexturePrefix
#include "gui_widgets_extra.h"
#include <string.h>

#define NGUI_SKIN_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguiskin_main.cc"

extern void nGuiSkin_PushBrush_007E1180(nGuiSkin* skin, nGuiResource* res);     // 0x007E1180 [?]

// 0x007E1C20 - nGuiSkin constructor
nGuiSkin::nGuiSkin()
{
    m_arrBrushes.allocSize = 0;
    m_arrBrushes.numElements = 0;
    m_arrBrushes.growSize = 64;
    m_arrBrushes.elements = 0;
    memset(m_pad64, 0, sizeof(m_pad64));
    memset(m_pad8C, 0, sizeof(m_pad8C));
}

nGuiSkin::~nGuiSkin()
{
    for (int i = 0; i < m_arrBrushes.numElements; ++i) {
        nGuiResource* res = m_arrBrushes.elements[i];
        if (res && res->IsValid()) {
            res->Unload();
        }
    }
}

// 0x007E0120 - FindBrush (verified against decomp_007e0120.c)
nGuiResource* nGuiSkin::FindBrush(const char* brushName)
{
    if (!brushName) {
        n_assert_fail("brushName", NGUI_SKIN_FILE, 0x91);
    }
    for (int i = 0; i < m_arrBrushes.numElements; ++i) {
        if (!m_arrBrushes.elements || i < 0 || i >= m_arrBrushes.numElements) {
            n_assert_fail("this->elements && (index >= 0) && (index < this->numElements)",
                          "../../code/nebula2/inc\\util/narray.h", 0x25C);
        }
        nGuiResource* res = m_arrBrushes.elements[i];
        if (res && strcmp(brushName, res->name.Get()) == 0) {
            if (!res->IsValid()) {
                res->Load();
            }
            return res;
        }
    }
    return 0;
}

// 0x007E02B0 - FindResource (verified against decomp_007e02b0.c)
nGuiResource* nGuiSkin::FindResource(const char* resourceName)
{
    if (!resourceName) {
        n_assert_fail("resourceName", NGUI_SKIN_FILE, 0xA3);
    }
    for (int i = 0; i < m_arrBrushes.numElements; ++i) {
        if (!m_arrBrushes.elements || i < 0 || i >= m_arrBrushes.numElements) {
            n_assert_fail("this->elements && (index >= 0) && (index < this->numElements)",
                          "../../code/nebula2/inc\\util/narray.h", 0x25C);
        }
        nGuiResource* res = m_arrBrushes.elements[i];
        if (res && strcmp(resourceName, res->name.Get()) == 0) {
            return res;
        }
    }
    return 0;
}

// 0x007E1F90 - AddBrush (verified against decomp_007e1f90.c)
void nGuiSkin::AddBrush(const char* brushName, const char* texName,
                        const nGuiVec2& uvPos, const nGuiVec2& uvSize,
                        const float color[4])
{
    if (!brushName) {
        n_assert_fail("brushName", NGUI_SKIN_FILE, 0x54);
    }
    if (FindBrush(brushName) != 0) {
        n_assert_fail("!this->FindBrush(brushName)", NGUI_SKIN_FILE, 0x55);
    }

    nGuiResource* res = new nGuiResource();
    res->name.Set(brushName);
    if (texName) {
        res->texName.Set(texName);
    }
    res->uvRect.x0 = uvPos.x;
    res->uvRect.y0 = uvPos.y;
    res->uvRect.x1 = uvPos.x + uvSize.x;
    res->uvRect.y1 = uvPos.y + uvSize.y;
    if (color) {
        for (int i = 0; i < 4; ++i) {
            res->color[i] = color[i];
        }
    }
    nGuiSkin_PushBrush_007E1180(this, res);
}

// 0x007E2310 - SetTexturePrefix (verified against decomp_007e2420.c)
void nGuiSkin::SetTexturePrefix(const char* prefix)
{
    if (prefix) {
        m_strTexturePrefix.Set(prefix);
    } else {
        m_strTexturePrefix.Set("common");
    }
}
