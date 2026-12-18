// gui_widgets.h - Reconstructed Batch 4A GUI widget & screen class hierarchy for Rising Eagle (2008).
// All class sizes verified directly from RisingEagle.exe AddModule (0x00402300..0x00403A00) & n_init:
//   nGuiWidget             : nRoot          (sizeof == 0x2B0, vtable 0x009AC8D0)
//   nGuiLabel              : nGuiWidget     (sizeof == 0x2C4 base; 0x2C8 standalone in n_new, vtable 0x009AC8D0)
//   nGuiFormLayout         : nGuiWidget     (sizeof == 0x2C8, vtable 0x009AC588)
//   nGuiWindow             : nGuiWidget     (sizeof == 0x348, vtable 0x009ABFE0)
//   nGuiClientWindow       : nGuiWindow     (sizeof == 0x3C8, vtable 0x00991DA8)
//   nGuiButton             : nGuiLabel      (sizeof == 0x2D8, vtable 0x00995178)
//   nGuiTextLabel          : nGuiLabel      (sizeof == 0x360, vtable 0x00995090)
//   nGuiComboBox           : nGuiFormLayout (sizeof == 0x338, vtable 0x009A9410)
//   nGuiSlider             : nGuiFormLayout (sizeof == 0x358, vtable 0x00996BE0)
//   nGuiServerConfigScreen : nGuiFormLayout (sizeof == 0x8F8, vtable 0x00998BA0)
//   nGuiHostScreen         : nGuiFormLayout (sizeof == 0x330, vtable 0x009A3240)
//   nGuiLoginScreen        : nGuiWindow     (sizeof == 0x818, vtable 0x00990CB8) [alias: nGuiMainMenuScreen]
#ifndef GUI_WIDGETS_H
#define GUI_WIDGETS_H

#include <stddef.h>
#include <stdint.h>
#include "nguiserver.h"

// ============================================================================
// nGuiWidget (sizeof == 0x2B0, inherits nRoot 0x50)
// ============================================================================
class nGuiWidget : public nRoot
{
public:
    nGuiWidget();                                                               // 0x007DE6B0
    virtual ~nGuiWidget();                                                      // 0x007DE9D0

    virtual bool Render();                                                      // 0x007DEB30 (vt[6])
    virtual bool OnMouseMoved(const nGuiVec2& pos);                             // 0x007DDD70 (vt[8])
    virtual bool OnButtonDown(const nGuiVec2& pos);                             // 0x007DFB20 (vt[9])
    virtual bool OnButtonUp(const nGuiVec2& pos);                               // 0x007DEC00 (vt[10])
    virtual bool OnRButtonDown(const nGuiVec2& pos);                            // 0x007DEC90 (vt[11])
    virtual bool OnRButtonUp(const nGuiVec2& pos);                              // 0x007DED90 (vt[12])
    virtual void OnDoubleClick(const nGuiVec2& pos);                            // 0x007DEE80 (vt[13])
    virtual bool OnChar(unsigned char c);                                       // 0x007DEF80 (vt[14])
    virtual bool OnKeyDown(int key);                                            // 0x007DF070 (vt[15])
    virtual void OnKeyUp(int key);                                              // 0x007DF120 (vt[16])
    virtual void OnShow();                                                      // 0x007DF580 (vt[19])
    virtual void OnHide();                                                      // 0x007DDE50 (vt[20])
    virtual void OnFrame();                                                     // 0x007DF6F0 (vt[21])
    virtual void OnAction();                                                    // 0x007DF940 (vt[22])
    virtual void OnRectChange(const nGuiRect& newRect);                         // 0x007DDF80 (vt[25])
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x0051B620 (vt[26])
    virtual bool Inside(const nGuiVec2& pos) const;                             // 0x007DDC70 (vt[29])

