// nsettings.h - reconstructed from RisingEagle.exe (\Rising Eagle\code\nebula2\src\frontline\nsettings_main.cc)
// Verified against decompiles: 0x00807660..0x00809810. Gaps are UNVERIFIED padding.
#ifndef FRONTLINE_NSETTINGS_H
#define FRONTLINE_NSETTINGS_H

#include <stddef.h>
#include "frontline_externs.h"
#include "crypt_blowfish.h"

class nSettings : public nRoot
{
public:
    nSettings();                                                                // 0x00808A50
    virtual ~nSettings();                                                       // 0x00808ED0

    void BeginDeviceSettings();                                                 // 0x00807660
    void ApplyAllSettings();                                                    // 0x00807690
    void InitDisplayWindow(char arg1, char fullscreen, int arg3, int arg4,
                           int width, int height);                              // 0x00807A20
    void ApplyAntiAliasing();                                                   // 0x00807B00
    void SetAntiAliasing(int samples);                                          // 0x00807BE0
    void SetBool1154(bool v);                                                   // 0x00807C40
    void SetMasterVolume(float v);                                              // 0x00807CA0
    void SetSfxVolume(float v);                                                 // 0x00807D00
    void SetAudioEnabled(bool v);                                               // 0x00807D40
    void SetVsyncOrRefresh(int v);                                              // 0x00807D80
    void SetReticuleColor2(const char* name, const float rgba[4]);              // 0x00807DE0
    void SetNetPlayerPort(int port, const char* host);                          // 0x00807E30
    void SetReticuleColor3(const char* name, const float rgba[4]);              // 0x00807E80
    void SetReticuleColor1(const char* name, const float rgba[4]);              // 0x00807ED0
    void SetTexturesLevel(int level);                                           // 0x00807FC0
    void SetDetailLevel(int level);                                             // 0x008080B0
    void SaveUserRegistry();                                                    // 0x008083B0
    void SetFullscreen(bool fullscreen);                                        // 0x008087F0
    bool IsFullscreen();                                                        // 0x008088E0
    void SetAudioDevice(const char* deviceName);                                // 0x00808970
    void SetVsyncFlag(bool v);                                                  // 0x008090A0
    void LoadUserRegistry();                                                    // 0x008091F0
    void ValidateAccountString(const char* s);                                  // 0x00809560
    void AddAccount(const char* accountName, const char* password);             // 0x008095D0
    int  DeleteAccount(const char* accountName);                                // 0x00809740
    void ParseConnectBookmark(const char* bookmark);                            // 0x00809810

