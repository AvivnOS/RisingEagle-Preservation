// gui_widgets_extra.h - Reconstructed Batch 4B Sub-group 1 GUI resource & widget classes.
// All class sizes & base classes verified directly from RisingEagle.exe AddModule / n_init / n_new:
//   nGuiResource           (standalone, refTexture @ +0x68..+0x77, uvRect @ +0x28)
//   nGuiSkin               : nRoot            (sizeof == 0x198, vtable 0x009ACA40)
//   nGuiCanvas             : nGuiWidget       (sizeof == 0x310, vtable 0x009AC810)
//   nGuiDragBox            : nGuiWidget       (sizeof == 0x2D8, vtable 0x009AC6F0)
//   nGuiLoadWindow         : nGuiFormLayout   (sizeof == 0x328, vtable 0x009A1898)
//   nGuiMessageBox         : nGuiClientWindow (sizeof == 0x460, vtable 0x0098F418)
//   nGuiMessageBox2        : nGuiWindow       (sizeof == 0x3C8, vtable 0x00990988)
//   nGuiMultiLineTextEntry : nGuiWidget       (sizeof == 0x370, vtable 0x009AC3A0)
//   nGuiProgressBar        : nGuiFormLayout   (sizeof == 0x2E8, vtable 0x0099DFC8)
//   nGuiSelectionBox       : nGuiFormLayout   (sizeof == 0x3B0, vtable 0x0099C138)
//   nGuiSlider2            : nGuiWidget       (sizeof == 0x340, vtable 0x009AC118)
//   nGuiTextEntry          : nGuiTextLabel    (sizeof == 0x410, vtable 0x00990748)
//   nGuiTextTable          : nGuiFormLayout   (sizeof == 0x410, vtable 0x009966D8)
//   nGuiTextView           : nGuiFormLayout   (sizeof == 0x3E8, vtable 0x009964E8)
#ifndef GUI_WIDGETS_EXTRA_H
#define GUI_WIDGETS_EXTRA_H

#include <stddef.h>
#include <stdint.h>
#include "gui_widgets.h"

// ============================================================================
// nGuiResource (nguiresource.cc: 0x007E2B90 Unload, 0x007E2C00 Load, 0x007E2E70 GetRelSize)
// ============================================================================
class nGuiResource
{
public:
    nGuiResource();
    ~nGuiResource();

    bool     IsValid() const;                                                   // 0x005AA0B0
    bool     Load();                                                            // 0x007E2C00
    void     Unload();                                                          // 0x007E2B90
    nGuiVec2 GetRelSize();                                                      // 0x007E2E70

public:
    NStr        name;                           // +0x00..+0x13
    NStr        texName;                        // +0x14..+0x27
    nGuiRect    uvRect;                         // +0x28..+0x37 (pixel rect in texture)
    float       color[4];                       // +0x38..+0x47 UNVERIFIED
    nGuiRect    relRect;                        // +0x48..+0x57 UNVERIFIED
    char        m_pad58[0x68 - 0x58];           // +0x58..+0x67 UNVERIFIED
    NRef<nRoot> refTexture;                     // +0x68..+0x77 (targetObject @ +0x74)
};
typedef char nGuiResource_tex_is_0x14[(offsetof(nGuiResource, texName) == 0x14) ? 1 : -1];
typedef char nGuiResource_uv_is_0x28[(offsetof(nGuiResource, uvRect) == 0x28) ? 1 : -1];
typedef char nGuiResource_refTex_is_0x74[(offsetof(nGuiResource, refTexture) + offsetof(NRef<nRoot>, targetObject) == 0x74) ? 1 : -1];

// ============================================================================
// nGuiSkin (sizeof == 0x198, inherits nRoot 0x50, vtable 0x009ACA40)
// ============================================================================
class nGuiSkin : public nRoot
{
public:
    nGuiSkin();                                                                 // 0x007E1C20
    virtual ~nGuiSkin();