    void            Show();
    void            Hide();
    bool            IsShown() const { return isShown; }
    void            SetEnabled(bool b) { enabled = b; }
    bool            IsEnabled() const { return enabled; }
    void            SetRect(const nGuiRect& r);
    const nGuiRect& GetRect() const { return rect; }
    void            LoadBrushTexture(const char* texPath, unsigned int* outW, unsigned int* outH); // 0x007DFCC0

public:
    nGuiRect         rect;                      // +0x050..+0x05F
    nGuiRect         screenSpaceRect;           // +0x060..+0x06F
    char             m_pad070[0x090 - 0x070];   // +0x070..+0x08F UNVERIFIED
    NStr             m_strCommand;              // +0x090..+0x0A3
    NStr             m_strShowCommand;          // +0x0A4..+0x0B7
    NStr             m_strHideCommand;          // +0x0B8..+0x0CB
    NStr             m_strToolTip;              // +0x0CC..+0x0DF
    char             m_pad0E0[0x100 - 0x0E0];   // +0x0E0..+0x0FF UNVERIFIED
    int              m_iBorderColor;            // +0x100
    bool             isShown;                   // +0x104
    bool             enabled;                   // +0x105
    bool             m_bFlag106;                // +0x106 UNVERIFIED
    bool             hasFocus;                  // +0x107
    char             m_pad108[0x180 - 0x108];   // +0x108..+0x17F UNVERIFIED
    nGuiVec2         minSize;                   // +0x180..+0x187
    nGuiVec2         maxSize;                   // +0x188..+0x18F
    bool             blinking;                  // +0x190
    char             m_pad191[0x1A8 - 0x191];   // +0x191..+0x1A7 UNVERIFIED
    bool             border;                    // +0x1A8
    char             m_pad1A9[3];               // +0x1A9..+0x1AB
    nGuiBrush        defaultBrush;              // +0x1AC..+0x1D3
    nGuiBrush        pressedBrush;              // +0x1D4..+0x1FB
    nGuiBrush        highlightBrush;            // +0x1FC..+0x223
    nGuiBrush        disabledBrush;             // +0x224..+0x24B
    nGuiBrush        extraBrush;                // +0x24C..+0x273
    NRef<nGuiWidget> m_refAux0;                 // +0x274..+0x283
    NRef<nGuiWidget> m_refAux1;                 // +0x284..+0x293
    int              m_iSkinTag;                // +0x294
    char             m_pad298[0x2A0 - 0x298];   // +0x298..+0x29F UNVERIFIED
    float            m_vRefSize[2];             // +0x2A0..+0x2A7
    char             m_pad2A8[0x2B0 - 0x2A8];   // +0x2A8..+0x2AF UNVERIFIED
};
typedef char nGuiWidget_size_is_0x2B0[(sizeof(nGuiWidget) == 0x2B0) ? 1 : -1];
typedef char nGuiWidget_rect_is_0x050[(offsetof(nGuiWidget, rect) == 0x050) ? 1 : -1];
typedef char nGuiWidget_shown_is_0x104[(offsetof(nGuiWidget, isShown) == 0x104) ? 1 : -1];
typedef char nGuiWidget_defBrush_is_0x1AC[(offsetof(nGuiWidget, defaultBrush) == 0x1AC) ? 1 : -1];
typedef char nGuiWidget_skinTag_is_0x294[(offsetof(nGuiWidget, m_iSkinTag) == 0x294) ? 1 : -1];

// ============================================================================
// nGuiLabel (sizeof == 0x2C4 subobject, inherits nGuiWidget 0x2B0)
// ============================================================================
class nGuiLabel : public nGuiWidget
{
public:
    nGuiLabel();
    virtual ~nGuiLabel();

    virtual bool Render();                                                      // 0x007D8170 [?]

public:
    bool  mouseOver;                            // +0x2B0
    bool  pressed;                              // +0x2B1
    bool  m_bClickGateA;                        // +0x2B2
    bool  m_bClickGateB;                        // +0x2B3
    float color[4];                             // +0x2B4..+0x2C3
};
typedef char nGuiLabel_size_is_0x2C4[(sizeof(nGuiLabel) == 0x2C4) ? 1 : -1];
typedef char nGuiLabel_color_is_0x2B4[(offsetof(nGuiLabel, color) == 0x2B4) ? 1 : -1];

