// nsettings_main.cc - reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\frontline\nsettings_main.cc)
#include "nsettings.h"
#include "crc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define NS_FILE "\\Rising Eagle\\code\\nebula2\\src\\frontline\\nsettings_main.cc"
#define REG_USER_SUBKEY "Software\\InvasionInteractive\\RisingEagle\\User"

// External Nebula2 / engine functions referenced by nSettings (by verified binary VA)
extern void nSettings_InitDefaults_008074D0(nSettings* self);                   // 0x008074D0 [?]
extern void nGfxServer2_ApplyDisplayMode(void* gfx, void* mode);                // vt+0x154
extern void nGfxServer2_SetAA_0041B110(int aa);                                 // 0x0041B110
extern void nGfxServer2_ApplyAA_0041B160(int aa);                               // 0x0041B160
extern int  nGfxServer2_GetAA_0041AAB0();                                       // 0x0041AAB0
extern void nGfxServer2_SetRefresh_00517A00(char v);                            // 0x00517A00
extern void nApp_InitDisplay_00401370(const char* title, unsigned char mode,
                                      int a3, int a4, int w, int h, char a1);   // 0x00401370
extern bool nNetServer_IsClient_005A4090();                                     // 0x005A4090
extern void nNetServer_Notify_005A4DD0(int lvl, const char* tag);               // 0x005A4DD0
extern void nNetServer_Flush_005A4000();                                        // 0x005A4000
extern void nSceneServer_SetTexLevel_0051B5A0(int lvl);                         // 0x0051B5A0
extern void nSceneServer_SetDetailLevel_0051B5C0(int lvl);                      // 0x0051B5C0
extern void nGameServer_SetParam12D0_0080A7B0(int v);                           // 0x0080A7B0
extern void nGameServer_SetParam12DC_0080C7C0(int v);                           // 0x0080C7C0
extern void nGameServer_SetParam12D8_0080C860(int v);                           // 0x0080C860
extern void nGameServer_SetOptA_0080D0D0(int v);                                // 0x0080D0D0
extern void nGameServer_SetOptB_0080D0F0(int v);                                // 0x0080D0F0
extern void nGameSpy_SetNick_00953610(const char* nick);                        // 0x00953610

// 0x00808A50
nSettings::nSettings()
{
    memset(m_padBase, 0, sizeof(m_padBase));
    NStr_Init(&m_str64, "");
    m_bzBeginDeviceSettings = false;
    memset(m_pad79, 0, sizeof(m_pad79));
    memset(m_displayMode, 0, sizeof(m_displayMode));
    *(unsigned short*)(m_displayMode + 0x30) = 0x280; // 640
    *(unsigned short*)(m_displayMode + 0x32) = 0x1E0; // 480

    m_arrAccountNames.Init(16);
    m_arrPasswords.Init(16);
    m_bCmdLineBookmark = false;

    m_iAntiAliasing = 0;
    m_b1154 = true;
    m_bAudioEnabled = false;
    m_bSaveAccounts = false;
    m_fMasterVolume = 1.0f;
    m_fSfxVolume = 1.0f;
    m_fMusicVolume = 1.0f;
    m_fMouseSensitivity = 0.8f;
    m_iRefreshRate = 1;

    m_reticuleColor1[0] = -0.3f; m_reticuleColor1[1] = 1.0f; m_reticuleColor1[2] = 0.3f; m_reticuleColor1[3] = 1.0f;
    m_reticuleColor2[0] = -0.3f; m_reticuleColor2[1] = 1.0f; m_reticuleColor2[2] = 0.3f; m_reticuleColor2[3] = 1.0f;
    m_reticuleColor3[0] = 0.0f;  m_reticuleColor3[1] = 0.0f; m_reticuleColor3[2] = 0.0f; m_reticuleColor3[3] = 0.0f;

    NStr_Init(&m_strReticule1, "reticule2");
    NStr_Init(&m_strReticule2, "AbeReticule5");
    NStr_Init(&m_strReticule3, "reticule2");
    NStr_Init(&m_str11DC, "");
    NStr_Init(&m_str11F0, "");

    m_iShadowMode = 2;
    m_iDetailLevel = 4;
    m_bVsyncFlag = true;
    NStr_Init(&m_strAudioDevice, "");
    m_bFullscreen = false;
    m_bGameFlag1250 = true;
    m_iSceneParam = 2;
    m_bSceneFlag1258 = true;
    m_bSceneFlag1259 = true;
    m_bSceneFlag125A = true;
    m_bGameFlag125B = true;
    NStr_Init(&m_strNickname, "");
    m_iTexturesLevel = 1;
    NStr_Init(&m_strNetHost, "");
    m_iNetPort = 0;
    m_iGameParam12A8 = 4;
    m_iGameParam12AC = 3;
    m_iGameParam12D0 = 0x19;
    m_iGameParam12D8 = 600;
    m_iGameParam12DC = 0x5A;
    m_iScreenHeight = 768;
    m_iScreenWidth = 1024;
    m_iGameParam1418 = 0;
    m_bGameSpyFlag141C = true;
    m_iActiveAccountIdx = -1;
    memset(m_szWindowTitle, 0, sizeof(m_szWindowTitle));
    NStr_Init(&m_strVersion, "1111-1111-1111-1111");

    nSettings_InitDefaults_008074D0(this);
    g_nSettings = this;
}