    nGuiResource* FindBrush(const char* brushName);                             // 0x007E0120
    nGuiResource* FindResource(const char* resourceName);                       // 0x007E02B0
    void          AddBrush(const char* brushName, const char* texName,
                           const nGuiVec2& uvPos, const nGuiVec2& uvSize,
                           const float color[4]);                               // 0x007E1F90
    void          SetTexturePrefix(const char* prefix);                         // 0x007E2310

public:
    NArray<nGuiResource*> m_arrBrushes;         // +0x050..+0x063 (num @ +0x58, elems @ +0x60)
    char                  m_pad64[0x78 - 0x64]; // +0x064..+0x077 UNVERIFIED
    NStr                  m_strTexturePrefix;   // +0x078..+0x08B
    char                  m_pad8C[0x198 - 0x8C];// +0x08C..+0x197 UNVERIFIED
};
typedef char nGuiSkin_size_is_0x198[(sizeof(nGuiSkin) == 0x198) ? 1 : -1];
typedef char nGuiSkin_brushes_is_0x50[(offsetof(nGuiSkin, m_arrBrushes) == 0x50) ? 1 : -1];
typedef char nGuiSkin_prefix_is_0x78[(offsetof(nGuiSkin, m_strTexturePrefix) == 0x78) ? 1 : -1];

// ============================================================================
// nGuiCanvas (sizeof == 0x310, inherits nGuiWidget 0x2B0, vtable 0x009AC810)
// ============================================================================
class nGuiCanvas : public nGuiWidget
{
public:
    nGuiCanvas();
    virtual ~nGuiCanvas();

    virtual bool Render();                                                      // 0x007DD4A0
    virtual void OnHide();                                                      // 0x007DC890
    virtual void OnRectChange(const nGuiRect& newRect);                         // 0x007DC8A0

    void         EndCurve();                                                    // 0x007DC830
    void         UpdateCurves();                                                // 0x007DCD20

public:
    NArray<float> m_arrCurveVerts;              // +0x2B0..+0x2C3 (num @ +0x2B8, elems @ +0x2C0)
    char          m_pad2C4[0x2CC - 0x2C4];      // +0x2C4..+0x2CB UNVERIFIED
    void*         m_pTextFont;                  // +0x2CC UNVERIFIED
    char          m_pad2D0[0x2EC - 0x2D0];      // +0x2D0..+0x2EB UNVERIFIED
    bool          inCurve;                      // +0x2EC
    bool          m_bDirty;                     // +0x2ED
    char          m_pad2EE[2];                  // +0x2EE..+0x2EF
    int           activeCurveID;                // +0x2F0
    char          m_pad2F4[0x310 - 0x2F4];      // +0x2F4..+0x30F UNVERIFIED
};
typedef char nGuiCanvas_size_is_0x310[(sizeof(nGuiCanvas) == 0x310) ? 1 : -1];
typedef char nGuiCanvas_inCurve_is_0x2EC[(offsetof(nGuiCanvas, inCurve) == 0x2EC) ? 1 : -1];
typedef char nGuiCanvas_dirty_is_0x2ED[(offsetof(nGuiCanvas, m_bDirty) == 0x2ED) ? 1 : -1];
typedef char nGuiCanvas_curveId_is_0x2F0[(offsetof(nGuiCanvas, activeCurveID) == 0x2F0) ? 1 : -1];

// ============================================================================
// nGuiDragBox (sizeof == 0x2D8, inherits nGuiWidget 0x2B0, vtable 0x009AC6F0)
// ============================================================================
class nGuiDragBox : public nGuiWidget
{
public:
    nGuiDragBox();                                                              // 0x007DC5B0
    virtual ~nGuiDragBox();

    virtual bool Render();                                                      // 0x007DC2B0
    virtual bool OnMouseMoved(const nGuiVec2& pos);                             // 0x007DC6D0
    virtual bool OnButtonDown(const nGuiVec2& pos);                             // 0x007DC270
    virtual bool OnButtonUp(const nGuiVec2& pos);                               // 0x007DC790
    virtual bool OnRButtonDown(const nGuiVec2& pos);                            // 0x007DC650
    virtual void OnShow();                                                      // 0x007DC1F0
    virtual void OnHide();                                                      // 0x007DC230

