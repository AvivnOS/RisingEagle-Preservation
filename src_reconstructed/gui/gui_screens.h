// gui_screens.h - Reconstructed Batch 4B Sub-groups 2 & 3 GUI menu/options/profile/lobby screens.
// All class sizes, base classes (all inherit nGuiFormLayout == 0x2C8), and vtables verified from RisingEagle.exe:
// Sub-group 2 (Options, Controls, Settings & Credits — 11 classes):
//   nGuiOptionsScreen           : nGuiFormLayout (sizeof == 0x410, vtable 0x009A0048)
//   nGuiAudioScreen             : nGuiFormLayout (sizeof == 0x618, vtable 0x009AA620)
//   nGuiVideoScreen             : nGuiFormLayout (sizeof == 0x4D0, vtable 0x00995708)
//   nGuiControlsScreen          : nGuiFormLayout (sizeof == 0x460, vtable 0x009A7A30)
//   nGuiControlsCommonScreen    : nGuiFormLayout (sizeof == 0x460, vtable 0x009A8038)
//   nGuiControlsSpeceficScreen  : nGuiFormLayout (sizeof == 0x360, vtable 0x009A70F0)
//   nGuiGameSettingsScreen      : nGuiFormLayout (sizeof == 0x3C8, vtable 0x009A47A0)
//   nGuiGameSettingsDroneScreen : nGuiFormLayout (sizeof == 0x448, vtable 0x009A4C20)
//   nGuiOrderOfBattleScreen     : nGuiFormLayout (sizeof == 0x878, vtable 0x0099EC98)
//   nGuiCreditsScreen           : nGuiFormLayout (sizeof == 0x350, vtable 0x009A5E18)
//   nGuiDisconnectServerScreen  : nGuiFormLayout (sizeof == 0x3B8, vtable 0x009A55F8)
#ifndef GUI_SCREENS_H
#define GUI_SCREENS_H

#include <stddef.h>
#include <stdint.h>
#include "gui_widgets_extra.h"

// ============================================================================
// nGuiOptionsScreen (sizeof == 0x410, inherits nGuiFormLayout 0x2C8, vt 0x009A0048)
// ============================================================================
class nGuiOptionsScreen : public nGuiFormLayout
{
public:
    nGuiOptionsScreen();                                                        // 0x00707160
    virtual ~nGuiOptionsScreen();

    virtual bool OnButtonDown(const nGuiVec2& pos);                             // 0x00705750
    virtual void OnShow();                                                      // 0x00708B30
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x00707680

public:
    char             m_pad2C8[0x328 - 0x2C8];   // +0x2C8..+0x327 UNVERIFIED label refs
    NRef<nGuiButton> refResetToDefaultButton;   // +0x328..+0x337 (target @ +0x334)
    NRef<nGuiButton> refApplyButton;            // +0x338..+0x347 (target @ +0x344)
    NRef<nGuiButton> refControlsButton;         // +0x348..+0x357 (target @ +0x354)
    NRef<nGuiButton> refGameSettingsButton;     // +0x358..+0x367 (target @ +0x364)
    NRef<nGuiButton> refVideoButton;            // +0x368..+0x377 (target @ +0x374)
    NRef<nGuiButton> refAudioButton;            // +0x378..+0x387 (target @ +0x384)
    NRef<nGuiWidget> refSubScreenA;             // +0x388..+0x397 (target @ +0x394)
    char             m_pad398[0x3B8 - 0x398];   // +0x398..+0x3B7 UNVERIFIED
    NRef<nGuiWidget> refSubScreenB;             // +0x3B8..+0x3C7 (target @ +0x3C4)
    char             m_pad3C8[0x400 - 0x3C8];   // +0x3C8..+0x3FF UNVERIFIED
    int              m_iActiveTab;              // +0x400
    int              m_iPad404;                 // +0x404 UNVERIFIED
    bool             m_bInputEnabled;           // +0x408
    char             m_pad409[0x410 - 0x409];   // +0x409..+0x40F UNVERIFIED
};
typedef char nGuiOptionsScreen_size_is_0x410[(sizeof(nGuiOptionsScreen) == 0x410) ? 1 : -1];
typedef char nGuiOptionsScreen_subA_is_0x394[(offsetof(nGuiOptionsScreen, refSubScreenA) + offsetof(NRef<nGuiWidget>, targetObject) == 0x394) ? 1 : -1];
typedef char nGuiOptionsScreen_subB_is_0x3C4[(offsetof(nGuiOptionsScreen, refSubScreenB) + offsetof(NRef<nGuiWidget>, targetObject) == 0x3C4) ? 1 : -1];
typedef char nGuiOptionsScreen_en_is_0x408[(offsetof(nGuiOptionsScreen, m_bInputEnabled) == 0x408) ? 1 : -1];

// ============================================================================
// nGuiAudioScreen (sizeof == 0x618, inherits nGuiFormLayout 0x2C8, vt 0x009AA620)
// ============================================================================
class nGuiAudioScreen : public nGuiFormLayout
{
public:
    nGuiAudioScreen();                                                          // 0x007AFE50
    virtual ~nGuiAudioScreen();