// 0x00808ED0
nSettings::~nSettings()
{
    NStr_Free(&m_strVersion);
    NStr_Free(&m_strNetHost);
    NStr_Free(&m_strNickname);
    NStr_Free(&m_strAudioDevice);
    NStr_Free(&m_str11F0);
    NStr_Free(&m_str11DC);
    NStr_Free(&m_strReticule3);
    NStr_Free(&m_strReticule2);
    NStr_Free(&m_strReticule1);
    NStr_Free(&m_str64);
    m_arrPasswords.Free();
    m_arrAccountNames.Free();
}

// 0x00807660
void nSettings::BeginDeviceSettings()
{
    if (m_bzBeginDeviceSettings) {
        n_assert_fail("m_bzBeginDeviceSettings == false", NS_FILE, 0x124);
    }
    m_bzBeginDeviceSettings = true;
}

// 0x00807690
void nSettings::ApplyAllSettings()
{
    if (g_nApp && g_nApp[0x54 / 4] != 4) {
        if (!g_nGfxServer2) n_assert_fail("Singleton", "../../code/nebula2/inc\\gfx2/ngfxserver2.h", 0x1d6);
        nGfxServer2_ApplyDisplayMode(g_nGfxServer2, m_displayMode);
        nGfxServer2_SetAA_0041B110(m_iAntiAliasing);
        nGfxServer2_SetRefresh_00517A00((char)m_iRefreshRate);

        if (!g_nSceneServer) n_assert_fail("Singleton", "../../code/nebula2/inc\\scene/nsceneserver.h", 0x1d1);
        *((bool*)g_nSceneServer + 0x11c7e) = (m_iShadowMode != 0);
        // [?] vtable dispatch +0xd0 (m_iShadowMode), +0xe4 (m_iSceneParam), +0xe9 = m_bSceneFlag125A

        if (!g_nAudioServer3) n_assert_fail("Singleton", "../../code/nebula2/inc\\audio3/naudioserver3.h", 0x92);
        // [?] vtable dispatch +0xa4 (m_fMasterVolume), +0xa8 (m_fSfxVolume), +0xb4 (m_bAudioEnabled), +0xc4 (NStr_CStr(&m_strAudioDevice))
    }

    if (g_nGameServer) {
        *((bool*)g_nGameServer + 0x318) = m_b1154;
        *((int*)((char*)g_nGameServer + 0x260)) = m_iGameParam1418;
        *((bool*)g_nGameServer + 0x35cc) = m_bGameFlag1250;
        *((bool*)g_nGameServer + 0x4f8) = m_bGameFlag125B;
    }
    nGameServer_SetParam12D0_0080A7B0(m_iGameParam12D0);
    nGameServer_SetParam12D8_0080C860(m_iGameParam12D8);
    nGameServer_SetParam12DC_0080C7C0(m_iGameParam12DC);
    nGameServer_SetOptA_0080D0D0(m_bSceneFlag1258 ? m_iGameParam12AC : 0);
    nGameServer_SetOptB_0080D0F0(m_bSceneFlag1259 ? m_iGameParam12A8 : 0);
    nGameSpy_SetNick_00953610(NStr_CStr(&m_strNickname));
    if (g_nGameSpyServer) {
        *((bool*)g_nGameSpyServer + 0x6a13) = m_bGameSpyFlag141C;
    }
}