    void         UpdateDragBox(const nGuiVec2& mousePos);                       // 0x007DC3B0

public:
    float    m_fDragThreshold;                  // +0x2B0 (0.029296875f == 0x3CF00000)
    bool     dragging;                          // +0x2B4
    bool     dragBoxValid;                      // +0x2B5
    bool     dragStartedSent;                   // +0x2B6
    char     m_pad2B7;                          // +0x2B7
    nGuiVec2 dragStartPos;                      // +0x2B8..+0x2BF
    nGuiRect dragRect;                          // +0x2C0..+0x2CF
    nGuiVec2 dragEndPos;                        // +0x2D0..+0x2D7
};
typedef char nGuiDragBox_size_is_0x2D8[(sizeof(nGuiDragBox) == 0x2D8) ? 1 : -1];
typedef char nGuiDragBox_drag_is_0x2B4[(offsetof(nGuiDragBox, dragging) == 0x2B4) ? 1 : -1];
typedef char nGuiDragBox_rect_is_0x2C0[(offsetof(nGuiDragBox, dragRect) == 0x2C0) ? 1 : -1];

// ============================================================================
// nGuiLoadWindow (sizeof == 0x328, inherits nGuiFormLayout 0x2C8, vtable 0x009A1898)
// ============================================================================
class nGuiLoadWindow : public nGuiFormLayout
{
public:
    nGuiLoadWindow();                                                           // 0x0071BFC0
    virtual ~nGuiLoadWindow();

    virtual void OnShow();                                                      // 0x0071D4C0

    void         PickFactionLoadScreen(const char* levelPath);                  // 0x0071C130
    void         ScanLoadScreens();                                             // 0x0071C8D0

public:
    NRef<nGuiLabel>  refBackGround;             // +0x2C8..+0x2D7 (target @ +0x2D4)
    NRef<nGuiLabel>  refPicture;                // +0x2D8..+0x2E7 (target @ +0x2E4)
    NRef<nGuiWidget> refLoadScreen;             // +0x2E8..+0x2F7 (target @ +0x2F4)
    char             m_pad2F8[0x304 - 0x2F8];   // +0x2F8..+0x303 UNVERIFIED
    int              m_iUsmcCount;              // +0x304
    int              m_iEfnCount;               // +0x308
    int              m_iIdfCount;               // +0x30C
    int              m_iPlaCount;               // +0x310
    char             m_pad314[0x328 - 0x314];   // +0x314..+0x327 UNVERIFIED
};
typedef char nGuiLoadWindow_size_is_0x328[(sizeof(nGuiLoadWindow) == 0x328) ? 1 : -1];
typedef char nGuiLoadWindow_bg_is_0x2D4[(offsetof(nGuiLoadWindow, refBackGround) + offsetof(NRef<nGuiLabel>, targetObject) == 0x2D4) ? 1 : -1];
typedef char nGuiLoadWindow_pic_is_0x2E4[(offsetof(nGuiLoadWindow, refPicture) + offsetof(NRef<nGuiLabel>, targetObject) == 0x2E4) ? 1 : -1];

// ============================================================================
// nGuiMessageBox (sizeof == 0x460, inherits nGuiClientWindow 0x3C8, vtable 0x0098F418)
// ============================================================================
class nGuiMessageBox : public nGuiClientWindow
{
public:
    nGuiMessageBox();
    virtual ~nGuiMessageBox();                                                  // 0x005CF340

