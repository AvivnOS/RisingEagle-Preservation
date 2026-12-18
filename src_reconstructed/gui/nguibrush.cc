// nguibrush.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguibrush.cc)
// Verified functions (sizeof(nGuiBrush) == 0x28):
//   0x007E6120 GetGuiResource
//   0x007E6280 GetGuiResourceNoLoad
#include "gui_widgets_extra.h"

#define NGUI_BRUSH_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguibrush.cc"

extern nGuiSkin* nGuiServer_GetSkinByTag_006964C0(nGuiServer* srv, int skinTag); // 0x006964C0 [?]
extern nGuiSkin* nGuiServer_GetDefaultSkin_005CF210(nGuiServer* srv);           // 0x005CF210 [?]
extern void      nGuiServer_EnsureSkinLoaded_007CBD50(nGuiServer* srv);         // 0x007CBD50 [?]
extern void      n_printf_004038D0(const char* fmt, ...);                       // 0x004038D0 [?]

// 0x007E6120 - GetGuiResource (verified against decomp_007e6120.c)
nGuiResource* nGuiBrush::GetGuiResource(int skinTag)
{
    if (skinTag < 0 || skinTag > 1) {
        return 0;
    }
    nGuiServer* srv = nGuiServer::Instance();
    nGuiSkin* skin = nGuiServer_GetSkinByTag_006964C0(srv, skinTag);
    refSkin.targetObject = skin;

    const char* brushName = name.Get();
    if (!refSkin.targetObject) {
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
    }

    guiResource = refSkin.targetObject->FindBrush(brushName);
    if (!guiResource) {
        nGuiServer_EnsureSkinLoaded_007CBD50(srv);
        nGuiSkin* defSkin = nGuiServer_GetDefaultSkin_005CF210(srv);
        refSkin.targetObject = defSkin;
        if (refSkin.targetObject) {
            guiResource = refSkin.targetObject->FindBrush(brushName);
        }
        nGuiServer_EnsureSkinLoaded_007CBD50(srv);
        if (!guiResource) {
            n_printf_004038D0("nGuiBrush: could not resolve brush '%s'!", brushName);
            return 0;
        }
    } else if (!guiResource) {
        n_assert_fail("0 != this->guiResource", NGUI_BRUSH_FILE, 0x27);
    }
    return guiResource;
}

// 0x007E6280 - GetGuiResourceNoLoad (verified against decomp_007e6280.c)
nGuiResource* nGuiBrush::GetGuiResourceNoLoad(int skinTag)
{
    if (skinTag < 0 || skinTag > 1) {
        return 0;
    }
    nGuiServer* srv = nGuiServer::Instance();
    nGuiSkin* skin = nGuiServer_GetSkinByTag_006964C0(srv, skinTag);
    refSkin.targetObject = skin;

    const char* brushName = name.Get();
    if (!refSkin.targetObject) {
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
    }

    guiResource = refSkin.targetObject->FindResource(brushName);
    if (!guiResource) {
        n_assert_fail("0 != this->guiResource", NGUI_BRUSH_FILE, 0x33);
    }
    return guiResource;
}