// 0x00807A20
void nSettings::InitDisplayWindow(char arg1, char fullscreen, int arg3, int arg4, int width, int height)
{
    if (!m_bzBeginDeviceSettings) {
        n_assert_fail("m_bzBeginDeviceSettings", NS_FILE, 0x163);
        if (!m_bzBeginDeviceSettings) return;
    }
    unsigned char mode = (arg1 == 1) ? 1 : (fullscreen == 1 ? 2 : 0);
    sprintf(m_szWindowTitle, "Invasion Interactive - Rising Eagle (Version %s)", NStr_CStr(&m_strVersion));
    nApp_InitDisplay_00401370(m_szWindowTitle, mode, arg3, arg4, width, height, arg1);
    m_iScreenWidth = width;
    m_iScreenHeight = height;
}

// 0x00807B00
void nSettings::ApplyAntiAliasing()
{
    if (m_iAntiAliasing != 0) {
        if (!g_nGfxServer2) n_assert_fail("Singleton", "../../code/nebula2/inc\\gfx2/ngfxserver2.h", 0x1d6);
        if (nGfxServer2_GetAA_0041AAB0() != m_iAntiAliasing) {
            nGfxServer2_ApplyDisplayMode(g_nGfxServer2, m_displayMode);
            nGfxServer2_ApplyAA_0041B160(m_iAntiAliasing);
        }
    }
}

// 0x00807BE0
void nSettings::SetAntiAliasing(int samples)
{
    if (!m_bzBeginDeviceSettings) {
        n_assert_fail("m_bzBeginDeviceSettings", NS_FILE, 0x199);
        if (!m_bzBeginDeviceSettings) return;
    }
    if (samples >= 0 && samples < 17) m_iAntiAliasing = samples;
}

// 0x00807C40
void nSettings::SetBool1154(bool v)
{
    if (!m_bzBeginDeviceSettings) {
        n_assert_fail("m_bzBeginDeviceSettings", NS_FILE, 0x1af);
        if (!m_bzBeginDeviceSettings) return;
    }
    m_b1154 = v;
}

// 0x00807CA0
void nSettings::SetMasterVolume(float v)
{
    if (!m_bzBeginDeviceSettings) {
        n_assert_fail("m_bzBeginDeviceSettings", NS_FILE, 0x1bd);
        if (!m_bzBeginDeviceSettings) return;
    }
    m_fMasterVolume = v;
}

// 0x00807D00
void nSettings::SetSfxVolume(float v)
{
    if (!m_bzBeginDeviceSettings) {
        n_assert_fail("m_bzBeginDeviceSettings", NS_FILE, 0x1d4);
        if (!m_bzBeginDeviceSettings) return;
    }
    m_fSfxVolume = v;
}

// 0x00807D40
void nSettings::SetAudioEnabled(bool v)
{
    if (!m_bzBeginDeviceSettings) {
        n_assert_fail("m_bzBeginDeviceSettings", NS_FILE, 0x1dc);
        if (!m_bzBeginDeviceSettings) return;
    }
    m_bAudioEnabled = v;
}