    virtual void OnShow();                                                      // 0x005CF7C0
    virtual void OnHide();                                                      // 0x005CF500
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x005CF6B0
    virtual void OnOk();                                                        // vt[40] (0xA0)
    virtual void OnCancel();                                                    // vt[41] (0xA4)

public:
    NRef<nGuiTextLabel> refTextLabel;           // +0x3C8..+0x3D7 (target @ +0x3D4)
    NRef<nGuiButton>    refOkButton;            // +0x3D8..+0x3E7 (target @ +0x3E4)
    NRef<nGuiButton>    refCancelButton;        // +0x3E8..+0x3F7 (target @ +0x3F4)
    NRef<nGuiButton>    refIconButton;          // +0x3F8..+0x407 (target @ +0x404)
    NStr                m_strMessage;           // +0x408..+0x41B
    NStr                m_strOkText;            // +0x41C..+0x42F
    NStr                m_strCancelText;        // +0x430..+0x443
    NStr                m_strIconBrush;         // +0x444..+0x457
    int                 m_iBoxType;             // +0x458 UNVERIFIED
    int                 m_iPad45C;              // +0x45C UNVERIFIED
};
typedef char nGuiMessageBox_size_is_0x460[(sizeof(nGuiMessageBox) == 0x460) ? 1 : -1];
typedef char nGuiMessageBox_txt_is_0x3D4[(offsetof(nGuiMessageBox, refTextLabel) + offsetof(NRef<nGuiTextLabel>, targetObject) == 0x3D4) ? 1 : -1];
typedef char nGuiMessageBox_ok_is_0x3E4[(offsetof(nGuiMessageBox, refOkButton) + offsetof(NRef<nGuiButton>, targetObject) == 0x3E4) ? 1 : -1];
typedef char nGuiMessageBox_cancel_is_0x3F4[(offsetof(nGuiMessageBox, refCancelButton) + offsetof(NRef<nGuiButton>, targetObject) == 0x3F4) ? 1 : -1];

// ============================================================================
// nGuiMessageBox2 (sizeof == 0x3C8, inherits nGuiWindow 0x348, vtable 0x00990988)
// ============================================================================
class nGuiMessageBox2 : public nGuiWindow
{
public:
    nGuiMessageBox2();
    virtual ~nGuiMessageBox2();

    virtual bool OnButtonDown(const nGuiVec2& pos);                             // 0x005F11E0
    virtual bool OnButtonUp(const nGuiVec2& pos);                               // 0x005F1230
    virtual void OnShow();                                                      // 0x005F1520
    virtual void OnHide();                                                      // 0x005F1280
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x005F1480

public:
    char             m_pad348[0x35C - 0x348];   // +0x348..+0x35B UNVERIFIED
    NRef<nGuiLabel>  backGround;                // +0x35C..+0x36B (target @ +0x368)
    NRef<nGuiWidget> ShownText;                 // +0x36C..+0x37B (target @ +0x378)
    NRef<nGuiButton> OkButton;                  // +0x37C..+0x38B (target @ +0x388)
    NStr             m_strShownText;            // +0x38C..+0x39F UNVERIFIED
    char             m_pad3A0[0x3C8 - 0x3A0];   // +0x3A0..+0x3C7 UNVERIFIED
};
typedef char nGuiMessageBox2_size_is_0x3C8[(sizeof(nGuiMessageBox2) == 0x3C8) ? 1 : -1];
typedef char nGuiMessageBox2_bg_is_0x368[(offsetof(nGuiMessageBox2, backGround) + offsetof(NRef<nGuiLabel>, targetObject) == 0x368) ? 1 : -1];
typedef char nGuiMessageBox2_ok_is_0x388[(offsetof(nGuiMessageBox2, OkButton) + offsetof(NRef<nGuiButton>, targetObject) == 0x388) ? 1 : -1];

// ============================================================================
// nGuiSlider2 (sizeof == 0x340, inherits nGuiWidget 0x2B0, vtable 0x009AC118)
// ============================================================================
class nGuiSlider2 : public nGuiWidget
{
public:
    nGuiSlider2();
    virtual ~nGuiSlider2();                                                     // 0x007D40A0

    virtual bool Render();                                                      // 0x007D3E70
    virtual bool OnMouseMoved(const nGuiVec2& pos);                             // 0x007D4F10
    virtual void OnShow();                                                      // 0x007D46F0
    virtual void OnHide();                                                      // 0x007D51B0
    virtual void OnFrame();                                                     // 0x007D4D30
    virtual void OnRectChange(const nGuiRect& newRect);                         // 0x007D4D00
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x007D4F40

