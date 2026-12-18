// nguiaudioscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguiaudioscreen_main.cc)
// Verified functions (vtable 0x009AA620, sizeof 0x618):
//   0x007AFE50 nGuiAudioScreen
//   0x007B23B0 OnEvent
//   0x007B3B60 OnShow
#include "gui_screens.h"
#include <string.h>

#define NGUI_AUDIOSCREEN_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguiaudioscreen_main.cc"

extern void nGuiAudioScreen_ApplySlider_00470DC0(nGuiAudioScreen* scr, int idx); // 0x00470DC0 [?]

// 0x007AFE50 - nGuiAudioScreen constructor
nGuiAudioScreen::nGuiAudioScreen()
{
    memset(m_pad2C8, 0, sizeof(m_pad2C8));
    refMasterVolumeSlider.targetObject = 0;
    refSfxVolumeSlider.targetObject = 0;
    refMusicVolumeSlider.targetObject = 0;
    refVoiceVolumeSlider.targetObject = 0;
    refSoundQualityCombo.targetObject = 0;
    refSpeakerConfigCombo.targetObject = 0;
    memset(m_pad3F8, 0, sizeof(m_pad3F8));
    m_bMasterDirty = false;
    m_bSfxDirty = false;
    m_bMusicDirty = false;
    m_bVoiceDirty = false;
    memset(m_pad5FC, 0, sizeof(m_pad5FC));
}

nGuiAudioScreen::~nGuiAudioScreen()
{
    refSpeakerConfigCombo.targetObject = 0;
    refSoundQualityCombo.targetObject = 0;
    refVoiceVolumeSlider.targetObject = 0;
    refMusicVolumeSlider.targetObject = 0;
    refSfxVolumeSlider.targetObject = 0;
    refMasterVolumeSlider.targetObject = 0;
}

// 0x007B23B0 - OnEvent (verified slider dirty flags @ +0x5F8..+0x5FB against decomp_007b23b0.c)
void nGuiAudioScreen::OnEvent(const nGuiEvent& ev)
{
    if (ev.type == 0x1D || ev.type == 0x0F || ev.type == 0x10) {
        nGuiWidget* src = ev.refWidget.targetObject;
        if (refMasterVolumeSlider.targetObject && src == refMasterVolumeSlider.targetObject) {
            m_bMasterDirty = true;
            nGuiAudioScreen_ApplySlider_00470DC0(this, 0);
        } else if (refSfxVolumeSlider.targetObject && src == refSfxVolumeSlider.targetObject) {
            m_bSfxDirty = true;
            nGuiAudioScreen_ApplySlider_00470DC0(this, 1);
        } else if (refMusicVolumeSlider.targetObject && src == refMusicVolumeSlider.targetObject) {
            m_bMusicDirty = true;
            nGuiAudioScreen_ApplySlider_00470DC0(this, 2);
        } else if (refVoiceVolumeSlider.targetObject && src == refVoiceVolumeSlider.targetObject) {
            m_bVoiceDirty = true;
            nGuiAudioScreen_ApplySlider_00470DC0(this, 3);
        }
    }
}

// 0x007B3B60 - OnShow
void nGuiAudioScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);
    refMasterVolumeSlider.targetObject = (nGuiWidget*)nKernelServer_New_00404770("nguislider", "AudioMasterVolumeSlider");
    refSfxVolumeSlider.targetObject    = (nGuiWidget*)nKernelServer_New_00404770("nguislider", "AudioSfxVolumeSlider");
    refMusicVolumeSlider.targetObject  = (nGuiWidget*)nKernelServer_New_00404770("nguislider", "AudioMusicVolumeSlider");
    refVoiceVolumeSlider.targetObject  = (nGuiWidget*)nKernelServer_New_00404770("nguislider", "AudioVoiceVolumeSlider");
    refSoundQualityCombo.targetObject  = (nGuiWidget*)nKernelServer_New_00404770("nguicombobox", "AudioQualityCombo");
    refSpeakerConfigCombo.targetObject = (nGuiWidget*)nKernelServer_New_00404770("nguicombobox", "AudioSpeakerCombo");
    nKernelServer_PopCwd_00405130();

    nGuiWidget::OnShow();
}