// 0x00807D80
void nSettings::SetVsyncOrRefresh(int v)
{
    if (!m_bzBeginDeviceSettings) {
        n_assert_fail("m_bzBeginDeviceSettings", NS_FILE, 0x1e4);
        if (!m_bzBeginDeviceSettings) return;
    }
    m_iRefreshRate = v;
}

// 0x00807DE0
void nSettings::SetReticuleColor2(const char* name, const float rgba[4])
{
    for (int i = 0; i < 4; ++i) m_reticuleColor2[i] = rgba[i];
    NStr_Set(&m_strReticule2, name, name ? (int)strlen(name) : 0);
}

// 0x00807E30
void nSettings::SetNetPlayerPort(int port, const char* host)
{
    NStr_Set(&m_strNetHost, host, host ? (int)strlen(host) : 0);
    if (port > 0) m_iNetPort = port;
}

// 0x00807E80
void nSettings::SetReticuleColor3(const char* name, const float rgba[4])
{
    for (int i = 0; i < 4; ++i) m_reticuleColor3[i] = rgba[i];
    NStr_Set(&m_strReticule3, name, name ? (int)strlen(name) : 0);
}

// 0x00807ED0
void nSettings::SetReticuleColor1(const char* name, const float rgba[4])
{
    for (int i = 0; i < 4; ++i) m_reticuleColor1[i] = rgba[i];
    NStr_Set(&m_strReticule1, name, name ? (int)strlen(name) : 0);
}

// 0x00807FC0
void nSettings::SetTexturesLevel(int level)
{
    if (level != m_iTexturesLevel) {
        m_iTexturesLevel = level;
        bool isClient = nNetServer_IsClient_005A4090();
        if (!isClient) nNetServer_Notify_005A4DD0(1, "nSettings::SetTexturesLevel");
        if (!g_nResourceServer) n_assert_fail("0 != Singleton", "../../code/nebula2/inc\\resource/nresourceserver.h", 0x61);
        if (!g_nSceneServer) n_assert_fail("Singleton", "../../code/nebula2/inc\\scene/nsceneserver.h", 0x1d1);
        nSceneServer_SetTexLevel_0051B5A0(m_iTexturesLevel);
    }
}

// 0x008080B0
void nSettings::SetDetailLevel(int level)
{
    if (level != m_iDetailLevel) {
        m_iDetailLevel = level;
        if (!g_nResourceServer) n_assert_fail("0 != Singleton", "../../code/nebula2/inc\\resource/nresourceserver.h", 0x61);
        if (!g_nSceneServer) n_assert_fail("Singleton", "../../code/nebula2/inc\\scene/nsceneserver.h", 0x1d1);
        nSceneServer_SetDetailLevel_0051B5C0(m_iDetailLevel);
    }
}