    virtual void OnShow();                                                      // 0x007B3B60
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x007B23B0

public:
    char             m_pad2C8[0x398 - 0x2C8];   // +0x2C8..+0x397 UNVERIFIED widget refs
    NRef<nGuiWidget> refMasterVolumeSlider;     // +0x398..+0x3A7 (target @ +0x3A4)
    NRef<nGuiWidget> refSfxVolumeSlider;        // +0x3A8..+0x3B7 (target @ +0x3B4)
    NRef<nGuiWidget> refMusicVolumeSlider;      // +0x3B8..+0x3C7 (target @ +0x3C4)
    NRef<nGuiWidget> refVoiceVolumeSlider;      // +0x3C8..+0x3D7 (target @ +0x3D4)
    NRef<nGuiWidget> refSoundQualityCombo;      // +0x3D8..+0x3E7 (target @ +0x3E4)
    NRef<nGuiWidget> refSpeakerConfigCombo;     // +0x3E8..+0x3F7 (target @ +0x3F4)
    char             m_pad3F8[0x5F8 - 0x3F8];   // +0x3F8..+0x5F7 UNVERIFIED
    bool             m_bMasterDirty;            // +0x5F8
    bool             m_bSfxDirty;               // +0x5F9
    bool             m_bMusicDirty;             // +0x5FA
    bool             m_bVoiceDirty;             // +0x5FB
    char             m_pad5FC[0x618 - 0x5FC];   // +0x5FC..+0x617 UNVERIFIED
};
typedef char nGuiAudioScreen_size_is_0x618[(sizeof(nGuiAudioScreen) == 0x618) ? 1 : -1];
typedef char nGuiAudioScreen_vol_is_0x3A4[(offsetof(nGuiAudioScreen, refMasterVolumeSlider) + offsetof(NRef<nGuiWidget>, targetObject) == 0x3A4) ? 1 : -1];
typedef char nGuiAudioScreen_dirty_is_0x5F8[(offsetof(nGuiAudioScreen, m_bMasterDirty) == 0x5F8) ? 1 : -1];

// ============================================================================
// nGuiVideoScreen (sizeof == 0x4D0, inherits nGuiFormLayout 0x2C8, vt 0x00995708)
// ============================================================================
class nGuiVideoScreen : public nGuiFormLayout
{
public:
    nGuiVideoScreen();                                                          // 0x00661B70
    virtual ~nGuiVideoScreen();

    virtual void OnShow();                                                      // 0x00667620
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x006652E0

public:
    char               m_pad2C8[0x3E8 - 0x2C8]; // +0x2C8..+0x3E7 UNVERIFIED labels
    NRef<nGuiComboBox> refQualityPresetCombo;   // +0x3E8..+0x3F7 (target @ +0x3F4)
    NRef<nGuiComboBox> refEffectsCombo;         // +0x3F8..+0x407 (target @ +0x404)
    NRef<nGuiComboBox> refTexturesCombo;        // +0x408..+0x417 (target @ +0x414)
    NRef<nGuiComboBox> refResolutionCombo;      // +0x418..+0x427 (target @ +0x424)
    char               m_pad428[0x4A8 - 0x428]; // +0x428..+0x4A7 UNVERIFIED combos
    NRef<nGuiButton>   refVSyncButton;          // +0x4A8..+0x4B7 (target @ +0x4B4)
    char               m_pad4B8[0x4C4 - 0x4B8]; // +0x4B8..+0x4C3 UNVERIFIED
    bool               m_bSettingsChanged;      // +0x4C4
    char               m_pad4C5[0x4D0 - 0x4C5]; // +0x4C5..+0x4CF UNVERIFIED
};
typedef char nGuiVideoScreen_size_is_0x4D0[(sizeof(nGuiVideoScreen) == 0x4D0) ? 1 : -1];
typedef char nGuiVideoScreen_preset_is_0x3F4[(offsetof(nGuiVideoScreen, refQualityPresetCombo) + offsetof(NRef<nGuiComboBox>, targetObject) == 0x3F4) ? 1 : -1];
typedef char nGuiVideoScreen_vsync_is_0x4B4[(offsetof(nGuiVideoScreen, refVSyncButton) + offsetof(NRef<nGuiButton>, targetObject) == 0x4B4) ? 1 : -1];

// ============================================================================
// nGuiControlsScreen (sizeof == 0x460, inherits nGuiFormLayout 0x2C8, vt 0x009A7A30)
// ============================================================================
class nGuiControlsScreen : public nGuiFormLayout
{
public:
    nGuiControlsScreen();                                                       // 0x007850D0
    virtual ~nGuiControlsScreen();

    virtual void OnShow();                                                      // 0x00785800
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x00782A80

public:
    char             m_pad2C8[0x2E8 - 0x2C8];   // +0x2C8..+0x2E7 UNVERIFIED
    NRef<nGuiButton> refGeneralControlsButton;  // +0x2E8..+0x2F7 (target @ +0x2F4)
    NRef<nGuiButton> refBHControlsButton;       // +0x2F8..+0x307 (target @ +0x304)
    char             m_pad308[0x3B8 - 0x308];   // +0x308..+0x3B7 UNVERIFIED frame refs
    NRef<nGuiWidget> refCommonControlsScreen;   // +0x3B8..+0x3C7 (target @ +0x3C4)
    char             m_pad3C8[0x43C - 0x3C8];   // +0x3C8..+0x43B UNVERIFIED
    int              m_iActiveTab;              // +0x43C
    int              m_iStateFlags;             // +0x440
    int              m_iTabCount;               // +0x444
    char             m_pad448[0x460 - 0x448];   // +0x448..+0x45F UNVERIFIED
};
typedef char nGuiControlsScreen_size_is_0x460[(sizeof(nGuiControlsScreen) == 0x460) ? 1 : -1];
typedef char nGuiControlsScreen_gen_is_0x2F4[(offsetof(nGuiControlsScreen, refGeneralControlsButton) + offsetof(NRef<nGuiButton>, targetObject) == 0x2F4) ? 1 : -1];
typedef char nGuiControlsScreen_tab_is_0x43C[(offsetof(nGuiControlsScreen, m_iActiveTab) == 0x43C) ? 1 : -1];

// ============================================================================
// nGuiControlsCommonScreen (sizeof == 0x460, inherits nGuiFormLayout 0x2C8, vt 0x009A8038)
// ============================================================================
class nGuiControlsCommonScreen : public nGuiFormLayout
{
public:
    nGuiControlsCommonScreen();                                                 // 0x0078A5D0
    virtual ~nGuiControlsCommonScreen();

