// nguioptionsscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguioptionsscreen_main.cc)
// Verified functions (vtable 0x009A0048, sizeof 0x410):
//   0x00707160 nGuiOptionsScreen
//   0x00705750 OnButtonDown
//   0x00707680 OnEvent
//   0x00708B30 OnShow
#include "gui_screens.h"
#include <string.h>

#define NGUI_OPTIONSSCREEN_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguioptionsscreen_main.cc"

extern void nGuiOptionsScreen_SwitchTab_00706550(nGuiOptionsScreen* scr, int tab); // 0x00706550 [?]
extern void nGuiOptionsScreen_ApplyCurrent_006624F0(nGuiOptionsScreen* scr);       // 0x006624F0 [?]
extern bool nNetServer_IsConnected_005A9EF0();                                     // 0x005A9EF0 [?]
extern void nGuiServer_ShowPopupMsg_00707680_Helper(const char* msg);              // [?]

// 0x00707160 - nGuiOptionsScreen constructor
nGuiOptionsScreen::nGuiOptionsScreen()
{
    memset(m_pad2C8, 0, sizeof(m_pad2C8));
    refResetToDefaultButton.targetObject = 0;
    refApplyButton.targetObject = 0;
    refControlsButton.targetObject = 0;
    refGameSettingsButton.targetObject = 0;
    refVideoButton.targetObject = 0;
    refAudioButton.targetObject = 0;
    refSubScreenA.targetObject = 0;
    memset(m_pad398, 0, sizeof(m_pad398));
    refSubScreenB.targetObject = 0;
    memset(m_pad3C8, 0, sizeof(m_pad3C8));
    m_iActiveTab = 0;
    m_iPad404 = 0;
    m_bInputEnabled = true;
    memset(m_pad409, 0, sizeof(m_pad409));
}

nGuiOptionsScreen::~nGuiOptionsScreen()
{
    refSubScreenB.targetObject = 0;
    refSubScreenA.targetObject = 0;
    refAudioButton.targetObject = 0;
    refVideoButton.targetObject = 0;
    refGameSettingsButton.targetObject = 0;
    refControlsButton.targetObject = 0;
    refApplyButton.targetObject = 0;
    refResetToDefaultButton.targetObject = 0;
}

// 0x00705750 - OnButtonDown (verified verbatim against decomp_00705750.c)
bool nGuiOptionsScreen::OnButtonDown(const nGuiVec2& pos)
{
    if (!refSubScreenA.targetObject) {
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
    }
    refSubScreenA.targetObject->OnButtonDown(pos);
    if (!refSubScreenB.targetObject) {
        n_assert_fail("this->targetObject", "../../code/nebula2/inc\\kernel/nref.h", 0xCC);
    }
    refSubScreenB.targetObject->OnButtonDown(pos);
    return false;
}

// 0x00707680 - OnEvent (verified against decomp_00707680.c)
void nGuiOptionsScreen::OnEvent(const nGuiEvent& ev)
{
    if (!m_bInputEnabled) {
        return;
    }
    if (ev.type != 2) {
        return;
    }

    nGuiWidget* src = ev.refWidget.targetObject;
    if (refResetToDefaultButton.targetObject && src == refResetToDefaultButton.targetObject) {
        nGuiOptionsScreen_SwitchTab_00706550(this, m_iActiveTab);
    } else if (refApplyButton.targetObject && src == refApplyButton.targetObject) {
        nGuiOptionsScreen_ApplyCurrent_006624F0(this);
    } else if (refControlsButton.targetObject && src == refControlsButton.targetObject) {
        m_iActiveTab = 0;
        nGuiOptionsScreen_SwitchTab_00706550(this, 0);
        refControlsButton.targetObject->defaultBrush.name.Set("ButtonBackground4");
    } else if (refGameSettingsButton.targetObject && src == refGameSettingsButton.targetObject) {
        m_iActiveTab = 1;
        nGuiOptionsScreen_SwitchTab_00706550(this, 1);
        refGameSettingsButton.targetObject->defaultBrush.name.Set("ButtonBackground4");
    } else if (refVideoButton.targetObject && src == refVideoButton.targetObject) {
        if (nNetServer_IsConnected_005A9EF0()) {
            nGuiServer_ShowPopupMsg_00707680_Helper("Cannot change video settings while connected to server.");
            return;
        }
        m_iActiveTab = 2;
        nGuiOptionsScreen_SwitchTab_00706550(this, 2);
        refVideoButton.targetObject->defaultBrush.name.Set("ButtonBackground4");
    } else if (refAudioButton.targetObject && src == refAudioButton.targetObject) {
        m_iActiveTab = 3;
        nGuiOptionsScreen_SwitchTab_00706550(this, 3);
        refAudioButton.targetObject->defaultBrush.name.Set("ButtonBackground4");
    }
}

// 0x00708B30 - OnShow (verified child widgets & assertions against decomp_00708b30.c)
void nGuiOptionsScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refResetToDefaultButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "optionsScreenResetToDefaultButton");
    if (!refResetToDefaultButton.targetObject) {
        n_assert_fail("ResetToDefaultButton.isvalid()", NGUI_OPTIONSSCREEN_FILE, 0x45);
    }
    refResetToDefaultButton.targetObject->defaultBrush.name.Set("ButtonBackground2");

    refApplyButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "optionsScreenApplyButton");
    if (refApplyButton.targetObject) {
        refApplyButton.targetObject->defaultBrush.name.Set("ButtonBackground1");
    }

    refControlsButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "optionsScreenControlsButton");
    if (!refControlsButton.targetObject) {
        n_assert_fail("ControlsButton.isvalid()", NGUI_OPTIONSSCREEN_FILE, 0x6A);
    }

    refGameSettingsButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "optionsScreenGameSettingsButton");
    if (!refGameSettingsButton.targetObject) {
        n_assert_fail("GameSettingsButton.isvalid()", NGUI_OPTIONSSCREEN_FILE, 0x80);
    }
    refGameSettingsButton.targetObject->defaultBrush.name.Set("ButtonBackground4");

    refVideoButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "optionsScreenVideoTab");
    refAudioButton.targetObject = (nGuiButton*)nKernelServer_New_00404770("nguibutton", "optionsScreenAudioTab");

    nKernelServer_PopCwd_00405130();
    nGuiWidget::OnShow();
}
