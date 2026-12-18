// nguiserver_cmds.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguiserver_cmds.cc)
// Verified functions:
//   0x007E5D00 n_setskin
//   0x007E5DA0 n_setsystemskin
//   0x007E5E40 n_setmenuskin
//   0x007E5EE0 n_sethudskin
//   0x007E5F80 n_initcmds (registers all 18 nGuiServer script commands)
#include "nguiserver.h"

static nRoot* GuiCmd_PopSkinArg(nGuiCmd* cmd, int assertLine)
{
    int totalArgs = (int)cmd->cmdProto->numInArgs + (int)cmd->cmdProto->numOutArgs;
    if (totalArgs <= cmd->inArgIndex) {
        n_assert_fail("this->inArgIndex < this->cmdProto->GetNumArgs()",
                      "../../code/nebula2/inc\\kernel/ncmd.h", 0x8A);
    }
    int idx = cmd->inArgIndex++;
    if (cmd->args[idx].type != 5) {
        n_assert_fail("Object == this->type", "../../code/nebula2/inc\\kernel/narg.h", 0x22A);
    }
    nRoot* skin = (nRoot*)cmd->args[idx].objVal;
    void* skinClass = nKernelServer_FindClass_00404700("nguiskin");
    if (!nRoot_IsA_0040F3F0(skin, skinClass)) {
        n_assert_fail("skin->IsA(nKernelServer::Instance()->FindClass(\"nguiskin\"))",
                      NGUI_SERVER_CMDS_FILE, assertLine);
    }
    return skin;
}

// 0x007E5D00 - v_setskin_o
static void n_setskin(void* slf, nGuiCmd* cmd)
{
    nGuiServer* self = (nGuiServer*)slf;
    nRoot* skin = GuiCmd_PopSkinArg(cmd, 0xFE);
    self->SetSkin(skin);
}

// 0x007E5DA0 - v_setsystemskin_o
static void n_setsystemskin(void* slf, nGuiCmd* cmd)
{
    nGuiServer* self = (nGuiServer*)slf;
    nRoot* skin = GuiCmd_PopSkinArg(cmd, 0x125);
    self->SetSystemSkin(skin);
}

// 0x007E5E40 - v_setmenuskin_o
static void n_setmenuskin(void* slf, nGuiCmd* cmd)
{
    nGuiServer* self = (nGuiServer*)slf;
    nRoot* skin = GuiCmd_PopSkinArg(cmd, 0x176);
    self->SetMenuSkin(skin);
}

// 0x007E5EE0 - v_sethudskin_o
static void n_sethudskin(void* slf, nGuiCmd* cmd)
{
    nGuiServer* self = (nGuiServer*)slf;
    nRoot* skin = GuiCmd_PopSkinArg(cmd, 0x17E);
    self->SetHudSkin(skin);
}

// Unverified script handler stubs referenced by n_initcmds (0x007E5F80)
static void n_setrootpath(void* slf, nGuiCmd* cmd)      { (void)slf; (void)cmd; } // 0x007E50A0 [?]
static void n_getrootpath(void* slf, nGuiCmd* cmd)      { (void)slf; (void)cmd; } // 0x007E5A90 [?]
static void n_setrootwindow(void* slf, nGuiCmd* cmd)    { (void)slf; (void)cmd; } // 0x007E5110 [?]
static void n_getrootwindow(void* slf, nGuiCmd* cmd)    { (void)slf; (void)cmd; } // 0x007E5B20 [?]
static void n_addsystemfont(void* slf, nGuiCmd* cmd)    { (void)slf; (void)cmd; } // 0x007E5180 [?]
static void n_addcustomfont(void* slf, nGuiCmd* cmd)    { (void)slf; (void)cmd; } // 0x007E53D0 [?]
static void n_ismouseovergui(void* slf, nGuiCmd* cmd)   { (void)slf; (void)cmd; } // 0x007E5680 [?]
static void n_newwindow(void* slf, nGuiCmd* cmd)        { (void)slf; (void)cmd; } // 0x007E56D0 [?]
static void n_newskin(void* slf, nGuiCmd* cmd)          { (void)slf; (void)cmd; } // 0x007E57E0 [?]
static void n_getskin(void* slf, nGuiCmd* cmd)          { (void)slf; (void)cmd; } // 0x007E5910 [?]
static void n_getsystemskin(void* slf, nGuiCmd* cmd)    { (void)slf; (void)cmd; } // 0x007E5990 [?]
static void n_togglesystemgui(void* slf, nGuiCmd* cmd)  { (void)slf; (void)cmd; } // 0x007E5890 [?]
static void n_setdragbox(void* slf, nGuiCmd* cmd)       { (void)slf; (void)cmd; } // 0x007E58A0 [?]
static void n_getdragbox(void* slf, nGuiCmd* cmd)       { (void)slf; (void)cmd; } // 0x007E5A10 [?]

// 0x007E5F80 - n_initcmds (verified verbatim against decomp_007e5f80.c)
void n_initcmds_nguiserver(void* clazz)
{
    nClass_BeginCmds_0040A090(clazz);
    nClass_AddCmd_00409D60(clazz, "v_setrootpath_s",        0x53525450, (void*)&n_setrootpath);
    nClass_AddCmd_00409D60(clazz, "s_getrootpath_v",        0x47525450, (void*)&n_getrootpath);
    nClass_AddCmd_00409D60(clazz, "v_setrootwindow_s",      0x53525457, (void*)&n_setrootwindow);
    nClass_AddCmd_00409D60(clazz, "s_getrootwindow_v",      0x47525457, (void*)&n_getrootwindow);
    nClass_AddCmd_00409D60(clazz, "v_addsystemfont_ssibbb", 0x41445346, (void*)&n_addsystemfont);
    nClass_AddCmd_00409D60(clazz, "v_addcustomfont_sssibbb",0x41444346, (void*)&n_addcustomfont);
    nClass_AddCmd_00409D60(clazz, "b_ismouseovergui_v",     0x494D4F47, (void*)&n_ismouseovergui);
    nClass_AddCmd_00409D60(clazz, "o_newwindow_sb",         0x4E455757, (void*)&n_newwindow);
    nClass_AddCmd_00409D60(clazz, "o_newskin_s",            0x4E534B4E, (void*)&n_newskin);
    nClass_AddCmd_00409D60(clazz, "v_setskin_o",            0x53534B4E, (void*)&n_setskin);
    nClass_AddCmd_00409D60(clazz, "o_getskin_v",            0x47534B4E, (void*)&n_getskin);
    nClass_AddCmd_00409D60(clazz, "v_setsystemskin_o",      0x5353534B, (void*)&n_setsystemskin);
    nClass_AddCmd_00409D60(clazz, "o_getsystemskin_v",      0x4753534B, (void*)&n_getsystemskin);
    nClass_AddCmd_00409D60(clazz, "v_togglesystemgui_v",    0x54475347, (void*)&n_togglesystemgui);
    nClass_AddCmd_00409D60(clazz, "v_setdragbox_o",         0x53444742, (void*)&n_setdragbox);
    nClass_AddCmd_00409D60(clazz, "o_getdragbox_v",         0x47444742, (void*)&n_getdragbox);
    nClass_AddCmd_00409D60(clazz, "v_setmenuskin_o",        0x534D534B, (void*)&n_setmenuskin);
    nClass_AddCmd_00409D60(clazz, "v_sethudskin_o",         0x5348534B, (void*)&n_sethudskin);
    nClass_EndCmds_0040A1D0(clazz);
}
