// nguiformlayout_cmds.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguiformlayout_cmds.cc)
// Verified functions:
//   0x007E66D0 StringToEdge
//   0x007E67A0 n_attachform
//   0x007E6930/0x007E6AD2 n_attachwidget
//   0x007E6B70 n_attachpos
//   0x007E6D10 n_initcmds_nguiformlayout
#include "gui_widgets_extra.h"
#include <string.h>

#define NGUI_FORMLAYOUT_CMDS_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguiformlayout_cmds.cc"

extern void* nKernelServer_FindClass_00404700(const char* name);                // 0x00404700 [?]
extern int   nGuiFormLayout_StringToEdge_007E66D0(const char* str);             // 0x007E66D0 [?]

static bool IsGuiWidgetClass(nRoot* obj)
{
    if (!obj) return false;
    void* widgetCls = nKernelServer_FindClass_00404700("nguiwidget");
    return widgetCls != 0;
}

static float SlotAsFloat(const nCmdArgSlot& slot)
{
    union { void* p; float f; } u;
    u.p = slot.objVal;
    return u.f;
}

// 0x007E67A0 - n_attachform (verified against decomp_007e67a0.c)
static void n_attachform(void* slf, nGuiCmd* cmd)
{
    nGuiFormLayout* self = (nGuiFormLayout*)slf;
    int numArgs = (int)cmd->cmdProto->numOutArgs + (int)cmd->cmdProto->numInArgs;
    if (cmd->inArgIndex >= numArgs) {
        n_assert_fail("this->inArgIndex < this->cmdProto->GetNumArgs()", "../../code/nebula2/inc\\kernel/ncmd.h", 0x8A);
    }
    nCmdArgSlot& s0 = cmd->args[cmd->inArgIndex++];
    if (s0.type != 5) {
        n_assert_fail("Object == this->type", "../../code/nebula2/inc\\kernel/narg.h", 0x22A);
    }
    nGuiWidget* widget = (nGuiWidget*)s0.objVal;

    nCmdArgSlot& s1 = cmd->args[cmd->inArgIndex++];
    if (s1.type != 3) {
        n_assert_fail("String == this->type", "../../code/nebula2/inc\\kernel/narg.h", 0x21B);
    }
    int edge = nGuiFormLayout_StringToEdge_007E66D0((const char*)s1.objVal);

    nCmdArgSlot& s2 = cmd->args[cmd->inArgIndex++];
    if (s2.type != 2) {
        n_assert_fail("Float == this->type", "../../code/nebula2/inc\\kernel/narg.h", 0x20C);
    }
    float offset = SlotAsFloat(s2);

    if (!IsGuiWidgetClass(widget)) {
        n_assert_fail("widget->IsA(nKernelServer::Instance()->FindClass(\"nguiwidget\"))", NGUI_FORMLAYOUT_CMDS_FILE, 0x35);
    }
    int idx = self->AttachForm(widget, edge, offset);
    if (cmd->outArgIndex < (int)cmd->cmdProto->numOutArgs) {
        cmd->args[cmd->outArgIndex++].objVal = (void*)(intptr_t)idx;
    }
}

// 0x007E6930 / 0x007E6AD2 - n_attachwidget (verified against decomp_007e6ad2.c)
static void n_attachwidget(void* slf, nGuiCmd* cmd)
{
    nGuiFormLayout* self = (nGuiFormLayout*)slf;
    nGuiWidget* widget = (nGuiWidget*)cmd->args[cmd->inArgIndex++].objVal;
    int edge = nGuiFormLayout_StringToEdge_007E66D0((const char*)cmd->args[cmd->inArgIndex++].objVal);
    nGuiWidget* other = (nGuiWidget*)cmd->args[cmd->inArgIndex++].objVal;
    float offset = SlotAsFloat(cmd->args[cmd->inArgIndex++]);

    if (!IsGuiWidgetClass(widget)) {
        n_assert_fail("widget->IsA(nKernelServer::Instance()->FindClass(\"nguiwidget\"))", NGUI_FORMLAYOUT_CMDS_FILE, 0x56);
    }
    if (!IsGuiWidgetClass(other)) {
        n_assert_fail("other->IsA(nKernelServer::Instance()->FindClass(\"nguiwidget\"))", NGUI_FORMLAYOUT_CMDS_FILE, 0x57);
    }
    int idx = self->AttachWidget(widget, edge, other, offset);
    if (cmd->outArgIndex >= (int)cmd->cmdProto->numOutArgs) {
        n_assert_fail("this->outArgIndex < this->GetNumOutArgs()", "../../code/nebula2/inc\\kernel/ncmd.h", 0x9C);
    }
    cmd->args[cmd->outArgIndex++].objVal = (void*)(intptr_t)idx;
}

// 0x007E6B70 - n_attachpos (verified against decomp_007e6b70.c)
static void n_attachpos(void* slf, nGuiCmd* cmd)
{
    nGuiFormLayout* self = (nGuiFormLayout*)slf;
    nGuiWidget* widget = (nGuiWidget*)cmd->args[cmd->inArgIndex++].objVal;
    int edge = nGuiFormLayout_StringToEdge_007E66D0((const char*)cmd->args[cmd->inArgIndex++].objVal);
    float pos = SlotAsFloat(cmd->args[cmd->inArgIndex++]);

    if (!IsGuiWidgetClass(widget)) {
        n_assert_fail("widget->IsA(nKernelServer::Instance()->FindClass(\"nguiwidget\"))", NGUI_FORMLAYOUT_CMDS_FILE, 0x72);
    }
    int idx = self->AttachPos(widget, edge, pos);
    if (cmd->outArgIndex < (int)cmd->cmdProto->numOutArgs) {
        cmd->args[cmd->outArgIndex++].objVal = (void*)(intptr_t)idx;
    }
}

// 0x007E6D10 - n_initcmds_nguiformlayout
void n_initcmds_nguiformlayout(void* clazz)
{
    nClass_BeginCmds_0040A090(clazz);
    nClass_AddCmd_00409D60(clazz, "i_attachform_osf",   0x4154464Du, (void*)n_attachform);   // ATFM
    nClass_AddCmd_00409D60(clazz, "i_attachwidget_osof", 0x41545747u, (void*)n_attachwidget); // ATWG
    nClass_AddCmd_00409D60(clazz, "i_attachpos_osf",    0x41545053u, (void*)n_attachpos);    // ATPS
    nClass_EndCmds_0040A1D0(clazz);
}