// ============================================================================
// nGuiFormLayout (sizeof == 0x2C8, inherits nGuiWidget 0x2B0)
// ============================================================================
struct sGuiLayoutRule
{
    int              attachType;                // +0x00 (0=Form, 1=Widget, 2=Pos)
    int              edge;                      // +0x04 (1=Top, 2=Bottom, 3=Left, 4=Right)
    float            offset;                    // +0x08
    NRef<nGuiWidget> refWidget;                 // +0x0C..+0x1B
    NRef<nGuiWidget> refOther;                  // +0x1C..+0x2B
};

class nGuiFormLayout : public nGuiWidget
{
public:
    nGuiFormLayout();
    virtual ~nGuiFormLayout();                                                  // 0x007D9210

    virtual void OnRectChange(const nGuiRect& newRect);                         // 0x007D91E0

    static void  ClampRectToMinMax(nGuiWidget* widget, int edge, nGuiRect* r);  // 0x007D8320
    void         UpdateLayout(const nGuiRect& newRect);                         // 0x007D8570
    int          AttachForm(nGuiWidget* widget, int edge, float offset);        // 0x007D9570
    int          AttachWidget(nGuiWidget* widget, int edge, nGuiWidget* other, float offset); // 0x007D9670
    int          AttachPos(nGuiWidget* widget, int edge, float pos);            // 0x007D9790

public:
    NArray<sGuiLayoutRule> m_arrRules;          // +0x2B0..+0x2C3 (numElements @ +0x2B8)
    int                    m_iLayoutFlags;      // +0x2C4 UNVERIFIED
};
typedef char nGuiFormLayout_size_is_0x2C8[(sizeof(nGuiFormLayout) == 0x2C8) ? 1 : -1];
typedef char nGuiFormLayout_rules_is_0x2B0[(offsetof(nGuiFormLayout, m_arrRules) == 0x2B0) ? 1 : -1];

// ============================================================================
// nGuiWindow (sizeof == 0x348, inherits nGuiWidget 0x2B0)
// ============================================================================
class nGuiWindow : public nGuiWidget
{
public:
    nGuiWindow();                                                               // 0x007D32A0
    virtual ~nGuiWindow();                                                      // 0x007D33E0

    virtual bool Render();                                                      // 0x007D3D20 (vt[6])
    virtual bool OnMouseMoved(const nGuiVec2& pos);                             // 0x007D3690 (vt[8])
    virtual void SetFocusWindow(nGuiWindow* window);                            // 0x007D3480

    static void* s_windowClass;                                                 // 0x00A6F420 ("nguiwindow")

public:
    NStr   m_strAltBrush;                       // +0x2B0..+0x2C3
    bool   m_bModal;                            // +0x2C4
    bool   m_bDismissed;                        // +0x2C5
    bool   m_bMovable;                          // +0x2C6
    bool   m_bResizable;                        // +0x2C7
    bool   m_bCloseable;                        // +0x2C8
    bool   m_bFadePending;                      // +0x2C9
    char   m_pad2CA[6];                         // +0x2CA..+0x2CF
    double m_dFadeInTime;                       // +0x2D0..+0x2D7
    double m_dFadeOutTime;                      // +0x2D8..+0x2DF
    double m_dOpenedTime;                       // +0x2E0..+0x2E7
    double m_dFadeStartTime;                    // +0x2E8..+0x2EF
    float  m_vModColor[4];                      // +0x2F0..+0x2FF
    NStr   m_strWindowId;                       // +0x300..+0x313
    int    m_iWindowMode;                       // +0x314
    int    m_iField318;                         // +0x318
    int    m_iField31C;                         // +0x31C
    char   m_pad320[0x348 - 0x320];             // +0x320..+0x347 UNVERIFIED
};
typedef char nGuiWindow_size_is_0x348[(sizeof(nGuiWindow) == 0x348) ? 1 : -1];
typedef char nGuiWindow_fade_is_0x2C9[(offsetof(nGuiWindow, m_bFadePending) == 0x2C9) ? 1 : -1];
typedef char nGuiWindow_color_is_0x2F0[(offsetof(nGuiWindow, m_vModColor) == 0x2F0) ? 1 : -1];