    void         UpdateKnobRect();                                              // 0x007D41E0
    void         EndDrag();                                                     // 0x007D44D0
    void         HandleDrag(const nGuiVec2& pos);                               // 0x007D4530

public:
    char             m_pad2B0[0x2C8 - 0x2B0];   // +0x2B0..+0x2C7 UNVERIFIED
    float            overallSize;               // +0x2C8
    float            visibleRangeStart;         // +0x2CC
    float            visibleRangeSize;          // +0x2D0
    bool             m_bLayoutDirty;            // +0x2D4
    char             m_pad2D5[3];               // +0x2D5..+0x2D7
    double           m_dRepeatTime;             // +0x2D8..+0x2DF
    bool             m_bNegPressed;             // +0x2E0
    bool             m_bPosPressed;             // +0x2E1
    char             m_pad2E2[2];               // +0x2E2..+0x2E3
    NRef<nGuiButton> refNegButton;              // +0x2E4..+0x2F3 (target @ +0x2F0)
    NRef<nGuiButton> refPosButton;              // +0x2F4..+0x303 (target @ +0x300)
    NRef<nGuiButton> refKnob;                   // +0x304..+0x313 (target @ +0x310)
    nGuiRect         m_knobRect;                // +0x314..+0x323
    bool             dragging;                  // +0x324
    bool             horizontal;                // +0x325
    char             m_pad326[2];               // +0x326..+0x327
    nGuiVec2         dragStartMousePos;         // +0x328..+0x32F
    float            dragStartRangePos;         // +0x330
    char             m_pad334[0x340 - 0x334];   // +0x334..+0x33F UNVERIFIED
};
typedef char nGuiSlider2_size_is_0x340[(sizeof(nGuiSlider2) == 0x340) ? 1 : -1];
typedef char nGuiSlider2_start_is_0x2CC[(offsetof(nGuiSlider2, visibleRangeStart) == 0x2CC) ? 1 : -1];
typedef char nGuiSlider2_neg_is_0x2F0[(offsetof(nGuiSlider2, refNegButton) + offsetof(NRef<nGuiButton>, targetObject) == 0x2F0) ? 1 : -1];
typedef char nGuiSlider2_knob_is_0x310[(offsetof(nGuiSlider2, refKnob) + offsetof(NRef<nGuiButton>, targetObject) == 0x310) ? 1 : -1];
typedef char nGuiSlider2_drag_is_0x324[(offsetof(nGuiSlider2, dragging) == 0x324) ? 1 : -1];

// ============================================================================
// nGuiMultiLineTextEntry (sizeof == 0x370, inherits nGuiWidget 0x2B0, vtable 0x009AC3A0)
// ============================================================================
class nGuiMultiLineTextEntry : public nGuiWidget
{
public:
    nGuiMultiLineTextEntry();
    virtual ~nGuiMultiLineTextEntry();                                          // 0x007D58C0

    virtual bool Render();                                                      // 0x007D59F0
    virtual bool OnButtonUp(const nGuiVec2& pos);                               // 0x007D5370
    virtual void OnKeyUp(int key);                                              // 0x007D7370
    virtual void OnShow();                                                      // 0x007D6750
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x007D56F0

public:
    NStr              m_strFont;                // +0x2B0..+0x2C3
    char              m_pad2C4[0x2D8 - 0x2C4];  // +0x2C4..+0x2D7 UNVERIFIED
    int               m_iScrollLine;            // +0x2D8
    int               m_iCursorLine;            // +0x2DC
    bool              m_bActive;                // +0x2E0
    bool              m_bEditable;              // +0x2E1
    char              m_pad2E2[0x2FC - 0x2E2];  // +0x2E2..+0x2FB UNVERIFIED
    NRef<nRoot>       m_refFont;                // +0x2FC..+0x30B (target @ +0x308)
    NRef<nGuiSlider2> refMultiSlider;           // +0x30C..+0x31B (target @ +0x318)
    char              m_pad31C[0x370 - 0x31C];  // +0x31C..+0x36F UNVERIFIED
};
typedef char nGuiMultiLineTextEntry_size_is_0x370[(sizeof(nGuiMultiLineTextEntry) == 0x370) ? 1 : -1];
typedef char nGuiMultiLineTextEntry_scroll_is_0x2D8[(offsetof(nGuiMultiLineTextEntry, m_iScrollLine) == 0x2D8) ? 1 : -1];
typedef char nGuiMultiLineTextEntry_slider_is_0x318[(offsetof(nGuiMultiLineTextEntry, refMultiSlider) + offsetof(NRef<nGuiSlider2>, targetObject) == 0x318) ? 1 : -1];