    virtual bool OnButtonUp(const nGuiVec2& pos);                               // 0x00789440
    virtual bool OnRButtonUp(const nGuiVec2& pos);                              // 0x00789660
    virtual bool OnChar(unsigned char c);                                       // 0x00789700
    virtual void OnShow();                                                      // 0x0078E740
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x0078DBA0

    nGuiTextLabel* CreateBindLabel(const char* name, const char* fontName);     // 0x0078BAB0
    nGuiButton*    CreateBindButton(const char* name, const char* fontName);    // 0x0078BD90

public:
    char             m_pad2C8[0x3D8 - 0x2C8];   // +0x2C8..+0x3D7 UNVERIFIED
    NRef<nGuiWidget> refKeyBindTable;           // +0x3D8..+0x3E7 (target @ +0x3E4)
    NRef<nGuiWidget> refMouseBindWidget;        // +0x3E8..+0x3F7 (target @ +0x3F4)
    char             m_pad3F8[0x40C - 0x3F8];   // +0x3F8..+0x40B UNVERIFIED
    bool             m_bCapturingKey;           // +0x40C
    char             m_pad40D[0x440 - 0x40D];   // +0x40D..+0x43F UNVERIFIED
    int              m_iSelectedRow;            // +0x440
    char             m_pad444[0x460 - 0x444];   // +0x444..+0x45F UNVERIFIED
};
typedef char nGuiControlsCommonScreen_size_is_0x460[(sizeof(nGuiControlsCommonScreen) == 0x460) ? 1 : -1];
typedef char nGuiControlsCommonScreen_tbl_is_0x3E4[(offsetof(nGuiControlsCommonScreen, refKeyBindTable) + offsetof(NRef<nGuiWidget>, targetObject) == 0x3E4) ? 1 : -1];
typedef char nGuiControlsCommonScreen_cap_is_0x40C[(offsetof(nGuiControlsCommonScreen, m_bCapturingKey) == 0x40C) ? 1 : -1];

// ============================================================================
// nGuiControlsSpeceficScreen (sizeof == 0x360, inherits nGuiFormLayout 0x2C8, vt 0x009A70F0)
// ============================================================================
class nGuiControlsSpeceficScreen : public nGuiFormLayout
{
public:
    nGuiControlsSpeceficScreen();                                               // 0x00776A10
    virtual ~nGuiControlsSpeceficScreen();

    virtual bool OnButtonUp(const nGuiVec2& pos);                               // 0x00775B90
    virtual bool OnRButtonUp(const nGuiVec2& pos);                              // 0x00775CE0
    virtual bool OnChar(unsigned char c);                                       // 0x00775D80
    virtual void OnShow();                                                      // 0x0077A230
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x007798F0

    nGuiTextLabel* CreateBindLabel(const char* name, const char* fontName);     // 0x00777780
    nGuiButton*    CreateBindButton(const char* name, const char* fontName);    // 0x00777A60

public:
    NRef<nGuiTextLabel> refHeaderLabel;         // +0x2C8..+0x2D7 (target @ +0x2D4)
    NRef<nGuiWidget>    refKeyBindTable;        // +0x2D8..+0x2E7 (target @ +0x2E4)
    NRef<nGuiWidget>    refMouseBindWidget;     // +0x2E8..+0x2F7 (target @ +0x2F4)
    char                m_pad2F8[0x30C - 0x2F8];// +0x2F8..+0x30B UNVERIFIED
    bool                m_bCapturingKey;        // +0x30C
    char                m_pad30D[0x340 - 0x30D];// +0x30D..+0x33F UNVERIFIED
    int                 m_iSelectedRow;         // +0x340
    char                m_pad344[0x360 - 0x344];// +0x344..+0x35F UNVERIFIED
};
typedef char nGuiControlsSpeceficScreen_size_is_0x360[(sizeof(nGuiControlsSpeceficScreen) == 0x360) ? 1 : -1];
typedef char nGuiControlsSpeceficScreen_tbl_is_0x2E4[(offsetof(nGuiControlsSpeceficScreen, refKeyBindTable) + offsetof(NRef<nGuiWidget>, targetObject) == 0x2E4) ? 1 : -1];
typedef char nGuiControlsSpeceficScreen_cap_is_0x30C[(offsetof(nGuiControlsSpeceficScreen, m_bCapturingKey) == 0x30C) ? 1 : -1];

// ============================================================================
// nGuiGameSettingsScreen (sizeof == 0x3C8, inherits nGuiFormLayout 0x2C8, vt 0x009A47A0)
// ============================================================================
class nGuiGameSettingsScreen : public nGuiFormLayout
{
public:
    nGuiGameSettingsScreen();                                                   // 0x00748810
    virtual ~nGuiGameSettingsScreen();

    virtual bool OnButtonDown(const nGuiVec2& pos);                             // 0x00749880
    virtual bool OnButtonUp(const nGuiVec2& pos);                               // 0x00749900
    virtual void OnShow();                                                      // 0x0074B660
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x00749980

public:
    char             m_pad2C8[0x368 - 0x2C8];   // +0x2C8..+0x367 UNVERIFIED frame refs
    NRef<nGuiButton> refTrooperSettingsButton;  // +0x368..+0x377 (target @ +0x374)
    NRef<nGuiButton> refAbeSettingsButton;      // +0x378..+0x387 (target @ +0x384)
    NRef<nGuiWidget> refSubScreenA;             // +0x388..+0x397 (target @ +0x394)
    NRef<nGuiWidget> refSubScreenB;             // +0x398..+0x3A7 (target @ +0x3A4)
    char             m_pad3A8[0x3C0 - 0x3A8];   // +0x3A8..+0x3BF UNVERIFIED
    int              m_iActiveTab;              // +0x3C0
    int              m_iPad3C4;                 // +0x3C4 UNVERIFIED
};
typedef char nGuiGameSettingsScreen_size_is_0x3C8[(sizeof(nGuiGameSettingsScreen) == 0x3C8) ? 1 : -1];
typedef char nGuiGameSettingsScreen_subA_is_0x394[(offsetof(nGuiGameSettingsScreen, refSubScreenA) + offsetof(NRef<nGuiWidget>, targetObject) == 0x394) ? 1 : -1];
typedef char nGuiGameSettingsScreen_tab_is_0x3C0[(offsetof(nGuiGameSettingsScreen, m_iActiveTab) == 0x3C0) ? 1 : -1];