// ============================================================================
// nGuiClientWindow (sizeof == 0x3C8, inherits nGuiWindow 0x348)
// ============================================================================
class nGuiClientWindow : public nGuiWindow
{
public:
    nGuiClientWindow();                                                         // 0x00607B40 [?]
    virtual ~nGuiClientWindow();                                                // 0x00607CA0

    virtual void OnShow();                                                      // 0x006084F0
    virtual void OnHide();                                                      // 0x006081D0
    virtual void OnRectChange(const nGuiRect& newRect);                         // 0x00607A20
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x00607AC0

    void UpdateLayout(const nGuiRect& newRect);

public:
    NStr                 m_strTitle;            // +0x348..+0x35B UNVERIFIED
    int                  m_iClientFlags;        // +0x35C UNVERIFIED
    NRef<nGuiWidget>     refCloseButton;        // +0x360..+0x36F (target @ +0x36C)
    NRef<nGuiWidget>     refSizeButton;         // +0x370..+0x37F (target @ +0x37C)
    NRef<nGuiWidget>     refTitleBar;           // +0x380..+0x38F (target @ +0x38C)
    NRef<nGuiFormLayout> refFormLayout;         // +0x390..+0x39F (target @ +0x39C)
    char                 m_pad3A0[0x3C8 - 0x3A0]; // +0x3A0..+0x3C7 UNVERIFIED
};
typedef char nGuiClientWindow_size_is_0x3C8[(sizeof(nGuiClientWindow) == 0x3C8) ? 1 : -1];
typedef char nGuiClientWindow_close_is_0x36C[(offsetof(nGuiClientWindow, refCloseButton) + offsetof(NRef<nGuiWidget>, targetObject) == 0x36C) ? 1 : -1];
typedef char nGuiClientWindow_form_is_0x39C[(offsetof(nGuiClientWindow, refFormLayout) + offsetof(NRef<nGuiFormLayout>, targetObject) == 0x39C) ? 1 : -1];

// ============================================================================
// nGuiButton (sizeof == 0x2D8, inherits nGuiLabel 0x2C4)
// ============================================================================
class nGuiButton : public nGuiLabel
{
public:
    nGuiButton();
    virtual ~nGuiButton();                                                      // 0x0065EBC0

    virtual bool Render();                                                      // 0x0065E7E0 (vt[6])
    virtual bool OnButtonDown(const nGuiVec2& pos);                             // 0x0065EA90 (vt[9])
    virtual bool OnButtonUp(const nGuiVec2& pos);                               // 0x0065EB10 (vt[10])
    virtual void OnFrame();                                                     // 0x0065E9E0 (vt[21])

public:
    NRef<nGuiWidget> m_refClickTarget;          // +0x2C4..+0x2D3 (param_1[0xB1..0xB4] in ~nGuiButton 0x0065EBC0)
    int              m_iButtonFlags;            // +0x2D4..+0x2D7 UNVERIFIED
};
typedef char nGuiButton_size_is_0x2D8[(sizeof(nGuiButton) == 0x2D8) ? 1 : -1];
typedef char nGuiButton_ref_is_0x2C4[(offsetof(nGuiButton, m_refClickTarget) == 0x2C4) ? 1 : -1];

// ============================================================================
// nGuiTextLabel (sizeof == 0x360, inherits nGuiLabel 0x2C4)
// ============================================================================
class nGuiTextLabel : public nGuiLabel
{
public:
    nGuiTextLabel();
    virtual ~nGuiTextLabel();                                                   // 0x0065E0E0

    virtual bool Render();                                                      // 0x0065E610 (vt[6])