// ============================================================================
// nGuiProgressBar (sizeof == 0x2E8, inherits nGuiFormLayout 0x2C8, vtable 0x0099DFC8)
// ============================================================================
class nGuiProgressBar : public nGuiFormLayout
{
public:
    nGuiProgressBar();                                                          // 0x006E2B60
    virtual ~nGuiProgressBar();

    virtual void OnShow();                                                      // 0x006E2CA0

public:
    NRef<nGuiLabel> refBarBackground;           // +0x2C8..+0x2D7 (target @ +0x2D4)
    NRef<nGuiLabel> refBarProgress;             // +0x2D8..+0x2E7 (target @ +0x2E4)
};
typedef char nGuiProgressBar_size_is_0x2E8[(sizeof(nGuiProgressBar) == 0x2E8) ? 1 : -1];
typedef char nGuiProgressBar_bg_is_0x2D4[(offsetof(nGuiProgressBar, refBarBackground) + offsetof(NRef<nGuiLabel>, targetObject) == 0x2D4) ? 1 : -1];
typedef char nGuiProgressBar_prog_is_0x2E4[(offsetof(nGuiProgressBar, refBarProgress) + offsetof(NRef<nGuiLabel>, targetObject) == 0x2E4) ? 1 : -1];

// ============================================================================
// nGuiSelectionBox (sizeof == 0x3B0, inherits nGuiFormLayout 0x2C8, vtable 0x0099C138)
// ============================================================================
class nGuiSelectionBox : public nGuiFormLayout
{
public:
    nGuiSelectionBox();
    virtual ~nGuiSelectionBox();                                                // 0x006C84F0

    virtual bool OnButtonDown(const nGuiVec2& pos);                             // 0x006C7E30
    virtual bool OnButtonUp(const nGuiVec2& pos);                               // 0x006C7F10
    virtual void OnShow();                                                      // 0x006C7D00
    virtual void OnFrame();                                                     // 0x006C82C0
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x006C7FF0

public:
    NRef<nGuiLabel>           refBackground;    // +0x2C8..+0x2D7 (target @ +0x2D4)
    char                      m_pad2D8[0x2F0 - 0x2D8]; // +0x2D8..+0x2EF UNVERIFIED
    NArray<NRef<nGuiWidget> > m_arrItemButtons; // +0x2F0..+0x303 (num @ +0x2F8, elems @ +0x300)
    char                      m_pad304[0x370 - 0x304]; // +0x304..+0x36F UNVERIFIED
    int                       m_iTopIndex;      // +0x370
    int                       m_iPad374;        // +0x374 UNVERIFIED
    int                       m_iSelectedIndex; // +0x378
    int                       m_iPad37C;        // +0x37C UNVERIFIED
    NRef<nGuiSlider2>         refSlider;        // +0x380..+0x38F (target @ +0x38C)
    int                       m_iPad390;        // +0x390 UNVERIFIED
    bool                      m_bNeedsUpdate;   // +0x394
    bool                      m_bSelectionChanged; // +0x395
    char                      m_pad396[0x3B0 - 0x396]; // +0x396..+0x3AF UNVERIFIED
};
typedef char nGuiSelectionBox_size_is_0x3B0[(sizeof(nGuiSelectionBox) == 0x3B0) ? 1 : -1];
typedef char nGuiSelectionBox_items_is_0x2F0[(offsetof(nGuiSelectionBox, m_arrItemButtons) == 0x2F0) ? 1 : -1];
typedef char nGuiSelectionBox_slider_is_0x38C[(offsetof(nGuiSelectionBox, refSlider) + offsetof(NRef<nGuiSlider2>, targetObject) == 0x38C) ? 1 : -1];
typedef char nGuiSelectionBox_upd_is_0x394[(offsetof(nGuiSelectionBox, m_bNeedsUpdate) == 0x394) ? 1 : -1];