// 0x008083B0
void nSettings::SaveUserRegistry()
{
    if (!m_bSaveAccounts) return;

    HKEY hKey = 0;
    DWORD disp = 0;
    RegOpenKeyExA(HKEY_LOCAL_MACHINE, REG_USER_SUBKEY, 0, KEY_WRITE, &hKey);
    if (!hKey) {
        RegCreateKeyExA(HKEY_LOCAL_MACHINE, REG_USER_SUBKEY, 0, (LPSTR)"", 0, KEY_WRITE, 0, &hKey, &disp);
    }
    if (!hKey) return;

    nCrc32 crc;
    m_blowfish.CreateRandomKey(7);

    unsigned char blob[1024];
    memcpy(blob, m_blowfish.GetKey(), 7);
    unsigned int keyCrc = crc.Compute(blob, 7);
    memcpy(blob + 7, &keyCrc, 4);

    char nickBuf[256];
    const char* nick = NStr_CStr(&m_strNickname);
    strncpy(nickBuf, nick, sizeof(nickBuf) - 1);
    nickBuf[sizeof(nickBuf) - 1] = 0;
    unsigned short nickLen = m_strNickname.len;
    m_blowfish.Encrypt(nickBuf, &nickLen);
    *(unsigned short*)(blob + 11) = nickLen;
    memcpy(blob + 13, nickBuf, nickLen);

    unsigned int off = 15 + nickLen;
    *(unsigned short*)(blob + 13 + nickLen) = (unsigned short)m_arrAccountNames.numElements;

    for (int i = 0; i < m_arrAccountNames.numElements; ++i) {
        char accBuf[256];
        char pwdBuf[256];
        strncpy(accBuf, NStr_CStr(&m_arrAccountNames[i]), sizeof(accBuf) - 1);
        accBuf[sizeof(accBuf) - 1] = 0;
        strncpy(pwdBuf, NStr_CStr(&m_arrPasswords[i]), sizeof(pwdBuf) - 1);
        pwdBuf[sizeof(pwdBuf) - 1] = 0;

        unsigned short accLen = m_arrAccountNames[i].len;
        unsigned short pwdLen = m_arrPasswords[i].len;
        m_blowfish.Encrypt(accBuf, &accLen);
        m_blowfish.Encrypt(pwdBuf, &pwdLen);

        *(unsigned short*)(blob + off) = accLen;
        memcpy(blob + off + 2, accBuf, accLen);
        off += 2 + accLen;

        *(unsigned short*)(blob + off) = pwdLen;
        memcpy(blob + off + 2, pwdBuf, pwdLen);
        off += 2 + pwdLen;
    }

    RegSetValueExA(hKey, "gamedata", 0, REG_BINARY, blob, off);
    RegCloseKey(hKey);
}

// 0x008091F0
void nSettings::LoadUserRegistry()
{
    HKEY hKey = 0;
    RegOpenKeyExA(HKEY_LOCAL_MACHINE, REG_USER_SUBKEY, 0, KEY_READ, &hKey);
    if (!hKey) return;

    unsigned char blob[1024];
    DWORD blobSize = sizeof(blob);
    nCrc32 crc;
    LSTATUS res = RegQueryValueExA(hKey, "gamedata", 0, 0, blob, &blobSize);
    if (res == ERROR_SUCCESS && blobSize >= 15) {
        m_arrAccountNames.Clear();
        m_arrPasswords.Clear();
        m_blowfish.CreateRandomKey(7);

        unsigned char key7[7];
        memcpy(key7, blob, 7);
        m_blowfish.SetKey(key7, 7);

        unsigned int expectedCrc = 0;
        memcpy(&expectedCrc, blob + 7, 4);
        if (crc.Compute(key7, 7) == expectedCrc) {
            unsigned short nickLen = *(unsigned short*)(blob + 11);
            char nickBuf[256];
            memcpy(nickBuf, blob + 13, nickLen);
            m_blowfish.Decrypt(nickBuf, &nickLen);
            nickBuf[nickLen] = 0;
            NStr_Set(&m_strNickname, nickBuf, nickLen);

            int count = *(short*)(blob + 13 + nickLen);
            unsigned int off = 15 + nickLen;
            for (int i = 0; i < count; ++i) {
                char accBuf[256];
                char pwdBuf[256];
                unsigned short accLen = *(unsigned short*)(blob + off);
                memcpy(accBuf, blob + off + 2, accLen);
                off += 2 + accLen;

                unsigned short pwdLen = *(unsigned short*)(blob + off);
                memcpy(pwdBuf, blob + off + 2, pwdLen);
                off += 2 + pwdLen;

                m_blowfish.Decrypt(accBuf, &accLen);
                accBuf[accLen] = 0;
                m_blowfish.Decrypt(pwdBuf, &pwdLen);
                pwdBuf[pwdLen] = 0;

                if (strlen(accBuf) > 0) {
                    NStr accStr, pwdStr;
                    NStr_Init(&accStr, accBuf);
                    NStr_Init(&pwdStr, pwdBuf);
                    m_arrAccountNames.Append(accStr);
                    m_arrPasswords.Append(pwdStr);
                }
            }
        }
        RegCloseKey(hKey);
    }
}