    void        SetText(const char* text);                                      // 0x0065DED0
    void        SetWideText(const unsigned short* text);                        // 0x0065DF40
    const char* GetText() const { return m_strText.Get(); }
    void        RenderText(bool useClip);                                       // 0x0065E2E0 [?]

public:
    int              m_iAlignment;              // +0x2C4..+0x2C7 UNVERIFIED
    NStr             m_strFont;                 // +0x2C8..+0x2DB (param_1[0xB2] in 0x0065E0E0)
    NRef<nRoot>      m_refFont;                 // +0x2DC..+0x2EB (param_1[0xB7..0xBA], target @ +0x2E8)
    NStr             m_strWideOrAlt;            // +0x2EC..+0x2FF (param_1[0xBB], set in 0x0065DF40)
    NStr             m_strText;                 // +0x300..+0x313 (param_1[0xC0], set in 0x0065DED0)
    char             m_pad314[0x360 - 0x314];   // +0x314..+0x35F UNVERIFIED
};
typedef char nGuiTextLabel_size_is_0x360[(sizeof(nGuiTextLabel) == 0x360) ? 1 : -1];
typedef char nGuiTextLabel_font_is_0x2C8[(offsetof(nGuiTextLabel, m_strFont) == 0x2C8) ? 1 : -1];
typedef char nGuiTextLabel_wide_is_0x2EC[(offsetof(nGuiTextLabel, m_strWideOrAlt) == 0x2EC) ? 1 : -1];
typedef char nGuiTextLabel_text_is_0x300[(offsetof(nGuiTextLabel, m_strText) == 0x300) ? 1 : -1];

// ============================================================================
// nGuiComboBox (sizeof == 0x338, inherits nGuiFormLayout 0x2C8)
// ============================================================================
class nGuiComboBox : public nGuiFormLayout
{
public:
    nGuiComboBox();
    virtual ~nGuiComboBox();                                                    // 0x0079D720

    virtual bool Render();                                                      // 0x0079D390 (vt[6])
    virtual void OnShow();                                                      // 0x0079D8B0 (vt[19])
    virtual void OnFrame();                                                     // 0x0079ED10 (vt[21])
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x0079EF30 (vt[26])

    const char*  GetSelectedText();                                             // 0x0079CE00
    void         OpenDropDown();                                                // 0x0079E100
    void         CloseDropDown();                                               // 0x0079E540
    void         UpdateScale();                                                 // 0x0079CA40 [?]

public:
    NRef<nGuiTextLabel> refTextLabel;           // +0x2C8..+0x2D7 (param_1[0xB2..0xB5], target @ +0x2D4)
    NRef<nGuiButton>    refButton;              // +0x2D8..+0x2E7 (param_1[0xB6..0xB9], target @ +0x2E4)
    NRef<nGuiWidget>    refListBox;             // +0x2E8..+0x2F7 (param_1[0xBA..0xBD], target @ +0x2F4)
    bool                m_bNeedsInit;           // +0x2F8 (checked in OnShow 0x0079D8B0)
    char                m_pad2F9[0x308 - 0x2F9];// +0x2F9..+0x307 UNVERIFIED
    float               m_vLastDisplaySize[2];  // +0x308..+0x30F (checked in Render 0x0079D390)
    NStr                m_strSelected;          // +0x310..+0x323 (param_1[0xC4])
    NArray<NStr>        m_arrItems;             // +0x324..+0x337 (param_1[0xC9..0xCD])
};
typedef char nGuiComboBox_size_is_0x338[(sizeof(nGuiComboBox) == 0x338) ? 1 : -1];
typedef char nGuiComboBox_list_is_0x2F4[(offsetof(nGuiComboBox, refListBox) + offsetof(NRef<nGuiWidget>, targetObject) == 0x2F4) ? 1 : -1];
typedef char nGuiComboBox_disp_is_0x308[(offsetof(nGuiComboBox, m_vLastDisplaySize) == 0x308) ? 1 : -1];
typedef char nGuiComboBox_items_is_0x324[(offsetof(nGuiComboBox, m_arrItems) == 0x324) ? 1 : -1];