// ============================================================================
// nGuiTextEntry (sizeof == 0x410, inherits nGuiTextLabel 0x360, vtable 0x00990748)
// ============================================================================
class nGuiTextEntry : public nGuiTextLabel
{
public:
    nGuiTextEntry();
    virtual ~nGuiTextEntry();                                                   // 0x005EFB00

    virtual bool Render();                                                      // 0x005F0070
    virtual bool OnMouseMoved(const nGuiVec2& pos);                             // 0x005EEB70
    virtual bool OnButtonDown(const nGuiVec2& pos);                             // 0x005EF490
    virtual void OnKeyUp(int key);                                              // 0x005EF5D0
    virtual void OnHide();                                                      // 0x005EF5A0

    void         SetContent(const char* content);                               // 0x005EEAE0
    void         SyncFromLineEditor();                                          // 0x005EEAA0
    void         HandleEditKey(int key);                                        // 0x005EEBB0

public:
    char  m_pad360[0x374 - 0x360];              // +0x360..+0x373 UNVERIFIED
    bool  m_bMouseOverEntry;                    // +0x374
    bool  m_bEditing;                           // +0x375
    bool  m_bFlag376;                           // +0x376 UNVERIFIED
    bool  m_bPasswordMode;                      // +0x377
    int   m_iPad378;                            // +0x378 UNVERIFIED
    void* lineEditor;                           // +0x37C (nEditLine*)
    int   m_iMaxLength;                         // +0x380
    int   m_iCursorPos;                         // +0x384
    char  m_pad388[0x410 - 0x388];              // +0x388..+0x40F UNVERIFIED
};
typedef char nGuiTextEntry_size_is_0x410[(sizeof(nGuiTextEntry) == 0x410) ? 1 : -1];
typedef char nGuiTextEntry_edit_is_0x375[(offsetof(nGuiTextEntry, m_bEditing) == 0x375) ? 1 : -1];
typedef char nGuiTextEntry_line_is_0x37C[(offsetof(nGuiTextEntry, lineEditor) == 0x37C) ? 1 : -1];

// ============================================================================
// nGuiTextTable (sizeof == 0x410, inherits nGuiFormLayout 0x2C8, vtable 0x009966D8)
// ============================================================================
class nGuiTextTable : public nGuiFormLayout
{
public:
    nGuiTextTable();
    virtual ~nGuiTextTable();

    virtual bool Render();                                                      // 0x00675480
    virtual void OnShow();                                                      // 0x006734A0
    virtual void OnHide();                                                      // 0x00673BB0
    virtual void OnFrame();                                                     // 0x006766F0
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x00672C60

