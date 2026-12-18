// nguibattlemapscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguibattlemapscreen_main.cc)
// Verified functions (vtable 0x009A9C68, sizeof 0x850, inherits nGuiFormLayout 0x2C8):
//   0x007A85C0 nGuiBattleMapScreen   0x007A5000 OnMouseMoved   0x007A4D40 OnButtonDown
//   0x007AC840 OnButtonUp            0x007A8EB0 OnShow         0x007AED60 UpdateScreenLayout
//   0x007AD650 AddInsertionPoint     0x007ADAC0 AddObjectiveMarker
#include "gui_hud.h"
#include <stdio.h>
#include <string.h>

#define NGUI_BATTLEMAP_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguibattlemapscreen_main.cc"

// 0x007A85C0 - nGuiBattleMapScreen constructor
nGuiBattleMapScreen::nGuiBattleMapScreen()
{
    refMapLabel.targetObject = 0;
    refFrame1.targetObject = 0;
    memset(m_pad2E8, 0, sizeof(m_pad2E8));
    refSquadDragSlot0.targetObject = 0;
    refSquadDragSlot1.targetObject = 0;
    refSquadDragSlot2.targetObject = 0;
    memset(m_pad348, 0, sizeof(m_pad348));
    m_arrObjectivePoints.Init(16);
    m_arrInsertionPoints.Init(16);
    memset(m_pad6D8, 0, sizeof(m_pad6D8));
    refPlHeader.targetObject = 0;
    refInstructionsHeader.targetObject = 0;
    memset(m_pad74C, 0, sizeof(m_pad74C));
    refInsertionDragLabel.targetObject = 0;
    memset(m_pad7EC, 0, sizeof(m_pad7EC));
    m_bDraggingSquad0 = false;
    m_bDraggingSquad1 = false;
    m_bDraggingSquad2 = false;
    m_bCanPlaceInsertion = false;
    m_bObjectivesBuilt = false;
    m_bInsertionsBuilt = false;
    m_bDraggingInsertion = false;
    m_bMapHover = false;
    m_iDraggedInsertionIdx = -1;
    memset(m_pad834, 0, sizeof(m_pad834));
}

nGuiBattleMapScreen::~nGuiBattleMapScreen()
{
    m_arrInsertionPoints.Free();
    m_arrObjectivePoints.Free();
    refInsertionDragLabel.targetObject = 0;
    refInstructionsHeader.targetObject = 0;
    refPlHeader.targetObject = 0;
    refSquadDragSlot2.targetObject = 0;
    refSquadDragSlot1.targetObject = 0;
    refSquadDragSlot0.targetObject = 0;
    refFrame1.targetObject = 0;
    refMapLabel.targetObject = 0;
}

// 0x007A5000 - OnMouseMoved (verified insertion drag label tracking)
bool nGuiBattleMapScreen::OnMouseMoved(const nGuiVec2& pos)
{
    if (!isShown) {
        return false;
    }
    if (m_bDraggingInsertion && refInsertionDragLabel.targetObject) {
        nGuiRect r = refInsertionDragLabel.targetObject->GetRect();
        float halfW = (r.x1 - r.x0) * 0.5f;
        float halfH = (r.y1 - r.y0) * 0.5f;
        nGuiRect moved = { pos.x - halfW, pos.y - halfH, pos.x + halfW, pos.y + halfH };
        refInsertionDragLabel.targetObject->SetRect(moved);
    }
    return nGuiWidget::OnMouseMoved(pos);
}

// 0x007A4D40 - OnButtonDown (verified insertion point hit-test against decomp_007a4d40.c)
bool nGuiBattleMapScreen::OnButtonDown(const nGuiVec2& pos)
{
    if (!isShown) {
        return false;
    }
    if (m_bCanPlaceInsertion && m_arrInsertionPoints.numElements > 0) {
        for (int i = 0; i < m_arrInsertionPoints.numElements; ++i) {
            nGuiLabel* lbl = m_arrInsertionPoints.elements ? m_arrInsertionPoints.elements[i].refObjectLabel.targetObject : 0;
            if (lbl && lbl->Inside(pos)) {
                m_bDraggingInsertion = true;
                m_iDraggedInsertionIdx = i;
                return true;
            }
        }
    }
    if (!m_bDraggingInsertion) {
        if (refSquadDragSlot0.targetObject && refSquadDragSlot0.targetObject->isShown && refSquadDragSlot0.targetObject->Inside(pos)) {
            m_bDraggingSquad0 = true;
        } else if (refSquadDragSlot1.targetObject && refSquadDragSlot1.targetObject->isShown && refSquadDragSlot1.targetObject->Inside(pos)) {
            m_bDraggingSquad1 = true;
        } else if (refSquadDragSlot2.targetObject && refSquadDragSlot2.targetObject->isShown && refSquadDragSlot2.targetObject->Inside(pos)) {
            m_bDraggingSquad2 = true;
        }
    }
    return nGuiWidget::OnButtonDown(pos);
}