// ============================================================================
// nGuiGameSettingsDroneScreen (sizeof == 0x448, inherits nGuiFormLayout 0x2C8, vt 0x009A4C20)
// ============================================================================
class nGuiGameSettingsDroneScreen : public nGuiFormLayout
{
public:
    nGuiGameSettingsDroneScreen();                                              // 0x0074CDD0
    virtual ~nGuiGameSettingsDroneScreen();

    virtual void OnShow();                                                      // 0x0074E5B0
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x00751240

public:
    char             m_pad2C8[0x398 - 0x2C8];   // +0x2C8..+0x397 UNVERIFIED labels/sliders
    NRef<nGuiButton> refRightCrosshairArrow;    // +0x398..+0x3A7 (target @ +0x3A4)
    NRef<nGuiButton> refLeftCrosshairArrow;     // +0x3A8..+0x3B7 (target @ +0x3B4)
    NRef<nGuiButton> refAutoReloadButton;       // +0x3B8..+0x3C7 (target @ +0x3C4)
    char             m_pad3C8[0x428 - 0x3C8];   // +0x3C8..+0x427 UNVERIFIED
    bool             m_bDirty;                  // +0x428
    bool             m_bInputEnabled;           // +0x429
    char             m_pad42A[0x448 - 0x42A];   // +0x42A..+0x447 UNVERIFIED
};
typedef char nGuiGameSettingsDroneScreen_size_is_0x448[(sizeof(nGuiGameSettingsDroneScreen) == 0x448) ? 1 : -1];
typedef char nGuiGameSettingsDroneScreen_arrR_is_0x3A4[(offsetof(nGuiGameSettingsDroneScreen, refRightCrosshairArrow) + offsetof(NRef<nGuiButton>, targetObject) == 0x3A4) ? 1 : -1];
typedef char nGuiGameSettingsDroneScreen_en_is_0x429[(offsetof(nGuiGameSettingsDroneScreen, m_bInputEnabled) == 0x429) ? 1 : -1];

// ============================================================================
// nGuiOrderOfBattleScreen (sizeof == 0x878, inherits nGuiFormLayout 0x2C8, vt 0x0099EC98)
// ============================================================================
class nGuiOrderOfBattleScreen : public nGuiFormLayout
{
public:
    nGuiOrderOfBattleScreen();                                                  // 0x006F6000
    virtual ~nGuiOrderOfBattleScreen();

    virtual void OnKeyUp(int key);                                              // 0x006F1160
    virtual void OnShow();                                                      // 0x006FDA30
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x006F9380

public:
    char                m_pad2C8[0x4C8 - 0x2C8];// +0x2C8..+0x4C7 UNVERIFIED loadout refs
    NRef<nGuiTextEntry> refProfileNameEntry;    // +0x4C8..+0x4D7 (target @ +0x4D4)
    NRef<nGuiButton>    refApplyButton;         // +0x4D8..+0x4E7 (target @ +0x4E4)
    NRef<nGuiButton>    refRemoveButton;        // +0x4E8..+0x4F7 (target @ +0x4F4)
    char                m_pad4F8[0x878 - 0x4F8];// +0x4F8..+0x877 UNVERIFIED
};
typedef char nGuiOrderOfBattleScreen_size_is_0x878[(sizeof(nGuiOrderOfBattleScreen) == 0x878) ? 1 : -1];
typedef char nGuiOrderOfBattleScreen_entry_is_0x4D4[(offsetof(nGuiOrderOfBattleScreen, refProfileNameEntry) + offsetof(NRef<nGuiTextEntry>, targetObject) == 0x4D4) ? 1 : -1];

// ============================================================================
// nGuiCreditsScreen (sizeof == 0x350, inherits nGuiFormLayout 0x2C8, vt 0x009A5E18)
// ============================================================================
class nGuiCreditsScreen : public nGuiFormLayout
{
public:
    nGuiCreditsScreen();                                                        // 0x007656F0
    virtual ~nGuiCreditsScreen();

    virtual void OnShow();                                                      // 0x00765F40

public:
    NRef<nGuiLabel> refCreditsBg;               // +0x2C8..+0x2D7 (target @ +0x2D4)
    NRef<nGuiLabel> refCompanyLogo;             // +0x2D8..+0x2E7 (target @ +0x2E4)
    NRef<nGuiLabel> refCreditsLabel;            // +0x2E8..+0x2F7 (target @ +0x2F4)
    char            m_pad2F8[0x31C - 0x2F8];    // +0x2F8..+0x31B UNVERIFIED
    NArray<NStr>    m_arrCreditPages;           // +0x31C..+0x32F
    int             m_iCurrentPage;             // +0x330
    int             m_iPageCount;               // +0x334
    char            m_pad338[0x350 - 0x338];    // +0x338..+0x34F UNVERIFIED
};
typedef char nGuiCreditsScreen_size_is_0x350[(sizeof(nGuiCreditsScreen) == 0x350) ? 1 : -1];
typedef char nGuiCreditsScreen_bg_is_0x2D4[(offsetof(nGuiCreditsScreen, refCreditsBg) + offsetof(NRef<nGuiLabel>, targetObject) == 0x2D4) ? 1 : -1];
typedef char nGuiCreditsScreen_pages_is_0x31C[(offsetof(nGuiCreditsScreen, m_arrCreditPages) == 0x31C) ? 1 : -1];

