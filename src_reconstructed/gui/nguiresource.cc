// nguiresource.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguiresource.cc)
// Verified functions:
//   0x007E2B90 Unload
//   0x007E2C00 Load
//   0x007E2E70 GetRelSize
#include "gui_widgets_extra.h"
#include <string.h>

#define NGUI_RESOURCE_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguiresource.cc"

extern void* nGfxServer2_NewTexture_007E2C00_Helper(const char* name);          // [?]
extern bool  nTexture2_Load_007E2C00_Helper(void* tex, const char* path);       // [?]
extern void  nTexture2_Release_007E2B90_Helper(void* tex);                      // [?]
extern void  nTexture2_GetSize_007E2E70_Helper(void* tex, unsigned short* w, unsigned short* h); // [?]
extern void  n_error_004038D0(const char* fmt, ...);                            // 0x004038D0 [?]

nGuiResource::nGuiResource()
{
    uvRect.x0 = uvRect.y0 = uvRect.x1 = uvRect.y1 = 0.0f;
    color[0] = color[1] = color[2] = color[3] = 1.0f;
    relRect.x0 = relRect.y0 = relRect.x1 = relRect.y1 = 0.0f;
    memset(m_pad58, 0, sizeof(m_pad58));
    refTexture.targetObject = 0;
}

nGuiResource::~nGuiResource()
{
    if (IsValid()) {
        Unload();
    }
}

// 0x005AA0B0 - IsValid
bool nGuiResource::IsValid() const
{
    return refTexture.targetObject != 0;
}

// 0x007E2B90 - Unload (verified against decomp_007e2b90.c)
void nGuiResource::Unload()
{
    if (!IsValid()) {
        n_assert_fail("this->IsValid()", NGUI_RESOURCE_FILE, 0x2A);
    }
    if (!refTexture.targetObject) {
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
    }
    nTexture2_Release_007E2B90_Helper(refTexture.targetObject);
    refTexture.targetObject = 0;
}

// 0x007E2C00 - Load (verified against decomp_007e2c00.c)
bool nGuiResource::Load()
{
    if (IsValid()) {
        n_assert_fail("!this->IsValid()", NGUI_RESOURCE_FILE, 0x0E);
    }
    const char* path = texName.Get();
    if (!path || path[0] == '\0') {
        n_assert_fail("!this->texName.IsEmpty()", NGUI_RESOURCE_FILE, 0x0F);
    }

    char pathBuf[512];
    strncpy(pathBuf, path, sizeof(pathBuf) - 1);
    pathBuf[sizeof(pathBuf) - 1] = '\0';

    if (!refTexture.targetObject) {
        refTexture.targetObject = (nRoot*)nGfxServer2_NewTexture_007E2C00_Helper(pathBuf);
    }
    if (!refTexture.targetObject || !nTexture2_Load_007E2C00_Helper(refTexture.targetObject, pathBuf)) {
        n_error_004038D0("nGuiResource: could not load texture %s!", pathBuf);
        return false;
    }
    return true;
}

// 0x007E2E70 - GetRelSize (verified against decomp_007e2f80.c)
nGuiVec2 nGuiResource::GetRelSize()
{
    nGuiServer* srv = nGuiServer::Instance();
    if (!IsValid()) {
        Load();
    }
    unsigned short texW = 1;
    unsigned short texH = 1;
    if (refTexture.targetObject) {
        nTexture2_GetSize_007E2E70_Helper(refTexture.targetObject, &texW, &texH);
    }
    float w = (uvRect.x1 - uvRect.x0) - 1.0f;
    float h = (uvRect.y1 - uvRect.y0) - 1.0f;
    float refW = (srv->m_vRefSize[0] > 0.0f) ? srv->m_vRefSize[0] : (float)texW;
    float refH = (srv->m_vRefSize[1] > 0.0f) ? srv->m_vRefSize[1] : (float)texH;

    nGuiVec2 out;
    out.x = (refW > 0.0f) ? (w / refW) : 0.0f;
    out.y = (refH > 0.0f) ? (h / refH) : 0.0f;
    return out;
}