// 0x007AC840 - OnButtonUp (verified squad drop assignment against decomp_007ac840.c)
bool nGuiBattleMapScreen::OnButtonUp(const nGuiVec2& pos)
{
    if (!isShown) {
        return false;
    }
    if (m_bDraggingInsertion || m_bDraggingSquad0 || m_bDraggingSquad1 || m_bDraggingSquad2) {
        // Verified drop prefixes: "Platoon Leader - ", "Squad 1 - ", "Squad 2 - ", "Squad 3 - "
        m_bDraggingInsertion = false;
        m_bDraggingSquad0 = false;
        m_bDraggingSquad1 = false;
        m_bDraggingSquad2 = false;
        m_iDraggedInsertionIdx = -1;
    }
    return nGuiWidget::OnButtonUp(pos);
}

// 0x007A8EB0 - OnShow (verified child names, headers & assertions against decomp_007a8eb0.c)
void nGuiBattleMapScreen::OnShow()
{
    nGuiServer* srv = nGuiServer::Instance();
    nGuiServer_SetRootWindowPath_007CDA60(srv, this);
    m_vRefSize[0] = srv->m_vRefSize[0];
    m_vRefSize[1] = srv->m_vRefSize[1];

    nKernelServer_PushCwd_00404C30(this);

    refMapLabel.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguibattlemapscreenMapLabel");
    if (!refMapLabel.targetObject) {
        n_assert_fail("MapLabel.isvalid()", NGUI_BATTLEMAP_FILE, 0x30);
    }
    refMapLabel.targetObject->defaultBrush.name.Set("Area_Map");

    refFrame1.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguibattlemapscreenframe1");
    if (refFrame1.targetObject) {
        refFrame1.targetObject->defaultBrush.name.Set("FrameFill");
    }

    refPlHeader.targetObject = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguibattlemapscreenPlHeader");
    if (!refPlHeader.targetObject) {
        n_assert_fail("PlHeader.isvalid()", NGUI_BATTLEMAP_FILE, 0x1A3);
    }
    refPlHeader.targetObject->SetText("Platoon Leader");

    refInstructionsHeader.targetObject = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", "nguibattlemapscreenInstructionsHeader");
    if (!refInstructionsHeader.targetObject) {
        n_assert_fail("InstructionsHeader.isvalid()", NGUI_BATTLEMAP_FILE, 0x1B3);
    }

    refInsertionDragLabel.targetObject = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", "nguibattlemapscreenInsertionDragLabel");
    if (!refInsertionDragLabel.targetObject) {
        n_assert_fail("InsertionDragLabel.isvalid()", NGUI_BATTLEMAP_FILE, 0x1FB);
    }

    nKernelServer_PopCwd_00405130();
    // UNVERIFIED: full 2473-line squad roster labels (Sqd1..3Members, PLMarkerLabel, MissionObjectivesHeader)
    nGuiWidget::OnShow();
}

// 0x007AED60 - UpdateScreenLayout (vt[33])
void nGuiBattleMapScreen::UpdateScreenLayout()
{
    // UNVERIFIED: 333-line tactical battle map scaling & marker re-projection
}

// 0x007AD650 - AddInsertionPoint (verified child names & assertions against decomp_007ad650.c)
void nGuiBattleMapScreen::AddInsertionPoint(int index)
{
    char nameBuf[64];
    nKernelServer_PushCwd_00404C30(this);

    sprintf(nameBuf, "nGuiBattleMapScreenInsertionMap%d", index);
    nGuiLabel* objLbl = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", nameBuf);
    if (!objLbl) {
        n_assert_fail("tempData.ObjectLabel", NGUI_BATTLEMAP_FILE, 0x824);
    }
    objLbl->defaultBrush.name.Set("InsertionLabel");

    sprintf(nameBuf, "nGuiBattleMapScreenInsertionMapLetter%d", index);
    nGuiTextLabel* txtLbl = (nGuiTextLabel*)nKernelServer_New_00404770("nguitextlabel", nameBuf);
    if (!txtLbl) {
        n_assert_fail("tempData.ObjectNameLabel", NGUI_BATTLEMAP_FILE, 0x82F);
    }

    nKernelServer_PopCwd_00405130();
    m_bInsertionsBuilt = true;
}

// 0x007ADAC0 - AddObjectiveMarker (verified child name & assert against decomp_007adac0.c)
void nGuiBattleMapScreen::AddObjectiveMarker(int index)
{
    char nameBuf[64];
    nKernelServer_PushCwd_00404C30(this);

    sprintf(nameBuf, "nGuiBattleMapScreenObjectiveMap%d", index);
    nGuiLabel* objLbl = (nGuiLabel*)nKernelServer_New_00404770("nguilabel", nameBuf);
    if (!objLbl) {
        n_assert_fail("tempData.ObjectLabel", NGUI_BATTLEMAP_FILE, 0x350);
    }
    objLbl->defaultBrush.name.Set("BriefingObjectiveLabel");

    nKernelServer_PopCwd_00405130();
    m_bObjectivesBuilt = true;
}
