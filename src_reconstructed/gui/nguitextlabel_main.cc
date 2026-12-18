// nguitextlabel_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguitextlabel_main.cc)
// Verified functions:
//   0x0065DED0 SetText
//   0x0065DF40 SetWideText
//   0x0065E0E0 ~nGuiTextLabel
//   0x0065E610 Render
#include "gui_widgets.h"
#include <string.h>

#define NGUI_TEXTLABEL_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguitextlabel_main.cc"

nGuiTextLabel::nGuiTextLabel()
{
    m_iAlignment = 0;
    m_strFont.Init();
    m_refFont.targetObject = 0;
    m_strWideOrAlt.Init();
    m_strText.Init();
    memset(m_pad314, 0, sizeof(m_pad314));
}

// 0x0065E0E0 - destructor (verified teardown order against decomp_0065e0e0.c)
nGuiTextLabel::~nGuiTextLabel()
{
    m_strText.Free();
    m_strWideOrAlt.Free();
    m_refFont.targetObject = 0;
    m_strFont.Free();
}

// 0x0065DED0 - SetText (verified against decomp_0065ded0.c)
void nGuiTextLabel::SetText(const char* text)
{
    if (!text) {
        n_assert_fail("text", NGUI_TEXTLABEL_FILE, 0x2A);
    }
    m_strText.Free();
    m_strText.Set(text);
}

// 0x0065DF40 - SetWideText (verified against decomp_0065df40.c)
void nGuiTextLabel::SetWideText(const unsigned short* text)
{
    if (!text) {
        n_assert_fail("text", NGUI_TEXTLABEL_FILE, 0x31);
    }
    m_strWideOrAlt.Free();
    char asciiBuf[256];
    int i = 0;
    while (text[i] != 0 && i < 255) {
        asciiBuf[i] = (char)(text[i] & 0xFF);
        ++i;
    }
    asciiBuf[i] = '\0';
    m_strWideOrAlt.Set(asciiBuf);
}

// 0x0065E2E0 - RenderText [UNVERIFIED D3DX font draw]
void nGuiTextLabel::RenderText(bool useClip)
{
    (void)useClip;
}

// 0x0065E610 - Render (verified against decomp_0065e610.c)
bool nGuiTextLabel::Render()
{
    if (!isShown) return false;
    nGuiLabel::Render();
    RenderText(false);
    return true;
}