// ============================================================================
// nGuiDisconnectServerScreen (sizeof == 0x3B8, inherits nGuiFormLayout 0x2C8, vt 0x009A55F8)
// ============================================================================
class nGuiDisconnectServerScreen : public nGuiFormLayout
{
public:
    nGuiDisconnectServerScreen();
    virtual ~nGuiDisconnectServerScreen();

    virtual void OnShow();                                                      // 0x0075C530
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x0075BFD0

    void         SetMessageText(const char* text);                              // 0x0075CF20
    void         SetWrappedMessageText(const char* text);                       // 0x0075D760

public:
    NRef<nGuiLabel>     refBackgroundLabel;     // +0x2C8..+0x2D7 (target @ +0x2D4)
    char                m_pad2D8[0x308 - 0x2D8];// +0x2D8..+0x307 UNVERIFIED
    NRef<nGuiButton>    refYesButton;           // +0x308..+0x317 (target @ +0x314)
    NRef<nGuiButton>    refNoButton;            // +0x318..+0x327 (target @ +0x324)
    char                m_pad328[0x33C - 0x328];// +0x328..+0x33B UNVERIFIED
    NArray<nGuiWidget*> m_arrMessageLines;      // +0x33C..+0x34F
    char                m_pad350[0x3B8 - 0x350];// +0x350..+0x3B7 UNVERIFIED
};
typedef char nGuiDisconnectServerScreen_size_is_0x3B8[(sizeof(nGuiDisconnectServerScreen) == 0x3B8) ? 1 : -1];
typedef char nGuiDisconnectServerScreen_yes_is_0x314[(offsetof(nGuiDisconnectServerScreen, refYesButton) + offsetof(NRef<nGuiButton>, targetObject) == 0x314) ? 1 : -1];
typedef char nGuiDisconnectServerScreen_no_is_0x324[(offsetof(nGuiDisconnectServerScreen, refNoButton) + offsetof(NRef<nGuiButton>, targetObject) == 0x324) ? 1 : -1];

// ============================================================================
// Sub-group 3 (Account, Profile, Lobby, Server Browser & Leaderboards — 10 classes)
// All inherit nGuiFormLayout (0x2C8); sizes & vtables verified from RisingEagle.exe
// ============================================================================

// nGuiCreateNewAccountScreen (sizeof == 0x5F8, vt 0x009A5FE8)
class nGuiCreateNewAccountScreen : public nGuiFormLayout
{
public:
    nGuiCreateNewAccountScreen();                                               // 0x00766B90
    virtual ~nGuiCreateNewAccountScreen();

    virtual void OnKeyUp(int key);                                              // 0x00767A20
    virtual void OnShow();                                                      // 0x0076DA80
    virtual void OnFrame();                                                     // 0x0076D640
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x0076C0F0

public:
    char                m_pad2C8[0x398 - 0x2C8];// +0x2C8..+0x397 UNVERIFIED
    NRef<nGuiTextLabel> refHelpHeaderLabel;     // +0x398..+0x3A7 (target @ +0x3A4)
    NRef<nGuiTextView>  refHelpBodyView;        // +0x3A8..+0x3B7 (target @ +0x3B4)
    char                m_pad3B8[0x468 - 0x3B8];// +0x3B8..+0x467 UNVERIFIED
    NRef<nGuiWidget>    refAccountList;         // +0x468..+0x477 (target @ +0x474)
    NRef<nGuiTextEntry> refNicknameEntry;       // +0x478..+0x487 (target @ +0x484)
    NRef<nGuiTextEntry> refEmailEntry;          // +0x488..+0x497 (target @ +0x494)
    NRef<nGuiTextEntry> refPasswordEntry;       // +0x498..+0x4A7 (target @ +0x4A4)
    NRef<nGuiTextEntry> refConfirmPwdEntry;     // +0x4A8..+0x4B7 (target @ +0x4B4)
    NRef<nGuiTextEntry> refRetrieveEmailEntry;  // +0x4B8..+0x4C7 (target @ +0x4C4)
    NRef<nGuiTextEntry> refRetrievePwdEntry;    // +0x4C8..+0x4D7 (target @ +0x4D4)
    char                m_pad4D8[0x4E8 - 0x4D8];// +0x4D8..+0x4E7 UNVERIFIED
    NRef<nGuiButton>    refCreateButton;        // +0x4E8..+0x4F7 (target @ +0x4F4)
    NRef<nGuiButton>    refDeleteButton;        // +0x4F8..+0x507 (target @ +0x504)
    NRef<nGuiButton>    refRetrieveButton;      // +0x508..+0x517 (target @ +0x514)
    char                m_pad518[0x5DC - 0x518];// +0x518..+0x5DB UNVERIFIED
    int                 m_iMode;                // +0x5DC
    int                 m_iStateFlags;          // +0x5E0
    char                m_pad5E4[0x5F8 - 0x5E4];// +0x5E4..+0x5F7 UNVERIFIED
};
typedef char nGuiCreateNewAccountScreen_size_is_0x5F8[(sizeof(nGuiCreateNewAccountScreen) == 0x5F8) ? 1 : -1];
typedef char nGuiCreateNewAccountScreen_nick_is_0x484[(offsetof(nGuiCreateNewAccountScreen, refNicknameEntry) + offsetof(NRef<nGuiTextEntry>, targetObject) == 0x484) ? 1 : -1];
typedef char nGuiCreateNewAccountScreen_retp_is_0x4D4[(offsetof(nGuiCreateNewAccountScreen, refRetrievePwdEntry) + offsetof(NRef<nGuiTextEntry>, targetObject) == 0x4D4) ? 1 : -1];

// nGuiHistoryScreen (sizeof == 0x4F8, vt 0x009A3478)
class nGuiHistoryScreen : public nGuiFormLayout
{
public:
    nGuiHistoryScreen();                                                        // 0x007391A0
    virtual ~nGuiHistoryScreen();