    void         CreateSlider();                                                // 0x00673020
    void         RebuildRows();                                                 // 0x006743B0
    void         PopulateCellLabels();                                          // 0x00676280

public:
    char                 m_pad2C8[0x2FC - 0x2C8]; // +0x2C8..+0x2FB UNVERIFIED
    NRef<nGuiSlider2>    refTableSlider;        // +0x2FC..+0x30B (target @ +0x308)
    char                 m_pad30C[0x334 - 0x30C]; // +0x30C..+0x333 UNVERIFIED
    NArray<nGuiWidget*>  m_arrLabels;           // +0x334..+0x347
    char                 m_pad348[0x350 - 0x348]; // +0x348..+0x34F UNVERIFIED
    NArray<nGuiWidget*>  m_arrLineButtons;      // +0x350..+0x363
    char                 m_pad364[0x370 - 0x364]; // +0x364..+0x36F UNVERIFIED
    bool                 m_bSortDirty;          // +0x370
    char                 m_pad371[0x3DC - 0x371]; // +0x371..+0x3DB UNVERIFIED
    bool                 m_bRebuildRows;        // +0x3DC
    bool                 m_bRowsBuilt;          // +0x3DD
    char                 m_pad3DE[0x410 - 0x3DE]; // +0x3DE..+0x40F UNVERIFIED
};
typedef char nGuiTextTable_size_is_0x410[(sizeof(nGuiTextTable) == 0x410) ? 1 : -1];
typedef char nGuiTextTable_slider_is_0x308[(offsetof(nGuiTextTable, refTableSlider) + offsetof(NRef<nGuiSlider2>, targetObject) == 0x308) ? 1 : -1];
typedef char nGuiTextTable_rebuild_is_0x3DC[(offsetof(nGuiTextTable, m_bRebuildRows) == 0x3DC) ? 1 : -1];

// ============================================================================
// nGuiTextView (sizeof == 0x3E8, inherits nGuiFormLayout 0x2C8, vtable 0x009964E8)
// ============================================================================
class nGuiTextView : public nGuiFormLayout
{
public:
    nGuiTextView();
    virtual ~nGuiTextView();

    virtual bool Render();                                                      // 0x006702A0
    virtual bool OnButtonDown(const nGuiVec2& pos);                             // 0x0066CF80
    virtual bool OnButtonUp(const nGuiVec2& pos);                               // 0x0066CCA0
    virtual void OnShow();                                                      // 0x0066E8B0
    virtual void OnHide();                                                      // 0x0066CF00
    virtual void OnFrame();                                                     // 0x0066EC10
    virtual void OnRectChange(const nGuiRect& newRect);                         // 0x0066EA10
    virtual void OnEvent(const nGuiEvent& ev);                                  // 0x0066D160

    void         ScrollDown(int numLines);                                      // 0x0066EAF0

public:
    NRef<nRoot>       m_refFont;                // +0x2C8..+0x2D7 (target @ +0x2D4)
    NRef<nGuiSlider2> refSlider;                // +0x2D8..+0x2E7 (target @ +0x2E4)
    nGuiWidget*       m_pCaptureWidget;         // +0x2E8
    NStr              m_strFont;                // +0x2EC..+0x2FF
    char              m_pad300[0x340 - 0x300];  // +0x300..+0x33F UNVERIFIED
    bool              m_bSelectionEnabled;      // +0x340
    char              m_pad341[3];              // +0x341..+0x343
    int               m_iTopLine;               // +0x344
    char              m_pad348[0x39C - 0x348];  // +0x348..+0x39B UNVERIFIED
    float             m_fSliderWidth;           // +0x39C
    bool              m_bFlag3A0;               // +0x3A0 UNVERIFIED
    bool              m_bFontDirty;             // +0x3A1
    char              m_pad3A2[0x3E8 - 0x3A2];  // +0x3A2..+0x3E7 UNVERIFIED
};
typedef char nGuiTextView_size_is_0x3E8[(sizeof(nGuiTextView) == 0x3E8) ? 1 : -1];
typedef char nGuiTextView_slider_is_0x2E4[(offsetof(nGuiTextView, refSlider) + offsetof(NRef<nGuiSlider2>, targetObject) == 0x2E4) ? 1 : -1];
typedef char nGuiTextView_top_is_0x344[(offsetof(nGuiTextView, m_iTopLine) == 0x344) ? 1 : -1];
typedef char nGuiTextView_sw_is_0x39C[(offsetof(nGuiTextView, m_fSliderWidth) == 0x39C) ? 1 : -1];

// Script command registration entry (nguiformlayout_cmds.cc)
void n_initcmds_nguiformlayout(void* clazz);                                    // 0x007E6D10 [?]

#endif // GUI_WIDGETS_EXTRA_H
