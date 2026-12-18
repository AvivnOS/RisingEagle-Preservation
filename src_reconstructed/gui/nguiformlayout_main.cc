// nguiformlayout_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguiformlayout_main.cc)
// Verified functions:
//   0x007D8320 ClampRectToMinMax
//   0x007D8570 UpdateLayout
//   0x007D91E0 OnRectChange
//   0x007D9210 ~nGuiFormLayout
//   0x007D9570 AttachForm / 0x007D9670 AttachWidget / 0x007D9790 AttachPos
#include "gui_widgets.h"

#define NGUI_FORMLAYOUT_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguiformlayout_main.cc"

nGuiFormLayout::nGuiFormLayout()
{
    m_arrRules.Init(8);
    m_iLayoutFlags = 0;
}

nGuiFormLayout::~nGuiFormLayout()
{
    m_arrRules.Free();
}

// 0x007D8320 - ClampRectToMinMax
void nGuiFormLayout::ClampRectToMinMax(nGuiWidget* widget, int edge, nGuiRect* r)
{
    if (!widget) {
        n_assert_fail("widget", NGUI_FORMLAYOUT_FILE, 0x59);
    }
    switch (edge) {
    case 1:
        if ((r->y1 - r->y0) < widget->minSize.y)      r->y1 = widget->minSize.y + r->y0;
        else if (widget->maxSize.y < (r->y1 - r->y0)) r->y1 = widget->maxSize.y + r->y0;
        break;
    case 2:
        if ((r->y1 - r->y0) < widget->minSize.y)      r->y0 = r->y1 - widget->minSize.y;
        else if (widget->maxSize.y < (r->y1 - r->y0)) r->y0 = r->y1 - widget->maxSize.y;
        break;
    case 3:
        if ((r->x1 - r->x0) < widget->minSize.x)      r->x1 = widget->minSize.x + r->x0;
        else if (widget->maxSize.x < (r->x1 - r->x0)) r->x1 = widget->maxSize.x + r->x0;
        break;
    case 4:
        if ((r->x1 - r->x0) < widget->minSize.x)      r->x0 = r->x1 - widget->minSize.x;
        else if (widget->maxSize.x < (r->x1 - r->x0)) r->x0 = r->x1 - widget->maxSize.x;
        break;
    default:
        break;
    }
}

// 0x007D8570 - UpdateLayout
void nGuiFormLayout::UpdateLayout(const nGuiRect& newRect)
{
    int count = m_arrRules.numElements;
    for (int i = 0; i < count; ++i) {
        sGuiLayoutRule& rule = m_arrRules[i];
        nGuiWidget* w = rule.refWidget.targetObject;
        if (!w) continue;
        nGuiRect r = w->GetRect();
        if (rule.attachType == 0) {
            if (rule.edge == 1)      r.y0 = rule.offset;
            else if (rule.edge == 2) r.y1 = (newRect.y1 - newRect.y0) - rule.offset;
            else if (rule.edge == 3) r.x0 = rule.offset;
            else if (rule.edge == 4) r.x1 = (newRect.x1 - newRect.x0) - rule.offset;
        } else if (rule.attachType == 1 && rule.refOther.targetObject) {
            const nGuiRect& o = rule.refOther.targetObject->GetRect();
            if (rule.edge == 1)      r.y0 = o.y1 + rule.offset;
            else if (rule.edge == 2) r.y1 = o.y0 - rule.offset;
            else if (rule.edge == 3) r.x0 = o.x1 + rule.offset;
            else if (rule.edge == 4) r.x1 = o.x0 - rule.offset;
        } else if (rule.attachType == 2) {
            float fw = newRect.x1 - newRect.x0;
            float fh = newRect.y1 - newRect.y0;
            if (rule.edge == 1)      r.y0 = fh * rule.offset;
            else if (rule.edge == 2) r.y1 = fh * rule.offset;
            else if (rule.edge == 3) r.x0 = fw * rule.offset;
            else if (rule.edge == 4) r.x1 = fw * rule.offset;
        }
        ClampRectToMinMax(w, rule.edge, &r);
        w->SetRect(r);
    }
}

// 0x007D91E0 - OnRectChange
void nGuiFormLayout::OnRectChange(const nGuiRect& newRect)
{
    if (isShown) {
        UpdateLayout(newRect);
    }
    nGuiWidget::OnRectChange(newRect);
}

int nGuiFormLayout::AttachForm(nGuiWidget* widget, int edge, float offset)
{
    if (!widget) n_assert_fail("widget", NGUI_FORMLAYOUT_FILE, 0x21);
    sGuiLayoutRule rule;
    memset(&rule, 0, sizeof(rule));
    rule.attachType = 0; rule.edge = edge; rule.offset = offset;
    rule.refWidget.targetObject = widget;
    m_arrRules.Append(rule);
    return m_arrRules.numElements - 1;
}

int nGuiFormLayout::AttachWidget(nGuiWidget* widget, int edge, nGuiWidget* other, float offset)
{
    if (!widget || !other) n_assert_fail("widget && other", NGUI_FORMLAYOUT_FILE, 0x34);
    sGuiLayoutRule rule;
    memset(&rule, 0, sizeof(rule));
    rule.attachType = 1; rule.edge = edge; rule.offset = offset;
    rule.refWidget.targetObject = widget;
    rule.refOther.targetObject = other;
    m_arrRules.Append(rule);
    return m_arrRules.numElements - 1;
}

int nGuiFormLayout::AttachPos(nGuiWidget* widget, int edge, float pos)
{
    if (!widget) n_assert_fail("widget", NGUI_FORMLAYOUT_FILE, 0x47);
    sGuiLayoutRule rule;
    memset(&rule, 0, sizeof(rule));
    rule.attachType = 2; rule.edge = edge; rule.offset = pos;
    rule.refWidget.targetObject = widget;
    m_arrRules.Append(rule);
    return m_arrRules.numElements - 1;
}