    virtual void OnShow();                                                      // 0x0073B5A0

public:
    NRef<nGuiLabel>     refFrameBg;             // +0x2C8..+0x2D7 (target @ +0x2D4)
    NRef<nGuiTextLabel> refEnlistedSinceHeader; // +0x2D8..+0x2E7 (target @ +0x2E4)
    NRef<nGuiTextLabel> refTotalBattleTimeHdr;  // +0x2E8..+0x2F7 (target @ +0x2F4)
    NRef<nGuiTextLabel> refTotalBattleTimeBody; // +0x2F8..+0x307 (target @ +0x304)
    char                m_pad308[0x4F8 - 0x308];// +0x308..+0x4F7 UNVERIFIED stat labels
};
typedef char nGuiHistoryScreen_size_is_0x4F8[(sizeof(nGuiHistoryScreen) == 0x4F8) ? 1 : -1];
typedef char nGuiHistoryScreen_bg_is_0x2D4[(offsetof(nGuiHistoryScreen, refFrameBg) + offsetof(NRef<nGuiLabel>, targetObject) == 0x2D4) ? 1 : -1];

// nGuiInternetGameScreen (sizeof == 0x8C8, vt 0x009A2290)
class nGuiInternetGameScreen : public nGuiFormLayout
{
public:
    nGuiInternetGameScreen();                                                   // 0x0072C530
    virtual ~nGuiInternetGameScreen();

    virtual bool OnMouseMoved(const nGuiVec2& pos);                             // 0x00727290
    virtual void OnKeyUp(int key);                                              // 0x00727B70
    virtual void OnShow();                                                      // 0x0072E100
    virtual void OnFrame();                                                     // 0x00734750
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x00735FC0

public:
    char                m_pad2C8[0x378 - 0x2C8];// +0x2C8..+0x377 UNVERIFIED
    NRef<nGuiButton>    refRefreshButton;       // +0x378..+0x387 (target @ +0x384)
    NRef<nGuiButton>    refJoinButton;          // +0x388..+0x397 (target @ +0x394)
    char                m_pad398[0x3C8 - 0x398];// +0x398..+0x3C7 UNVERIFIED
    NRef<nGuiTextTable> refServerTable;         // +0x3C8..+0x3D7 (target @ +0x3D4)
    NRef<nGuiTextEntry> refFilterNameEntry;     // +0x3D8..+0x3E7 (target @ +0x3E4)
    NRef<nGuiTextEntry> refFilterIpEntry;       // +0x3E8..+0x3F7 (target @ +0x3F4)
    char                m_pad3F8[0x60C - 0x3F8];// +0x3F8..+0x60B UNVERIFIED header hover/filter refs
    bool                m_bPopulatingServers;   // +0x60C
    bool                m_bSortAscending;       // +0x60D
    char                m_pad60E[0x8C8 - 0x60E];// +0x60E..+0x8C7 UNVERIFIED
};
typedef char nGuiInternetGameScreen_size_is_0x8C8[(sizeof(nGuiInternetGameScreen) == 0x8C8) ? 1 : -1];
typedef char nGuiInternetGameScreen_tbl_is_0x3D4[(offsetof(nGuiInternetGameScreen, refServerTable) + offsetof(NRef<nGuiTextTable>, targetObject) == 0x3D4) ? 1 : -1];
typedef char nGuiInternetGameScreen_flt_is_0x3E4[(offsetof(nGuiInternetGameScreen, refFilterNameEntry) + offsetof(NRef<nGuiTextEntry>, targetObject) == 0x3E4) ? 1 : -1];

// nGuiLeaderBoardsScreen (sizeof == 0x5C0, vt 0x009A1FF8)
class nGuiLeaderBoardsScreen : public nGuiFormLayout
{
public:
    nGuiLeaderBoardsScreen();                                                   // 0x00723A90
    virtual ~nGuiLeaderBoardsScreen();

    virtual bool OnMouseMoved(const nGuiVec2& pos);                             // 0x0071DA60
    virtual void OnShow();                                                      // 0x0071FA70
    virtual void OnFrame();                                                     // 0x00723E70
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x007246E0

public:
    NRef<nGuiTextTable> refBoardTable;          // +0x2C8..+0x2D7 (target @ +0x2D4)
    NRef<nGuiTextLabel> refStatusLabel;         // +0x2D8..+0x2E7 (target @ +0x2E4)
    NRef<nGuiButton>    refHeader1Button;       // +0x2E8..+0x2F7 (target @ +0x2F4)
    char                m_pad2F8[0x590 - 0x2F8];// +0x2F8..+0x58F UNVERIFIED headers/state
    bool                m_bFlag590;             // +0x590 UNVERIFIED
    bool                m_bQueryPending;        // +0x591
    bool                m_bQueryTimedOut;       // +0x592
    char                m_pad593[0x5C0 - 0x593];// +0x593..+0x5BF UNVERIFIED
};
typedef char nGuiLeaderBoardsScreen_size_is_0x5C0[(sizeof(nGuiLeaderBoardsScreen) == 0x5C0) ? 1 : -1];
typedef char nGuiLeaderBoardsScreen_hdr_is_0x2F4[(offsetof(nGuiLeaderBoardsScreen, refHeader1Button) + offsetof(NRef<nGuiButton>, targetObject) == 0x2F4) ? 1 : -1];
typedef char nGuiLeaderBoardsScreen_q_is_0x591[(offsetof(nGuiLeaderBoardsScreen, m_bQueryPending) == 0x591) ? 1 : -1];

// nGuiMedalsScreen (sizeof == 0x718, vt 0x009A0AD0)
class nGuiMedalsScreen : public nGuiFormLayout
{
public:
    nGuiMedalsScreen();
    virtual ~nGuiMedalsScreen();