    // Verified layout offsets
    char           m_padBase[0x64 - sizeof(nRoot)];     // +0x50..+0x63 UNVERIFIED
    NStr           m_str64;                             // +0x64..+0x77
    bool           m_bzBeginDeviceSettings;             // +0x78
    char           m_pad79[3];                          // +0x79..+0x7B
    char           m_displayMode[0x38];                 // +0x7C..+0xB3 (nDisplayMode2: +0xAC=640, +0xAE=480)
    NArray<NStr>   m_arrAccountNames;                   // +0xB4..+0xC7 (+0xBC=size, +0xC4=elements)
    NArray<NStr>   m_arrPasswords;                      // +0xC8..+0xDB (+0xD0=size, +0xD8=elements)
    bool           m_bCmdLineBookmark;                  // +0xDC
    char           m_padDD[3];                          // +0xDD..+0xDF
    CCryptBlowfish m_blowfish;                          // +0xE0..+0x114F (sizeof 0x1070; ucKey at +0x1134)
    int            m_iAntiAliasing;                     // +0x1150
    bool           m_b1154;                             // +0x1154
    bool           m_bAudioEnabled;                     // +0x1155
    bool           m_bSaveAccounts;                     // +0x1156
    char           m_pad1157;                           // +0x1157
    float          m_fMasterVolume;                     // +0x1158
    float          m_fSfxVolume;                        // +0x115C
    float          m_fMusicVolume;                      // +0x1160
    char           m_pad1164[4];                        // +0x1164..+0x1167
    float          m_fMouseSensitivity;                 // +0x1168
    int            m_iRefreshRate;                      // +0x116C
    float          m_reticuleColor1[4];                 // +0x1170..+0x117F
    float          m_reticuleColor2[4];                 // +0x1180..+0x118F
    float          m_reticuleColor3[4];                 // +0x1190..+0x119F
    NStr           m_strReticule1;                      // +0x11A0..+0x11B3
    NStr           m_strReticule2;                      // +0x11B4..+0x11C7
    NStr           m_strReticule3;                      // +0x11C8..+0x11DB
    NStr           m_str11DC;                           // +0x11DC..+0x11EF
    NStr           m_str11F0;                           // +0x11F0..+0x1203
    char           m_pad1204[0x1218 - 0x1204];          // +0x1204..+0x1217 UNVERIFIED
    int            m_iShadowMode;                       // +0x1218
    char           m_pad121C[4];                        // +0x121C..+0x121F
    int            m_iDetailLevel;                      // +0x1220
    char           m_pad1224[5];                        // +0x1224..+0x1228
    bool           m_bVsyncFlag;                        // +0x1229
    char           m_pad122A[6];                        // +0x122A..+0x122F
    NStr           m_strAudioDevice;                    // +0x1230..+0x1243
    char           m_pad1244[4];                        // +0x1244..+0x1247
    bool           m_bFullscreen;                       // +0x1248
    char           m_pad1249[7];                        // +0x1249..+0x124F
    bool           m_bGameFlag1250;                     // +0x1250
    char           m_pad1251[3];                        // +0x1251..+0x1253
    int            m_iSceneParam;                       // +0x1254
    bool           m_bSceneFlag1258;                    // +0x1258
    bool           m_bSceneFlag1259;                    // +0x1259
    bool           m_bSceneFlag125A;                    // +0x125A
    bool           m_bGameFlag125B;                     // +0x125B
    NStr           m_strNickname;                       // +0x125C..+0x126F
    int            m_iTexturesLevel;                    // +0x1270
    char           m_pad1274[0x1290 - 0x1274];          // +0x1274..+0x128F
    NStr           m_strNetHost;                        // +0x1290..+0x12A3
    int            m_iNetPort;                          // +0x12A4
    int            m_iGameParam12A8;                    // +0x12A8
    int            m_iGameParam12AC;                    // +0x12AC
    char           m_pad12B0[0x12D0 - 0x12B0];          // +0x12B0..+0x12CF
    int            m_iGameParam12D0;                    // +0x12D0
    char           m_pad12D4[4];                        // +0x12D4..+0x12D7
    int            m_iGameParam12D8;                    // +0x12D8
    int            m_iGameParam12DC;                    // +0x12DC
    char           m_pad12E0[0x13F8 - 0x12E0];          // +0x12E0..+0x13F7
    char           m_videoSettings[0x14];               // +0x13F8..+0x140B
    int            m_iScreenHeight;                     // +0x140C
    int            m_iScreenWidth;                      // +0x1410
    char           m_pad1414[4];                        // +0x1414..+0x1417
    int            m_iGameParam1418;                    // +0x1418
    bool           m_bGameSpyFlag141C;                  // +0x141C
    char           m_pad141D[3];                        // +0x141D..+0x141F
    int            m_iActiveAccountIdx;                 // +0x1420
    char           m_szWindowTitle[0x8C];               // +0x1424..+0x14AF
    NStr           m_strVersion;                        // +0x14B0..+0x14C3
};

typedef char nSettings_bz_is_0x78[(offsetof(nSettings, m_bzBeginDeviceSettings) == 0x78) ? 1 : -1];
typedef char nSettings_bf_is_0xE0[(offsetof(nSettings, m_blowfish) == 0xE0) ? 1 : -1];
typedef char nSettings_aa_is_0x1150[(offsetof(nSettings, m_iAntiAliasing) == 0x1150) ? 1 : -1];
typedef char nSettings_nick_is_0x125C[(offsetof(nSettings, m_strNickname) == 0x125C) ? 1 : -1];
typedef char nSettings_tex_is_0x1270[(offsetof(nSettings, m_iTexturesLevel) == 0x1270) ? 1 : -1];
typedef char nSettings_idx_is_0x1420[(offsetof(nSettings, m_iActiveAccountIdx) == 0x1420) ? 1 : -1];
typedef char nSettings_ver_is_0x14B0[(offsetof(nSettings, m_strVersion) == 0x14B0) ? 1 : -1];

extern nSettings* g_nSettings;                          // 0x00A72060

#endif