// ============================================================================
// nGuiSlider (sizeof == 0x358, inherits nGuiFormLayout 0x2C8)
// ============================================================================
class nGuiSlider : public nGuiFormLayout
{
public:
    nGuiSlider();
    virtual ~nGuiSlider();                                                      // 0x0067A7D0

    virtual bool OnMouseMoved(const nGuiVec2& pos);                             // 0x0067AE60 (vt[8])
    virtual bool OnButtonDown(const nGuiVec2& pos);                             // 0x0067AB00 (vt[9])
    virtual bool OnButtonUp(const nGuiVec2& pos);                               // 0x0067AE90 (vt[10])
    virtual void OnShow();                                                      // 0x0067AF90 (vt[19])
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x0067AF20 (vt[26])

    void         HandleDrag(const nGuiVec2& mousePos);                          // 0x0067AB40
    void         EndDrag();                                                     // 0x0067ACD0
    void         UpdateKnobLayout();                                            // 0x0067A8C0 [?]

public:
    char             m_pad2C8[0x2F0 - 0x2C8];   // +0x2C8..+0x2EF UNVERIFIED
    float            m_fMinVal;                 // +0x2F0
    float            m_fMaxVal;                 // +0x2F4
    float            m_fRange;                  // +0x2F8
    float            m_fValue;                  // +0x2FC
    float            m_fField300;               // +0x300 UNVERIFIED
    float            m_fDragStartVal;           // +0x304
    char             m_pad308[0x318 - 0x308];   // +0x308..+0x317 UNVERIFIED
    NRef<nGuiButton> refKnob;                   // +0x318..+0x327 (target @ +0x324)
    char             m_pad328[0x330 - 0x328];   // +0x328..+0x32F UNVERIFIED
    float            m_fDragStartX;             // +0x330
    float            m_fDragStartY;             // +0x334
    float            m_fTrackMin;               // +0x338
    float            m_fTrackY0;                // +0x33C
    float            m_fTrackMax;               // +0x340
    char             m_pad344[0x354 - 0x344];   // +0x344..+0x353 UNVERIFIED
    bool             dragging;                  // +0x354
    bool             m_bKnobPressed;            // +0x355
    char             m_pad356[2];               // +0x356..+0x357
};
typedef char nGuiSlider_size_is_0x358[(sizeof(nGuiSlider) == 0x358) ? 1 : -1];
typedef char nGuiSlider_val_is_0x2FC[(offsetof(nGuiSlider, m_fValue) == 0x2FC) ? 1 : -1];
typedef char nGuiSlider_knob_is_0x324[(offsetof(nGuiSlider, refKnob) + offsetof(NRef<nGuiButton>, targetObject) == 0x324) ? 1 : -1];
typedef char nGuiSlider_drag_is_0x354[(offsetof(nGuiSlider, dragging) == 0x354) ? 1 : -1];

// ============================================================================
// nGuiServerConfigScreen (sizeof == 0x8F8, inherits nGuiFormLayout 0x2C8)
// ============================================================================
class nGuiServerConfigScreen : public nGuiFormLayout
{
public:
    nGuiServerConfigScreen();
    virtual ~nGuiServerConfigScreen();                                          // 0x0069CCE0

    virtual void OnShow();                                                      // 0x0069E700 (vt[19])
    virtual void OnFrame();                                                     // 0x006A7FF0 (vt[21])
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x006AC3B0 (vt[26])