    virtual void OnShow();                                                      // 0x0071AF10
    virtual void OnFrame();                                                     // 0x0071A1A0

public:
    NRef<nGuiLabel>  refFrame1;                 // +0x2C8..+0x2D7 (target @ +0x2D4)
    NRef<nGuiWidget> refToolTipTarget;          // +0x2D8..+0x2E7 (target @ +0x2E4)
    char             m_pad2E8[0x62C - 0x2E8];   // +0x2E8..+0x62B UNVERIFIED AwardArray & MedalsArray
    int              m_iHoveredMedal;           // +0x62C
    int              m_iPad630;                 // +0x630 UNVERIFIED
    int              m_iMedalCount;             // +0x634
    char             m_pad638[0x718 - 0x638];   // +0x638..+0x717 UNVERIFIED
};
typedef char nGuiMedalsScreen_size_is_0x718[(sizeof(nGuiMedalsScreen) == 0x718) ? 1 : -1];
typedef char nGuiMedalsScreen_frm_is_0x2D4[(offsetof(nGuiMedalsScreen, refFrame1) + offsetof(NRef<nGuiLabel>, targetObject) == 0x2D4) ? 1 : -1];

// nGuiPersonalInfoScreen (sizeof == 0x520, vt 0x0099E418)
class nGuiPersonalInfoScreen : public nGuiFormLayout
{
public:
    nGuiPersonalInfoScreen();                                                   // 0x006E7890
    virtual ~nGuiPersonalInfoScreen();

    virtual void OnKeyUp(int key);                                              // 0x006E9300
    virtual void OnShow();                                                      // 0x006EB880
    virtual void OnFrame();                                                     // 0x006EA6F0
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x006E9720

public:
    char                m_pad2C8[0x378 - 0x2C8];// +0x2C8..+0x377 UNVERIFIED
    NRef<nGuiButton>    refUpdateButton;        // +0x378..+0x387 (target @ +0x384)
    char                m_pad388[0x458 - 0x388];// +0x388..+0x457 UNVERIFIED
    NRef<nGuiButton>    refAllowProfileButton;  // +0x458..+0x467 (target @ +0x464)
    NRef<nGuiTextEntry> refClanTagEntry;        // +0x468..+0x477 (target @ +0x474)
    NRef<nGuiButton>    refAllowEmailButton;    // +0x478..+0x487 (target @ +0x484)
    char                m_pad488[0x520 - 0x488];// +0x488..+0x51F UNVERIFIED
};
typedef char nGuiPersonalInfoScreen_size_is_0x520[(sizeof(nGuiPersonalInfoScreen) == 0x520) ? 1 : -1];
typedef char nGuiPersonalInfoScreen_upd_is_0x384[(offsetof(nGuiPersonalInfoScreen, refUpdateButton) + offsetof(NRef<nGuiButton>, targetObject) == 0x384) ? 1 : -1];
typedef char nGuiPersonalInfoScreen_clan_is_0x474[(offsetof(nGuiPersonalInfoScreen, refClanTagEntry) + offsetof(NRef<nGuiTextEntry>, targetObject) == 0x474) ? 1 : -1];

// nGuiPersonalProfileScreen (sizeof == 0x4B8, vt 0x0099E140)
class nGuiPersonalProfileScreen : public nGuiFormLayout
{
public:
    nGuiPersonalProfileScreen();
    virtual ~nGuiPersonalProfileScreen();

    virtual void OnKeyUp(int key);                                              // 0x006E3260
    virtual void OnShow();                                                      // 0x006E4630
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x006E4020

public:
    char             m_pad2C8[0x308 - 0x2C8];   // +0x2C8..+0x307 UNVERIFIED tab labels
    NRef<nGuiButton> refHistoryButton;          // +0x308..+0x317 (target @ +0x314)
    NRef<nGuiButton> refQualificationsButton;   // +0x318..+0x327 (target @ +0x324)
    NRef<nGuiButton> refPersonalInfoButton;     // +0x328..+0x337 (target @ +0x334)
    NRef<nGuiButton> refMedalsButton;           // +0x338..+0x347 (target @ +0x344)
    NRef<nGuiWidget> refPersonalInfoScreen;     // +0x348..+0x357 (target @ +0x354)
    char             m_pad358[0x388 - 0x358];   // +0x358..+0x387 UNVERIFIED subscreen refs
    int              m_iActiveTab;              // +0x388
    char             m_pad38C[0x4B8 - 0x38C];   // +0x38C..+0x4B7 UNVERIFIED
};
typedef char nGuiPersonalProfileScreen_size_is_0x4B8[(sizeof(nGuiPersonalProfileScreen) == 0x4B8) ? 1 : -1];
typedef char nGuiPersonalProfileScreen_info_is_0x354[(offsetof(nGuiPersonalProfileScreen, refPersonalInfoScreen) + offsetof(NRef<nGuiWidget>, targetObject) == 0x354) ? 1 : -1];
typedef char nGuiPersonalProfileScreen_tab_is_0x388[(offsetof(nGuiPersonalProfileScreen, m_iActiveTab) == 0x388) ? 1 : -1];

// nGuiPublicProfileScreen (sizeof == 0x640, vt 0x0099D170)
class nGuiPublicProfileScreen : public nGuiFormLayout
{
public:
    nGuiPublicProfileScreen();
    virtual ~nGuiPublicProfileScreen();

