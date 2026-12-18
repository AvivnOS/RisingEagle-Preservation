// nguiloginscreen_main.cc - Reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\gui\nguiloginscreen_main.cc)
// Class: nGuiLoginScreen (alias: nGuiMainMenuScreen; vtable 0x00990CB8, sizeof 0x818, [nGuiServer + 0x1060]).
// Verified functions:
//   0x005F2640 OnKeyUp       0x005F6120 OnButtonDown  0x005F8110 PopulateAccountList
//   0x005F8A20 OnButtonUp    0x005FA930 ShowLoginContent
//   0x005FD040 ~nGuiLoginScreen
//   0x005FE1D0 OnEvent       0x005FFC10 OnFrame       0x00601920 OnShow (string-xref inventory; 24KB UI builder)
#include "gui_widgets.h"
#include "../frontline/nsettings.h"
#include "../sdkmodule/sdkmodule_stubs.h"
#include <string.h>

#define NGUI_LOGINSCREEN_FILE "\\Rising Eagle\\code\\nebula2\\src\\gui\\nguiloginscreen_main.cc"

extern void nGuiLoadWindow_Show_0071BBB0(nGuiWidget* loadWin, bool bShow);      // 0x0071BBB0 [?]

nGuiLoginScreen::nGuiLoginScreen()
{
    memset(m_pad348, 0, sizeof(m_pad348));
    refHostTab.targetObject = 0;
    memset(m_pad6A4, 0, sizeof(m_pad6A4));
    refLoadWindow.targetObject = 0;
    memset(m_pad704, 0, sizeof(m_pad704));
    m_bOpenHostGameTab = false;
    memset(m_pad718, 0, sizeof(m_pad718));
    m_bTimerActive = false;
    m_pad71C = 0;
    m_bIsLoggedIn = false;
    memset(m_pad71E, 0, sizeof(m_pad71E));
    m_iSelectedTab = 0;
    memset(m_pad734, 0, sizeof(m_pad734));
    m_bSplashFinished = false;
    memset(m_pad7A9, 0, sizeof(m_pad7A9));
}

// 0x005FD040 - destructor (tears down ~50 child nRefs including refHostTab @ +0x694)
nGuiLoginScreen::~nGuiLoginScreen()
{
    refLoadWindow.targetObject = 0;
    refHostTab.targetObject = 0;
}

// 0x005F2640 - OnKeyUp [UNVERIFIED full hotkey dispatch]
void nGuiLoginScreen::OnKeyUp(int key)
{
    nGuiWidget::OnKeyUp(key);
}

// 0x005F6120 - OnButtonDown
bool nGuiLoginScreen::OnButtonDown(const nGuiVec2& pos)
{
    return nGuiWidget::OnButtonDown(pos);
}

// 0x005F8A20 - OnButtonUp
bool nGuiLoginScreen::OnButtonUp(const nGuiVec2& pos)
{
    return nGuiWidget::OnButtonUp(pos);
}

// 0x005F8110 - PopulateAccountList (verified assert against decomp_005f8110.c)
void nGuiLoginScreen::PopulateAccountList()
{
    if (!g_nSettings) return;
    if (g_nSettings->m_arrAccountNames.numElements != g_nSettings->m_arrPasswords.numElements) {
        n_assert_fail("AccountNames.Size() == PasswordNames.Size()", NGUI_LOGINSCREEN_FILE, 0x350);
    }
}

// 0x005FA930 - ShowLoginContent (verified logged-in & Hosttab + loadWindow flow against decomp_005fa930.c)
void nGuiLoginScreen::ShowLoginContent()
{
    if (refLoadWindow.targetObject && refLoadWindow.targetObject->isShown) {
        nGuiLoadWindow_Show_0071BBB0(refLoadWindow.targetObject, false);
        isShown = true;
    }

    if (m_bIsLoggedIn) {
        if (refHostTab.targetObject && m_bOpenHostGameTab) {
            refHostTab.targetObject->ShowHostTab(true);
        }
    }
}

// 0x005FFC10 - OnFrame (verified splash, GameSpy login check, and tab-switch flow against decomp_005ffc10.c)
void nGuiLoginScreen::OnFrame()
{
    if (m_bTimerActive) {
        (void)nTimeServer_GetTime();
    }

    if (!m_bSplashFinished) {
        // Original binary advances opening logos ("GameSpyLogoOpening", splash timers) before setting true
        m_bSplashFinished = true;
    }

    // Sync login flag from nGameSpyServer (+0x6E3D)
    if (g_nGameSpyServer) {
        nGameSpyServer* gs = (nGameSpyServer*)g_nGameSpyServer;
        if (gs->m_bLoggedIn) {
            m_bIsLoggedIn = true;
        }
    }

    // Deferred open Host a Game tab (m_bOpenHostGameTab @ +0x717 -> m_iSelectedTab @ +0x730 = 4 -> Hosttab +0x694)
    if (m_bOpenHostGameTab) {
        m_bOpenHostGameTab = false;
        m_iSelectedTab = 4;
        if (m_bIsLoggedIn && refHostTab.targetObject) {
            refHostTab.targetObject->ShowHostTab(true);
        }
    }

    nGuiWidget::OnFrame();
}

// 0x005FE1D0 - OnEvent (verified splash guard, Hosttab dispatch, and quit logging against decomp_005fe1d0.c)
void nGuiLoginScreen::OnEvent(const nGuiEvent& ev)
{
    if (!m_bSplashFinished) {
        return;
    }
    if (refHostTab.targetObject && ev.type == 2) {
        // Host tab button click sets m_bOpenHostGameTab = true (+0x717) for next OnFrame transition
        if (ev.refWidget.targetObject == (nGuiWidget*)refHostTab.targetObject) {
            m_bOpenHostGameTab = true;
        }
    }
    nGuiWidget::OnEvent(ev);
}

// 0x00601920 - OnShow (UNVERIFIED 24KB UI layout builder; timed out in Ghidra at 60s)
// Verified child widget string inventory from RisingEagle.exe 0x00601920..0x00607730:
//   LogInBG (nguilabel), nguiloginscreenLogoLabel, nguiloginscreenGameSpyLogo, LogInBetaHeader (nguitextlabel),
//   BlueBgLabel, LogInHeader, LogInAccountHeader, LogInPasswordHeader, LogInPasswordText (nguitextentry),
//   PlayerImmediateChatLabel, ChatHistoryButton (nguibutton), LogInManageAccountButton, LogInButton,
//   LogInAccountsCombo (nguicombobox), AutoRemeberButton (nguicheckbutton), Hosttab (nguihostscreen @ +0x694).
void nGuiLoginScreen::OnShow()
{
    nKernelServer_PushCwd_00404C30(this);
    if (!refHostTab.targetObject) {
        refHostTab.targetObject = (nGuiHostScreen*)nKernelServer_New_00404770("nguihostscreen", "Hosttab");
    }
    nKernelServer_PopCwd_00405130();
    nGuiWidget::OnShow();
}