    void         ShowScreen(bool bShow);                                        // 0x006A9760

public:
    char             m_pad2C8[0x3A8 - 0x2C8];   // +0x2C8..+0x3A7 UNVERIFIED child widget refs
    NRef<nGuiButton> refLaunchServerButton;     // +0x3A8..+0x3B7 (target @ +0x3B4, verified in 0x006A9760)
    char             m_pad3B8[0x7F8 - 0x3B8];   // +0x3B8..+0x7F7 UNVERIFIED child widget refs
    NRef<nGuiWidget> refMainPanel;              // +0x7F8..+0x807 (target @ +0x804, verified in 0x006A9760)
    char             m_pad808[0x8EC - 0x808];   // +0x808..+0x8EB UNVERIFIED
    bool             m_bTriggerLaunch;          // +0x8EC (verified in 0x006A9760 & 0x006AC3B0)
    char             m_pad8ED[3];               // +0x8ED..+0x8EF
    int              m_iLaunchCountdown;        // +0x8F0 (2 -> 1 -> 0 -> -1, verified in 0x006A7FF0 & 0x006AC3B0)
    int              m_iRefreshCountdown;       // +0x8F4 (2 -> 1 -> 0, verified in 0x006A7FF0)
};
typedef char nGuiServerConfigScreen_size_is_0x8F8[(sizeof(nGuiServerConfigScreen) == 0x8F8) ? 1 : -1];
typedef char nGuiServerConfigScreen_launch_is_0x8EC[(offsetof(nGuiServerConfigScreen, m_bTriggerLaunch) == 0x8EC) ? 1 : -1];
typedef char nGuiServerConfigScreen_cnt_is_0x8F0[(offsetof(nGuiServerConfigScreen, m_iLaunchCountdown) == 0x8F0) ? 1 : -1];
typedef char nGuiServerConfigScreen_ref_is_0x8F4[(offsetof(nGuiServerConfigScreen, m_iRefreshCountdown) == 0x8F4) ? 1 : -1];

// ============================================================================
// nGuiHostScreen (sizeof == 0x330, inherits nGuiFormLayout 0x2C8, vtable 0x009A3240)
// ============================================================================
class nGuiHostScreen : public nGuiFormLayout
{
public:
    nGuiHostScreen();
    virtual ~nGuiHostScreen();                                                  // 0x007378D0

    virtual void OnKeyUp(int key);                                              // 0x00737DF0 (vt[16])
    virtual void OnShow();                                                      // 0x007387F0 (vt[19])
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x00738590 (vt[26])

    void         ShowHostTab(bool bShow);                                       // 0x00737AB0

public:
    NRef<nGuiLabel>              refServerConfigTab;    // +0x2C8..+0x2D7 (target @ +0x2D4, "HostScreenServerConfigTab")
    NRef<nGuiWidget>             refAuxTab;             // +0x2D8..+0x2E7 UNVERIFIED
    NRef<nGuiWidget>             refServerConfigBtn;    // +0x2E8..+0x2F7 (target @ +0x2F4)
    NRef<nGuiWidget>             refSecondTabBtn;       // +0x2F8..+0x307 (target @ +0x304)
    int                          m_iActiveTab;          // +0x308 (0=ServerConfig, 1=SecondTab)
    NRef<nGuiServerConfigScreen> refServerConfigScreen; // +0x30C..+0x31B (target @ +0x318)
    NRef<nGuiWidget>             refSecondSubScreen;    // +0x31C..+0x32B (target @ +0x328)
    bool                         m_bInputEnabled;       // +0x32C (toggled by events 0x29/0x2A)
    char                         m_pad32D[3];           // +0x32D..+0x32F
};
typedef char nGuiHostScreen_size_is_0x330[(sizeof(nGuiHostScreen) == 0x330) ? 1 : -1];
typedef char nGuiHostScreen_cfg_is_0x318[(offsetof(nGuiHostScreen, refServerConfigScreen) + offsetof(NRef<nGuiServerConfigScreen>, targetObject) == 0x318) ? 1 : -1];
typedef char nGuiHostScreen_inp_is_0x32C[(offsetof(nGuiHostScreen, m_bInputEnabled) == 0x32C) ? 1 : -1];

// ============================================================================
// nGuiLoginScreen / nGuiMainMenuScreen (sizeof == 0x818, inherits nGuiWindow 0x348, vtable 0x00990CB8)
// ============================================================================
class nGuiLoginScreen : public nGuiWindow
{
public:
    nGuiLoginScreen();
    virtual ~nGuiLoginScreen();                                                 // 0x005FD040