    virtual void OnShow();                                                      // 0x006DBC60
    virtual void OnFrame();                                                     // 0x006D6960
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x006DB7E0

public:
    char             m_pad2C8[0x308 - 0x2C8];   // +0x2C8..+0x307 UNVERIFIED
    NRef<nGuiLabel>  refProfileLabel;           // +0x308..+0x317 (target @ +0x314)
    NRef<nGuiButton> refMedalsTabButton;        // +0x318..+0x327 (target @ +0x324)
    char             m_pad328[0x5A8 - 0x328];   // +0x328..+0x5A7 UNVERIFIED stat labels
    NRef<nGuiButton> refCloseButton;            // +0x5A8..+0x5B7 (target @ +0x5B4)
    NRef<nGuiButton> refBackButton;             // +0x5B8..+0x5C7 (target @ +0x5C4)
    char             m_pad5C8[0x628 - 0x5C8];   // +0x5C8..+0x627 UNVERIFIED
    int              m_iSelectedProfileId;      // +0x628
    int              m_iViewMode;               // +0x62C
    char             m_pad630[0x640 - 0x630];   // +0x630..+0x63F UNVERIFIED
};
typedef char nGuiPublicProfileScreen_size_is_0x640[(sizeof(nGuiPublicProfileScreen) == 0x640) ? 1 : -1];
typedef char nGuiPublicProfileScreen_cls_is_0x5B4[(offsetof(nGuiPublicProfileScreen, refCloseButton) + offsetof(NRef<nGuiButton>, targetObject) == 0x5B4) ? 1 : -1];

// nGuiQualificationsScreen (sizeof == 0x4B0, vt 0x0099C718)
class nGuiQualificationsScreen : public nGuiFormLayout
{
public:
    nGuiQualificationsScreen();                                                 // 0x006CD2E0
    virtual ~nGuiQualificationsScreen();

    virtual void OnShow();                                                      // 0x006CDBE0
    virtual void OnFrame();                                                     // 0x006C9820
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x006CC8F0

    void         BuildSymbolDescriptions();                                     // 0x006D2160

public:
    char                m_pad2C8[0x3A8 - 0x2C8];// +0x2C8..+0x3A7 UNVERIFIED expertise pics
    NRef<nGuiLabel>     refDescriptionBgLabel;  // +0x3A8..+0x3B7 (target @ +0x3B4)
    char                m_pad3B8[0x3E8 - 0x3B8];// +0x3B8..+0x3E7 UNVERIFIED
    NRef<nGuiButton>    refCloseButton;         // +0x3E8..+0x3F7 (target @ +0x3F4)
    NArray<nGuiWidget*> m_arrSymbolDescLabels;  // +0x3F8..+0x40B (num @ +0x400, elems @ +0x408)
    char                m_pad40C[0x490 - 0x40C];// +0x40C..+0x48F UNVERIFIED
    int                 m_iSelectedSymbol;      // +0x490
    int                 m_iPad494;              // +0x494 UNVERIFIED
    int                 m_iSymbolCount;         // +0x498
    bool                m_abCategoryFlags[7];   // +0x49C..+0x4A2
    char                m_pad4A3[0x4B0 - 0x4A3];// +0x4A3..+0x4AF UNVERIFIED
};
typedef char nGuiQualificationsScreen_size_is_0x4B0[(sizeof(nGuiQualificationsScreen) == 0x4B0) ? 1 : -1];
typedef char nGuiQualificationsScreen_cls_is_0x3F4[(offsetof(nGuiQualificationsScreen, refCloseButton) + offsetof(NRef<nGuiButton>, targetObject) == 0x3F4) ? 1 : -1];
typedef char nGuiQualificationsScreen_sym_is_0x490[(offsetof(nGuiQualificationsScreen, m_iSelectedSymbol) == 0x490) ? 1 : -1];

// nGuiServerInfoScreen (sizeof == 0x680, vt 0x00998900)
class nGuiServerInfoScreen : public nGuiFormLayout
{
public:
    nGuiServerInfoScreen();                                                     // 0x00692DF0
    virtual ~nGuiServerInfoScreen();

    virtual void OnShow();                                                      // 0x0068D650
    virtual void OnFrame();                                                     // 0x0068BB40
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x0068D050

public:
    char             m_pad2C8[0x3E8 - 0x2C8];   // +0x2C8..+0x3E7 UNVERIFIED info labels
    NRef<nGuiButton> refJoinServerButton;       // +0x3E8..+0x3F7 (target @ +0x3F4)
    char             m_pad3F8[0x4D0 - 0x3F8];   // +0x3F8..+0x4CF UNVERIFIED
    int              m_iServerType;             // +0x4D0
    char             m_pad4D4[0x4E8 - 0x4D4];   // +0x4D4..+0x4E7 UNVERIFIED
    bool             m_bConnecting;             // +0x4E8
    char             m_pad4E9[0x530 - 0x4E9];   // +0x4E9..+0x52F UNVERIFIED
    int              m_iConnectState;           // +0x530
    int              m_iSelectedServerIdx;      // +0x534
    char             m_pad538[0x668 - 0x538];   // +0x538..+0x667 UNVERIFIED
    double           m_dConnectStartTime;       // +0x668..+0x66F
    char             m_pad670[0x680 - 0x670];   // +0x670..+0x67F UNVERIFIED
};
typedef char nGuiServerInfoScreen_size_is_0x680[(sizeof(nGuiServerInfoScreen) == 0x680) ? 1 : -1];
typedef char nGuiServerInfoScreen_join_is_0x3F4[(offsetof(nGuiServerInfoScreen, refJoinServerButton) + offsetof(NRef<nGuiButton>, targetObject) == 0x3F4) ? 1 : -1];
typedef char nGuiServerInfoScreen_type_is_0x4D0[(offsetof(nGuiServerInfoScreen, m_iServerType) == 0x4D0) ? 1 : -1];
typedef char nGuiServerInfoScreen_conn_is_0x4E8[(offsetof(nGuiServerInfoScreen, m_bConnecting) == 0x4E8) ? 1 : -1];

// Centralized shared screen/server helper externs (prevent cross-TU signature drift)
extern void nGuiServer_ShowPopupMsg_00707680_Helper(const char* msg);           // [?]
extern void nGuiScreen_LogDebug_00403970(const char* fmt, ...);                 // 0x00403970 [?]
extern double nTimeServer_GetTime_004059B0();                                   // 0x004059B0 [?]

#endif // GUI_SCREENS_H