// 0x008087F0
void nSettings::SetFullscreen(bool fullscreen)
{
    if (g_nApp && g_nApp[0x54 / 4] != 4) {
        if (!g_nGfxServer2) n_assert_fail("Singleton", "../../code/nebula2/inc\\gfx2/ngfxserver2.h", 0x1d6);
        m_bFullscreen = fullscreen;
    }
}

// 0x008088E0
bool nSettings::IsFullscreen()
{
    if (!g_nGfxServer2) n_assert_fail("Singleton", "../../code/nebula2/inc\\gfx2/ngfxserver2.h", 0x1d6);
    return m_bFullscreen;
}

// 0x00808970
void nSettings::SetAudioDevice(const char* deviceName)
{
    if (deviceName) {
        NStr_Set(&m_strAudioDevice, deviceName, (int)strlen(deviceName));
    }
}

// 0x008090A0
void nSettings::SetVsyncFlag(bool v)
{
    if (g_nApp && g_nApp[0x54 / 4] != 4) {
        m_bVsyncFlag = v;
    }
}

// 0x00809560
void nSettings::ValidateAccountString(const char* s)
{
    if (s) {
        NStr tmp;
        NStr_Init(&tmp, s);
        NStr_Free(&tmp);
    }
}

// 0x008095D0
void nSettings::AddAccount(const char* accountName, const char* password)
{
    int found = -1;
    for (int i = 0; i < m_arrAccountNames.numElements; ++i) {
        if (strcmp(NStr_CStr(&m_arrAccountNames[i]), accountName ? accountName : "") == 0) {
            found = i;
            break;
        }
    }
    if (found == -1) {
        if (!accountName) n_assert_fail("szAccountName", NS_FILE, 0x2db);
        if (!password) n_assert_fail("szPassword", NS_FILE, 0x2dc);
        NStr acc, pwd;
        NStr_Init(&acc, accountName);
        NStr_Init(&pwd, password);
        m_arrAccountNames.Append(acc);
        m_arrPasswords.Append(pwd);
        m_bSaveAccounts = true;
        SaveUserRegistry();
    }
}

// 0x00809740
int nSettings::DeleteAccount(const char* accountName)
{
    if (!accountName) n_assert_fail("szAccountName", NS_FILE, 0x2e9);
    int found = -1;
    for (int i = 0; i < m_arrAccountNames.numElements; ++i) {
        if (strcmp(NStr_CStr(&m_arrAccountNames[i]), accountName ? accountName : "") == 0) {
            found = i;
            break;
        }
    }
    if (found != -1) {
        NStr_Free(&m_arrAccountNames[found]);
        NStr_Free(&m_arrPasswords[found]);
        m_arrAccountNames.Erase(found);
        m_arrPasswords.Erase(found);
        if (m_iActiveAccountIdx == found) {
            m_iActiveAccountIdx = m_arrAccountNames.numElements - 1;
        }
        m_bSaveAccounts = true;
        SaveUserRegistry();
    }
    return m_iActiveAccountIdx;
}

// 0x00809810 - parses "-connect <account>,<password>" bookmark from CLI
void nSettings::ParseConnectBookmark(const char* bookmark)
{
    if (!bookmark || strlen(bookmark) <= 2) return;
    char buf[256];
    strncpy(buf, bookmark, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = 0;

    char* comma = strchr(buf, ',');
    if (!comma) return;
    *comma = 0;
    m_bCmdLineBookmark = true;

    int found = -1;
    for (int i = 0; i < m_arrAccountNames.numElements; ++i) {
        if (strcmp(NStr_CStr(&m_arrAccountNames[i]), buf) == 0) {
            found = i;
            break;
        }
    }
    if (found == -1) {
        NStr acc, pwd;
        NStr_Init(&acc, buf);
        NStr_Init(&pwd, comma + 1);
        m_arrAccountNames.Append(acc);
        m_arrPasswords.Append(pwd);
        m_iActiveAccountIdx = m_arrAccountNames.numElements - 1;
    } else {
        m_iActiveAccountIdx = found;
    }
}