    virtual bool OnButtonDown(const nGuiVec2& pos);                             // 0x005F6120 (vt[9])
    virtual bool OnButtonUp(const nGuiVec2& pos);                               // 0x005F8A20 (vt[10])
    virtual void OnKeyUp(int key);                                              // 0x005F2640 (vt[16])
    virtual void OnShow();                                                      // 0x00601920 (vt[19])
    virtual void OnFrame();                                                     // 0x005FFC10 (vt[21])
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x005FE1D0 (vt[26])

    void         ShowLoginContent();                                            // 0x005FA930
    void         PopulateAccountList();                                         // 0x005F8110

public:
    char                 m_pad348[0x694 - 0x348];   // +0x348..+0x693 UNVERIFIED widget refs
    NRef<nGuiHostScreen> refHostTab;                // +0x694..+0x6A3 (target @ +0x6A0, verified in 0x005FD040/0x005FFC10)
    char                 m_pad6A4[0x6F4 - 0x6A4];   // +0x6A4..+0x6F3 UNVERIFIED
    NRef<nGuiWidget>     refLoadWindow;             // +0x6F4..+0x703 (target @ +0x700, verified in 0x005FA930)
    char                 m_pad704[0x717 - 0x704];   // +0x704..+0x716 UNVERIFIED
    bool                 m_bOpenHostGameTab;        // +0x717 (verified in 0x005FFC10 & 0x005FE1D0)
    char                 m_pad718[3];               // +0x718..+0x71A UNVERIFIED
    bool                 m_bTimerActive;            // +0x71B (verified in 0x005FFC10)
    char                 m_pad71C;                  // +0x71C UNVERIFIED
    bool                 m_bIsLoggedIn;             // +0x71D (verified in 0x005FA930 & 0x005FFC10)
    char                 m_pad71E[0x730 - 0x71E];   // +0x71E..+0x72F UNVERIFIED
    int                  m_iSelectedTab;            // +0x730 (1/3/4=Host/5, verified in 0x005FFC10)
    char                 m_pad734[0x7A8 - 0x734];   // +0x734..+0x7A7 UNVERIFIED
    bool                 m_bSplashFinished;         // +0x7A8 (verified in 0x005FFC10 & 0x005FE1D0)
    char                 m_pad7A9[0x818 - 0x7A9];   // +0x7A9..+0x817 UNVERIFIED
};
typedef nGuiLoginScreen nGuiMainMenuScreen;

// Verified compile-time layout assertions for nGuiMainMenuScreen (nGuiLoginScreen)
typedef char nGuiMainMenuScreen_size_is_0x818[(sizeof(nGuiMainMenuScreen) == 0x818) ? 1 : -1];
typedef char nGuiMainMenuScreen_shown_is_0x104[(offsetof(nGuiMainMenuScreen, isShown) == 0x104) ? 1 : -1];
typedef char nGuiMainMenuScreen_host_is_0x694[(offsetof(nGuiMainMenuScreen, refHostTab) == 0x694) ? 1 : -1];
typedef char nGuiMainMenuScreen_hostTgt_is_0x6A0[(offsetof(nGuiMainMenuScreen, refHostTab) + offsetof(NRef<nGuiHostScreen>, targetObject) == 0x6A0) ? 1 : -1];
typedef char nGuiMainMenuScreen_openHost_is_0x717[(offsetof(nGuiMainMenuScreen, m_bOpenHostGameTab) == 0x717) ? 1 : -1];
typedef char nGuiMainMenuScreen_loggedIn_is_0x71D[(offsetof(nGuiMainMenuScreen, m_bIsLoggedIn) == 0x71D) ? 1 : -1];
typedef char nGuiMainMenuScreen_tab_is_0x730[(offsetof(nGuiMainMenuScreen, m_iSelectedTab) == 0x730) ? 1 : -1];
typedef char nGuiMainMenuScreen_splash_is_0x7A8[(offsetof(nGuiMainMenuScreen, m_bSplashFinished) == 0x7A8) ? 1 : -1];

#endif // GUI_WIDGETS_H
