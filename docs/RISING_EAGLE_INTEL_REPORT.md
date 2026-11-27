# Rising Eagle Binary Intelligence & Cross-Diff Report

## 1. Executive Telemetry
- **Nebula 2 Open-Source Index (`n-engine/nebuladevice`):** `51` classes indexed.

| Binary | Size (bytes) | Entry VA | Imported DLLs | Detected `vftables` | Stock `Nebula 2` Classes | Custom `n*` Classes |
| :--- | ---: | :--- | ---: | ---: | ---: | ---: |
| `RisingEagle.exe` | 6,455,296 | `0x008ECD78` | 13 | 638 | 0 | 173 |
| `DedicatedServer.exe` | 6,918,144 | `0x0096C7FA` | 21 | 759 | 0 | 170 |
| `AtlasCreationTool.exe` | 1,048,576 | `0x004D310E` | 9 | 27 | 0 | 0 |

## 2. Client vs Server DLL & Subsystem Diff
- **Shared DLLs (13):** `ADVAPI32.dll, DINPUT8.dll, DSOUND.dll, FreeImage.dll, GDI32.dll, KERNEL32.dll, OpenAL32.dll, USER32.dll, WS2_32.dll, d3d9.dll, d3dx9_29.dll, ogg.dll, ole32.dll`
- **Client-Only DLLs (0):** ``
- **Server-Only DLLs (8):** `COMCTL32.dll, OLEAUT32.dll, SHELL32.dll, SHLWAPI.dll, WINSPOOL.DRV, WSOCK32.dll, comdlg32.dll, oledlg.dll`

## 3. Engine vs Custom Game Class Separation (`Invasion Interactive`)
- **Shared Custom `n*` Classes (`Client & Server`, 170):**
  `nAbstractShaderNode, nAdEntityNode, nAnimation, nAnimationServer, nArmServer, nCameraNode, nConServer, nD3D9Mesh, nD3D9MeshArray, nD3D9Server, nD3D9Shader, nD3D9Texture, nDevelopersServer, nDynamicNode, nEditSceneServer, nEffectMap, nEventServer, nFileServer2, nFinalStateMashine, nGameServer, nGameSpyServer, nGfxServer2, nGuiAbe, nGuiAbeWeaponSelectionScreen, nGuiAudioScreen, nGuiBaseHudComponents, nGuiBattleHacker, nGuiBattleMapScreen, nGuiBattleMapScreenInsertionMap, nGuiBattleMapScreenInsertionMapLetter, nGuiBattleMapScreenObjectiveMap, nGuiBriefingScreen, nGuiButton, nGuiCanvas, nGuiCheckButton, nGuiClientWindow, nGuiComboBox, nGuiCommandMenu, nGuiControlsCommonInvertYMouseCheckLabel, nGuiControlsCommonScreen, nGuiControlsCommonScreenInvertYMouseButton, nGuiControlsCommonScreenInvertYMouseText, nGuiControlsCommonScreenLineControlsDiff, nGuiControlsCommonScreenMouseFast, nGuiControlsCommonScreenMouseSensitivityheader, nGuiControlsCommonScreenMouseSlow, nGuiControlsCommonScreenStandUpText2D, nGuiControlsCommonScreenTabHighlight, nGuiControlsCommonScreenWarningWindow, nGuiControlsCommonScreenZoomHudLevelKeyheaderD, nGuiControlsCommonScreenZoomLevelKeyD, nGuiControlsCommonScreenZoomMapLevelKeyheaderD, nGuiControlsCommonScreentextLenheader, nGuiControlsScreen, nGuiControlsSpeceficScreen, nGuiCreateNewAccountScreen, nGuiCreditsScreen, nGuiCreditsScreenCompanyLogo, nGuiCreditsScreenCreditsBg, nGuiCreditsScreenCreditsLabel, nGuiDeployOrderOfBattleScreen, nGuiDeployScreen, nGuiDisconnectServerScreen, nGuiDragBox, nGuiFontLabel, nGuiGameSettingsAbeScreen, nGuiGameSettingsDroneScreen, nGuiGameSettingsScreen, nGuiGameSettingsTroopersScreen, nGuiHistoryScreen, nGuiHostScreen, nGuiInternetGameScreen, nGuiLabel, nGuiLeaderBoardsScreen, nGuiLoadWindow, nGuiLogInScreen, nGuiMedalsScreen, nGuiMessageBox, nGuiMessageBox2, nGuiMissionPreperationScreen, nGuiMultiLineTextEntry, nGuiOptionsScreen, nGuiOrderOfBattleScreen, nGuiPersonalInfoScreen, nGuiPersonalProfileScreen, nGuiPlatoonLeader, nGuiProgressBar, nGuiPublicProfileScreen, nGuiQualificationsScreen, nGuiSelectPositionScreen, nGuiSelectSideScreen, nGuiSelectionBox, nGuiSelectionScreen, nGuiServer, nGuiServerConfigScreen, nGuiServerInfoScreen, nGuiSessionStatsScreen, nGuiSideTrainingScreen, nGuiSkin, nGuiSlider, nGuiSlider2, nGuiSniperWeaponSelectionScreen, nGuiSquadLeader, nGuiTextButton, nGuiTextEntry, nGuiTextLabel, nGuiTextTable, nGuiTextView, nGuiToolTip, nGuiTrainingScreen, nGuiTrooper, nGuiVideoScreen, nGuiVideoTrainingScreen, nGuiWidget, nGuiWindow, nGuiXRangeScreen, nHdrSceneServer, nInputServer, nInsertionPoint, nIntersectServer, nLevelNode, nLightMapServer, nLightNode, nLodNode, nMRTSceneServer, nMapNode, nMaterialMap, nMaterialNode, nMemoryAnimation, nMesh2, nMeshArray, nMission, nMissionEntityNode, nNetNode, nNetServer2, nNpkFileServer, nOccluderNode, nOctree, nOpenALServer, nParticleEntityNode, nParticleServer, nParticleShapeNode, nPlayer, nRemoteServer, nResourceBundle, nResourceServer, nSFXServer, nSceneNode, nSceneServer, nSecurityServer, nSettings, nShadowCaster, nShadowServer, nShadowSkinShapeNode, nShapeNode, nSkinAnimator, nSkinShadowCaster, nSkinShapeNode, nSoundBuffer, nSoundNode, nSpeedTreeNode, nStaticNode, nStaticShadowCaster, nStaticTerrain, nStdSceneServer, nSwingShapeNode, nTransformCurveAnimator, nTransformNode, nUvAnimator, nVirtualEntityNode`
- **Client-Only Custom `n*` Classes (3):**
  `nAdServer, nD3D9RenderToTexture, nTclServer`
- **Server-Only Custom `n*` Classes (0):**
  ``

## 4. `/sys/servers/*` Runtime Object Tree (`RisingEagle.exe`)
- `/sys/servers/Terroctree`
- `/sys/servers/adserver`
- `/sys/servers/anim`
- `/sys/servers/armserver`
- `/sys/servers/audio`
- `/sys/servers/console`
- `/sys/servers/devsvr`
- `/sys/servers/eventserver`
- `/sys/servers/file2`
- `/sys/servers/gameserver`
- `/sys/servers/gamespyserver`
- `/sys/servers/gfx`
- `/sys/servers/guiserver`
- `/sys/servers/input`
- `/sys/servers/intersect`
- `/sys/servers/lightmapserver`
- `/sys/servers/netserver2`
- `/sys/servers/octree`
- `/sys/servers/particle`
- `/sys/servers/persist`
- `/sys/servers/physiq`
- `/sys/servers/remote`
- `/sys/servers/resource`
- `/sys/servers/scene`
- `/sys/servers/script`
- `/sys/servers/securityserver`
- `/sys/servers/sfxserver`
- `/sys/servers/shadow`
- `/sys/servers/time`
- `/sys/servers/variable`
- `/sys/servers/vdeo`

## 5. GameSpy & Network Blocker Map (Exact `.text` Code XREFs in `RisingEagle.exe`)
| String / Endpoint | String VA | `.text` Code XREFs (`push` / `mov`) |
| :--- | :--- | :--- |
| `%s.master.reagspy.com` | `0x00975590` | `0x004357DD` |
| `/sys/servers/gamespyserver` | `0x00973E20` | `0x004241DA` |
| `0CGameSpyLogoOpening` | `0x00990EB2` | _none direct_ |
| `?gpcm.reagspy.com` | `0x009EEED7` | _none direct_ |
| `D@Failed to log into GameSpy servers.` | `0x00990DEE` | _none direct_ |
| `ERROR: nGameSpyServer::Trigger(...): %d` | `0x00974598` | `0x0042A2CF` |
| `GameSpy HTTP Error: ` | `0x00974D70` | `0x0042DFF7` |
| `GameSpy WSLogin` | `0x00974A00` | `0x0042E142` |
| `GameSpyHTTP/1.0` | `0x00975BE0` | `0x0043D295` |
| `GameSpyLogo` | `0x00991C88` | `0x00601DA7` |
| `GameSpyLogo.isvalid()` | `0x00991C94` | `0x00601D38` |
| `MyRecordCallback Failed to log in to SAKE Error:%d.` | `0x009752C5` | _none direct_ |
| `MyRecordCallback::%s Failed to log in to SAKE Error:%d.` | `0x009752FD` | _none direct_ |
| `NatNegotiateCompleted: Got connected, remoteaddr: %s, remoteport: %d` | `0x009767A8` | `0x004468B5` |
| `NatNegotiateCompleted: Local game socket: %d` | `0x00976850` | `0x0044683D` |
| `NatNegotiateCompleted: nr_deadbeatpartner, Partner did not register with the NAT Negotiation Server.` | `0x00976740` | `0x004468CA` |
| `NatNegotiateCompleted: nr_inittimeout, Unable to communicate with NAT Negotiation Server.` | `0x009766E0` | `0x004468D1` |
| `NatNegotiateCompleted: nr_pingtimeout, Unable to communicate directly with partner.` | `0x00976688` | `0x004468D8` |
| `NatNegotiateCompleted: nr_unknownerror, NAT Negotiation server indicated an unknown error condition.` | `0x00976620` | `0x004468DF` |
| `NatNegotiateProgress: ns_connectping, Starting connection and pinging other machine.` | `0x009765C8` | `0x0044678A` |
| `NatNegotiateProgress: ns_initack, Init Packets Acknowledged.` | `0x00976588` | `0x0044679A` |
| `SOAPAction: "http://gamespy.net/AuthService/LoginUniqueNick"` | `0x00976398` | `0x004411B1` |
| `SOAPAction: "http://gamespy.net/competition/CreateSession"` | `0x00976018` | `0x004404A0` |
| `SOAPAction: "http://gamespy.net/competition/SetReportIntention"` | `0x00976088` | `0x00440657` |
| `SOAPAction: "http://gamespy.net/competition/SubmitReport"` | `0x009760EC` | `0x00440828` |
| `SOAPAction: "http://gamespy.net/sake/CreateRecord"` | `0x00977A74` | _none direct_ |
| `SOAPAction: "http://gamespy.net/sake/DeleteRecord"` | `0x00977994` | _none direct_ |
| `SOAPAction: "http://gamespy.net/sake/GetMyRecords"` | `0x00977CA8` | _none direct_ |
| `SOAPAction: "http://gamespy.net/sake/GetRandomRecords"` | `0x00977BA8` | _none direct_ |
| `SOAPAction: "http://gamespy.net/sake/GetRecordCount"` | `0x00977E28` | _none direct_ |
| `SOAPAction: "http://gamespy.net/sake/GetRecordLimit"` | `0x00977EA0` | _none direct_ |
| `SOAPAction: "http://gamespy.net/sake/GetSpecificRecords"` | `0x00977C2C` | _none direct_ |
| `SOAPAction: "http://gamespy.net/sake/RateRecord"` | `0x00977F10` | _none direct_ |
| `SOAPAction: "http://gamespy.net/sake/SearchForRecords"` | `0x00977D20` | _none direct_ |
| `SOAPAction: "http://gamespy.net/sake/UpdateRecord"` | `0x00977A04` | _none direct_ |
| `SakeCreateRecordsCallback` | `0x00975254` | `0x0042F8D5`, `0x00432BF8` |
| `SakeSearchForRecordCallback` | `0x009753D4` | `0x0043119A`, `0x0043120B`, `0x00432C21` |
| `SakeSearchMyRecordCallback` | `0x00975338` | `0x00430CEB`, `0x00430DF4`, `0x00432AEA` |
| `SakeStatisticsCallback` | `0x00975410` | `0x00431756`, `0x00432CC8` |
| `Software\GameSpy\GameSpy 3D\Registration` | `0x00975B5C` | `0x0043BF30`, `0x0043BFBA` |
| `\Rising Eagle\code\nebula2\src\sdkmodule\natnegotiation.cc` | `0x00976814` | `0x00446850` |
| `\Rising Eagle\code\nebula2\src\sdkmodule\ngamespyserver.cc` | `0x00974538` | `0x00429DA6` |
| `\Rising Eagle\code\nebula2\src\sdkmodule\sake.cc` | `0x009754CC` | `0x00432917` |
| `gsc="http://gamespy.net/competition/"` | `0x00975F30` | _none direct_ |
| `http://%s.auth.pubsvs.reagspy.com/AuthService/AuthService.asmx` | `0x00976270` | `0x00440FBE` |
| `http://%s.sake.reagspy.com/SakeStorageServer/StorageServer.asmx` | `0x00977928` | `0x00455EAF` |
| `m_bzSakeInitialized` | `0x00976494` | `0x00442567` |
| `nGameSpyServer` | `0x009742E0` | `0x00428EC7` |
| `natneg` | `0x009755E8` | `0x00435FCD` |
| `natneg1.reagspy.com` | `0x00975538` | `0x004338BF` |
| `natneg2.reagspy.com` | `0x00975524` | `0x004338DD` |
| `natneg3.reagspy.com` | `0x00975510` | `0x004338FB` |
| `ngamespyserver` | `0x0096E9F4` | `0x00402761`, `0x004241DF` |
| `nguiloginscreenGameSpyLogo` | `0x00991CAC` | `0x00601CD8` |
| `ns1="http://gamespy.net/AuthService/"` | `0x00976244` | _none direct_ |
| `ns1="http://gamespy.net/sake"` | `0x009777C4` | _none direct_ |
| `/sys/servers/Terroctree` | `0x0097D16C` | `0x004ACA4B` |
| `/sys/servers/adserver` | `0x00973DF0` | `0x00424266` |
| `/sys/servers/anim` | `0x00973F68` | `0x00423E0D` |
| `/sys/servers/armserver` | `0x00973E58` | `0x0042414C` |
| `/sys/servers/audio` | `0x00973EA4` | `0x00424079` |
| `/sys/servers/console` | `0x00986D1C` | `0x0052FA67` |
| `/sys/servers/devsvr` | `0x00973DDC` | `0x004242AE` |
| `/sys/servers/eventserver` | `0x00973E88` | `0x004240C0` |
| `/sys/servers/file2` | `0x0096EE28` | `0x00404E34`, `0x0050C390` |
| `/sys/servers/gameserver` | `0x00973E70` | `0x00424105` |
| `/sys/servers/gamespyserver` | `0x00973E20` | `0x004241DA` |
| `/sys/servers/gfx` | `0x009719E8` | `0x00423CCC`, `0x004D2857` |
| `/sys/servers/guiserver` | `0x00973F24` | `0x00423ED7` |
| `/sys/servers/input` | `0x00973FC0` | `0x00423D0D` |
| `/sys/servers/intersect` | `0x00973ED0` | `0x00423FED` |
| `/sys/servers/lightmapserver` | `0x00973DC0` | `0x004242F7` |
| `/sys/servers/netserver2` | `0x00973E08` | `0x00424221` |
| `/sys/servers/octree` | `0x00973EE8` | `0x00423FA8`, `0x0058EDD3`, `0x00598178`, `0x00822094` |
| `/sys/servers/particle` | `0x00973F50` | `0x00423E4E`, `0x0057917D` |
| `/sys/servers/persist` | `0x0096EEFC` | `0x00404E48` |
| `/sys/servers/physiq` | `0x00973EFC` | `0x00423F63`, `0x004D3504`, `0x004D371C`, `0x004D37CC`, `0x0052E5DC` |
| `/sys/servers/remote` | `0x0096EEE8` | `0x00404E5B` |
| `/sys/servers/resource` | `0x00973FA8` | `0x00423D4C`, `0x004B2AEB`, `0x0053D52E` |
| `/sys/servers/scene` | `0x00973F94` | `0x00423D8B` |
| `/sys/servers/script` | `0x0096F3EC` | `0x00406108`, `0x0040632B`, `0x00406527`, `0x00423C8B` |
| `/sys/servers/securityserver` | `0x00973E3C` | `0x00424193` |
| `/sys/servers/sfxserver` | `0x00973EB8` | `0x00424032` |
| `/sys/servers/shadow` | `0x00973F10` | `0x00423F1E` |
| `/sys/servers/time` | `0x0096EED4` | `0x00404E6F` |
| `/sys/servers/variable` | `0x00973F7C` | `0x00423DCC` |
| `/sys/servers/vdeo` | `0x00973F3C` | `0x00423E90` |

## 6. Stock `Nebula 2` Classes Matched in `RisingEagle.exe` (Open-Source on GitHub)
``

## 7. Embedded Original Source Paths (`RisingEagle.exe`)
| Source File Path | `.text` Code XREFs |
| :--- | :--- |
| `../../code/nebula2/inc\anim2/nanimation.h` | `0x00508420`, `0x005084AF` |
| `../../code/nebula2/inc\anim2/nanimationserver.h` | `0x00471A5E`, `0x004853B3`, `0x00486F86`, `0x00489210`, `0x0048DB81`, `0x0048DBB9` |
| `../../code/nebula2/inc\anim2/nanimclip.h` | `0x0050160C`, `0x00501624` |
| `../../code/nebula2/inc\anim2/nanimstate.h` | `0x005021C4`, `0x005891BA`, `0x005891D9`, `0x00589220`, `0x0058923F`, `0x00589331` |
| `../../code/nebula2/inc\audio3/naudioserver3.h` | `0x00428009`, `0x00470DCE`, `0x00470F44`, `0x0047115F`, `0x004747C1`, `0x00474B02` |
| `../../code/nebula2/inc\character/ncharacter2.h` | `0x0050387C`, `0x0058B848`, `0x0058CE5B` |
| `../../code/nebula2/inc\character/ncharskeleton.h` | `0x00503142` |
| `../../code/nebula2/inc\file/nnpktoc.h` | `0x00518989`, `0x00518D84`, `0x00590EB1`, `0x00591364`, `0x005913D3`, `0x005915D7` |
| `../../code/nebula2/inc\file/nnpktocentry.h` | `0x00518EEA`, `0x005911A3`, `0x00591280`, `0x0059213C`, `0x0059215C`, `0x005921B9` |
| `../../code/nebula2/inc\gfx2/ncamera2.h` | `0x0041EEB0` |
| `../../code/nebula2/inc\gfx2/nd3d9font.h` | `0x0041D766`, `0x0041DBF2`, `0x0041DEE7`, `0x0041E084`, `0x0041E29A` |
| `../../code/nebula2/inc\gfx2/nd3d9mesh.h` | `0x0041F48C`, `0x0041F4DC`, `0x0041F52C` |
| `../../code/nebula2/inc\gfx2/nd3d9texture.h` | `0x0041418C`, `0x004141DF`, `0x00414DF1`, `0x00414E39`, `0x00414ECC`, `0x004150AD` |
| `../../code/nebula2/inc\gfx2/ndisplaymode2.h` | `0x00590470` |
| `../../code/nebula2/inc\gfx2/nfontdesc.h` | `0x007C44CF`, `0x007C4628`, `0x007C4662` |
| `../../code/nebula2/inc\gfx2/ngfxserver2.h` | `0x00412D6E`, `0x00412F52`, `0x0041383B`, `0x00413B55`, `0x00414326`, `0x00414D24` |
| `../../code/nebula2/inc\gfx2/nmesh2.h` | `0x0041A45E`, `0x00507293`, `0x00508277`, `0x00510444`, `0x00510463`, `0x005132E3` |
| `../../code/nebula2/inc\gfx2/nmeshloader.h` | `0x0051379F`, `0x005137BD`, `0x005137DB`, `0x00513895` |
| `../../code/nebula2/inc\gfx2/nn3d2loader.h` | `0x005139A2`, `0x005139BE`, `0x005139EA`, `0x00513A26`, `0x00513A6B`, `0x00513AAF` |
| `../../code/nebula2/inc\gfx2/nnvx2loader.h` | `0x005142D9`, `0x005142F7`, `0x00514320`, `0x00514347`, `0x005143BA`, `0x0051444A` |
| `../../code/nebula2/inc\gfx2/nshaderarg.h` | `0x00415AD1` |
| `../../code/nebula2/inc\gfx2/nshaderparams.h` | `0x00416092`, `0x00416F96`, `0x00417C20`, `0x00417C4B`, `0x00417EAC`, `0x0050066A` |
| `../../code/nebula2/inc\gui/nguicanvas.h` | `0x0063D2BC`, `0x0063D2DD` |
| `../../code/nebula2/inc\gui/nguidragbox.h` | `0x007E6DE6` |
| `../../code/nebula2/inc\gui/nguievent.h` | `0x005FC861` |
| `../../code/nebula2/inc\gui/nguiformlayout.h` | `0x007E66DD` |
| `../../code/nebula2/inc\gui/nguiserver.h` | `0x00410BDE`, `0x004114A8`, `0x004114E0`, `0x00411A74`, `0x00412B6D`, `0x00412BA5` |
| `../../code/nebula2/inc\gui/nguiskin.h` | `0x007EA797`, `0x007EA897`, `0x007EA9A6`, `0x007EAA56`, `0x007EAB06`, `0x007EAC02` |
| `../../code/nebula2/inc\gui/nguitextlabel.h` | `0x005CF111`, `0x005CF969`, `0x0077790D`, `0x00777C5B`, `0x0078BC3D`, `0x0078BF8B` |
| `../../code/nebula2/inc\gui/nguitextview.h` | `0x0066E464`, `0x0066E5B4`, `0x0066E654` |
| `../../code/nebula2/inc\gui/nguiwidget.h` | `0x00670901`, `0x006B2E42`, `0x0071A4EC`, `0x0071A60C`, `0x007E7286` |
| `../../code/nebula2/inc\input/ninputserver.h` | `0x0046A61E`, `0x004D17E1`, `0x0052F4F2`, `0x0052F534`, `0x005C1A11`, `0x00615BF9` |
| `../../code/nebula2/inc\input/ninputstate.h` | `0x0052E9B6`, `0x0052EA10`, `0x00599F9C` |
| `../../code/nebula2/inc\intersect/nintersectserver.h` | `0x00410C0E`, `0x00411AEB`, `0x00411B0A`, `0x004126EE`, `0x0041271C`, `0x00426B5E` |
| `../../code/nebula2/inc\kernel/narg.h` | `0x00402301`, `0x00403F53`, `0x004052BD`, `0x004052EE`, `0x00405729`, `0x004068FD` |
| `../../code/nebula2/inc\kernel/nclass.h` | `0x00404B5F` |
| `../../code/nebula2/inc\kernel/ncmd.h` | `0x0040B9BB`, `0x0040BA33`, `0x0040BAAE`, `0x0040BB1E`, `0x0040BB8E`, `0x0040BBF6` |
| `../../code/nebula2/inc\kernel/nevent.h` | `0x0040C367`, `0x0041081C`, `0x00410841`, `0x00410866`, `0x0041088B` |
| `../../code/nebula2/inc\kernel/nfileserver2.h` | `0x0040B1CB`, `0x0040B276`, `0x0040B3CD`, `0x0040B43D`, `0x0040B4EC`, `0x0040DF2D` |
| `../../code/nebula2/inc\kernel/nipcbuffer.h` | `0x00410AE9` |
| `../../code/nebula2/inc\kernel/nkernelserver.h` | `0x00424364` |
| `../../code/nebula2/inc\kernel/nref.h` | `0x004073BC`, `0x0040747F`, `0x00407583`, `0x004077AA`, `0x004079E4`, `0x004080E8` |
| `../../code/nebula2/inc\kernel/nrefcounted.h` | `0x0040519C`, `0x004054B1`, `0x00406BED`, `0x00406C29`, `0x00408AB5`, `0x00408B33` |
| `../../code/nebula2/inc\kernel/nroot.h` | `0x004040A1` |
| `../../code/nebula2/inc\kernel/nshell32wrapper.h` | `0x00408492` |
| `../../code/nebula2/inc\kernel/ntimeserver.h` | `0x00422DEB`, `0x00423311`, `0x00424D8A`, `0x00424DEC`, `0x00424E4D`, `0x00426071` |
| `../../code/nebula2/inc\map/mapblock.h` | `0x00542C12`, `0x00542C75` |
| `../../code/nebula2/inc\mathlib/vector3envelopecurve.h` | `0x00578B26`, `0x00578B4B` |
| `../../code/nebula2/inc\misc/nconserver.h` | `0x00426C4A`, `0x007CB3EB` |
| `../../code/nebula2/inc\misc/noctree.h` | `0x0049EA17`, `0x0052583F`, `0x0052585C`, `0x00525A98`, `0x007F1569` |
| `../../code/nebula2/inc\misc/nwatched.h` | `0x0041B5D7` |
| `../../code/nebula2/inc\particle/nparticleemitter.h` | `0x004F1AC2`, `0x004F1ADD` |
| `../../code/nebula2/inc\particle/nparticleserver.h` | `0x004E3D74`, `0x004ECB83`, `0x00567DD8`, `0x00578DCB`, `0x00578E4B`, `0x00578EC2` |
| `../../code/nebula2/inc\physiq/nphysiqueserver.h` | `0x00471A02`, `0x00471A2E`, `0x0049B3C4`, `0x0049B70B`, `0x0049B92F`, `0x004AF86E` |
| `../../code/nebula2/inc\scene/nabstractshadernode.h` | `0x004D48A2`, `0x004D48E2`, `0x004D4922`, `0x004DFBCD`, `0x004DFC6D`, `0x004DFD0D` |
| `../../code/nebula2/inc\scene/nanimator.h` | `0x0058D0E3` |
| `../../code/nebula2/inc\scene/nmaterialnode.h` | `0x004FA8C1`, `0x0057D80E` |
| `../../code/nebula2/inc\scene/noccludernode.h` | `0x0058403B`, `0x00598236`, `0x005982E3`, `0x00598405`, `0x00598468`, `0x0059851D` |
| `../../code/nebula2/inc\scene/nrendercontext.h` | `0x00423C11` |
| `../../code/nebula2/inc\scene/nscenenode.h` | `0x004DE565`, `0x0059442D` |
| `../../code/nebula2/inc\scene/nsceneserver.h` | `0x00412D9E`, `0x0041C50F`, `0x0041CE70`, `0x0041FB4A`, `0x0041FB8D`, `0x00424C94` |
| `../../code/nebula2/inc\scene/nuvanimator.h` | `0x00580992`, `0x00580A12`, `0x00580A92`, `0x00580B64`, `0x00580C24`, `0x00580CE7` |
| `../../code/nebula2/inc\sdkmodule/nadserver.h` | `0x00410CCE`, `0x004124ED`, `0x0041C4E3`, `0x0041CE44`, `0x004B1DCB`, `0x004B224C` |
| `../../code/nebula2/inc\shadow/nskinshadowcaster.h` | `0x005076CF` |
| `../../code/nebula2/inc\shadow/nstaticshadowcaster.h` | `0x00506C3F` |
| `../../code/nebula2/inc\tools/nmeshbuilder.h` | `0x009506B1` |
| `../../code/nebula2/inc\util/narray.h` | `0x0040856D`, `0x0040879A`, `0x004087DC`, `0x00408966`, `0x004099DE`, `0x00409A39` |
| `../../code/nebula2/inc\util/narray2.h` | `0x004D813D`, `0x004D815B`, `0x0054BF3E`, `0x0054BF62`, `0x0054DB2D`, `0x0054DB4B` |
| `../../code/nebula2/inc\util/ndie.h` | `0x0050211F` |
| `../../code/nebula2/inc\util/neditline.h` | `0x005EE831`, `0x005EEB3B`, `0x005EF1E7`, `0x005EFC39` |
| `../../code/nebula2/inc\util/nfixedarray.h` | `0x004F359C`, `0x004F35DC`, `0x004F4924`, `0x004F4986`, `0x004F49F4`, `0x004F4A60` |
| `../../code/nebula2/inc\util/nhashlist.h` | `0x00404A45`, `0x00409E1F`, `0x0054195D`, `0x00541BDE`, `0x005425DA`, `0x00591235` |
| `../../code/nebula2/inc\util/nhashnode.h` | `0x0040CBC2` |
| `../../code/nebula2/inc\util/nkeyarray.h` | `0x00409F00`, `0x00409F1B`, `0x00409F9D`, `0x0040A138`, `0x0040A342`, `0x0040A371` |
| `../../code/nebula2/inc\util/nlinebuffer.h` | `0x0040AD71`, `0x0040AE64`, `0x0040AEA6`, `0x0040AFFD`, `0x0040B01C`, `0x00531206` |
| `../../code/nebula2/inc\util/nlist.h` | `0x00404B2E`, `0x00405118`, `0x00405FFA`, `0x00409865`, `0x00409880`, `0x0040A5D6` |
| `../../code/nebula2/inc\util/nnode.h` | `0x00401A20`, `0x00403CAA`, `0x00403CE4`, `0x00403D00`, `0x00403D42`, `0x00403D5E` |
| `../../code/nebula2/inc\util/npathstring.h` | `0x00412C21` |
| `../../code/nebula2/inc\util/nqueuelist.h` | `0x0048E20C`, `0x0048E29E`, `0x0049338A`, `0x00493DA9`, `0x00493F41`, `0x004945EC` |
| `../../code/nebula2/inc\util/nstack.h` | `0x0040C812`, `0x0040C905`, `0x0040CB57` |
| `../../code/nebula2/inc\util/nstring.h` | `0x00401053`, `0x00401171`, `0x00401271`, `0x004051F6`, `0x00405CBD`, `0x00406781` |
| `../../code/nebula2/inc\util/nstringw.h` | `0x0041D533`, `0x005173BE`, `0x00517843`, `0x00517891`, `0x005178F4`, `0x00517954` |
| `../../code/nebula2/inc\util/nstrlist.h` | `0x00403DDB` |
| `../../code/nebula2/inc\variable/nvariable.h` | `0x00422CCB`, `0x00422D05`, `0x00422D6D`, `0x00422DAE`, `0x004261D6`, `0x004719CE` |
| `../../code/nebula2/inc\variable/nvariableserver.h` | `0x00473188`, `0x00484262`, `0x00488705`, `0x0049A623`, `0x004F0637`, `0x004F066A` |
| `../../code/nebula2/inc\video/nvideoserver.h` | `0x008078F9` |
| `.eBC:\Rising Eagle\code\nebula2\inc\gfx2/ngfxserver2.h` | _none direct_ |
| `5\Rising Eagle\code\nebula2\src\scene\noccludernode_main.cc` | _none direct_ |
| `>\Rising Eagle\code\nebula2\src\scene\ntransformnode_main.cc` | _none direct_ |
| `A../../code/nebula2/inc\shadow/nshadowserver.h` | _none direct_ |
| `C:\Rising Eagle\code\nebula2\inc\kernel/nfileserver2.h` | `0x005544F0` |
| `C:\Rising Eagle\code\nebula2\inc\tools/nmeshbuilder.h` | `0x00551D46` |
| `C:\Rising Eagle\code\nebula2\inc\util/narray.h` | `0x00554195`, `0x005541D5`, `0x0055433F` |
| `\Rising Eagle\code\nebula2\src\anim2\nanimationserver_main.cc` | `0x00533A5E`, `0x005341E7`, `0x00535BB5`, `0x005372B8`, `0x005376C5`, `0x00537768` |
| `\Rising Eagle\code\nebula2\src\anim2\nmemoryanimation_main.cc` | `0x00509547`, `0x00509576`, `0x005096B2`, `0x0050974E`, `0x005097BB`, `0x00509896` |
| `\Rising Eagle\code\nebula2\src\audio3\naudioserver3_main.cc` | `0x00532516`, `0x00532622`, `0x0053265C`, `0x0053268C`, `0x005326BC`, `0x005326D7` |
| `\Rising Eagle\code\nebula2\src\character\ncharacter2.cc` | `0x00589AFF`, `0x00589B1A`, `0x0058A23E`, `0x0058A83E`, `0x0058AD5D`, `0x0058BC58` |
| `\Rising Eagle\code\nebula2\src\character\ncharskinrenderer.cc` | `0x00574C2C`, `0x00574C70`, `0x00574CDA`, `0x00574D00`, `0x00574D59` |
| `\Rising Eagle\code\nebula2\src\crowd\adentitynode_main.cc` | `0x004B1E0F`, `0x004B1E42`, `0x004B2182`, `0x004B2C8C` |
| `\Rising Eagle\code\nebula2\src\crowd\airburst_main.cc` | `0x00477554`, `0x004778A4`, `0x004778F3` |
| `\Rising Eagle\code\nebula2\src\crowd\armory_main.cc` | `0x004B96C8`, `0x004B977F`, `0x004B981E` |
| `\Rising Eagle\code\nebula2\src\crowd\battlehacker_main.cc` | `0x0046A6F7` |
| `\Rising Eagle\code\nebula2\src\crowd\grenade_main.cc` | `0x00477064` |
| `\Rising Eagle\code\nebula2\src\crowd\ndynamicnode_main.cc` | `0x004AF932`, `0x004AF9E2`, `0x004AFA1F`, `0x004AFA53`, `0x004AFAB2`, `0x004AFAF2` |
| `\Rising Eagle\code\nebula2\src\crowd\nstaticnode_main.cc` | `0x004AEC65`, `0x004AEEBB`, `0x004AEED7` |
| `\Rising Eagle\code\nebula2\src\crowd\nvirtualentitynode_main.cc` | `0x004B41DE`, `0x004B429B`, `0x004B4472` |
| `\Rising Eagle\code\nebula2\src\crowd\soldier_main.cc` | `0x0049042F`, `0x00490490`, `0x004928EC`, `0x00495C1C`, `0x00496E23`, `0x00497156` |
| `\Rising Eagle\code\nebula2\src\crowd\spidercharge_main.cc` | `0x00472BC4` |
| `\Rising Eagle\code\nebula2\src\crowd\support_main.cc` | `0x00471244` |
| `\Rising Eagle\code\nebula2\src\crowd\terrainnode_compile.cc` | `0x004C4A2C` |
| `\Rising Eagle\code\nebula2\src\crowd\terrainnode_main.cc` | `0x0049F04A`, `0x0049F1BA`, `0x0049F582`, `0x0049F5A1`, `0x0049F60A`, `0x0049F631` |
| `\Rising Eagle\code\nebula2\src\crowd\terrainnode_paint.cc` | `0x004C5AF5`, `0x004C5B6B`, `0x004C5BD9`, `0x004C5C41`, `0x004C6EA4`, `0x004C6EFE` |
| `\Rising Eagle\code\nebula2\src\crowd\turret_main.cc` | `0x00478DE7`, `0x0047A783`, `0x0047A90D`, `0x0047BB44`, `0x0047C69C`, `0x0047C752` |
| `\Rising Eagle\code\nebula2\src\crowd\victorypoint_main.cc` | `0x00477F49`, `0x00477F67` |
| `\Rising Eagle\code\nebula2\src\crowd\weapon_cmds.cc` | `0x004BC6DF`, `0x004BC82E`, `0x004BC99F`, `0x004BC9EB`, `0x004BCAAB`, `0x004BCB4B` |
| `\Rising Eagle\code\nebula2\src\crowd\weapon_main.cc` | `0x00488615`, `0x0048864A`, `0x0048867F`, `0x004886B4`, `0x004886E9` |
| `\Rising Eagle\code\nebula2\src\devsvr\ndevsvr_dan.cc` | `0x0059A3A2` |
| `\Rising Eagle\code\nebula2\src\devsvr\ndevsvr_vic.cc` | `0x0053B1EB`, `0x0053B48B`, `0x0053BC1B`, `0x0053C87D`, `0x0053E39B`, `0x0053F0DF` |
| `\Rising Eagle\code\nebula2\src\file\nnpkdirectory.cc` | `0x0059233F`, `0x00592409`, `0x0059246C`, `0x005924B2`, `0x005924D3`, `0x00592552` |
| `\Rising Eagle\code\nebula2\src\file\nnpkfile.cc` | `0x00591BE2`, `0x00591C00`, `0x00591C1C`, `0x00591D4F`, `0x00591DB8`, `0x00591DD3` |
| `\Rising Eagle\code\nebula2\src\file\nnpkfileserver_main.cc` | `0x00518A7B`, `0x00518B05`, `0x00518B33`, `0x00518BE0`, `0x0051902F`, `0x00519191` |
| `\Rising Eagle\code\nebula2\src\file\nnpkfilewrapper.cc` | `0x00590F00`, `0x00590F25`, `0x00590F4A`, `0x0059100F`, `0x00591034`, `0x00591062` |
| `\Rising Eagle\code\nebula2\src\frontline\crc.cc` | `0x0083BF30`, `0x0083BFC2`, `0x0083C1E3`, `0x0083C274` |
| `\Rising Eagle\code\nebula2\src\frontline\crypt_blowfish.cc` | `0x0084575D` |
| `\Rising Eagle\code\nebula2\src\frontline\flsbatchnode_main.cc` | `0x007EBDF2`, `0x007EC459`, `0x007EDEDC`, `0x007EDF39`, `0x007EDFD8` |
| `\Rising Eagle\code\nebula2\src\frontline\flsoptimalskinrenderer_main.cc` | `0x007F3D76`, `0x007F3D98`, `0x007F5169`, `0x007F6273`, `0x007F8872`, `0x007F8B11` |
| `\Rising Eagle\code\nebula2\src\frontline\nfsm_main.cc` | `0x007FC50C`, `0x007FC9A5`, `0x007FCF44` |
| `\Rising Eagle\code\nebula2\src\frontline\ngameserver_main.cc` | `0x0080A47F`, `0x0080D9C5`, `0x0080DCF4`, `0x0080DD58`, `0x0080F221`, `0x0080F4B3` |
| `\Rising Eagle\code\nebula2\src\frontline\ngeometryplaner.cc` | `0x0084B7EB` |
| `\Rising Eagle\code\nebula2\src\frontline\nlightmaploader.cc` | `0x0083C408`, `0x0083C4DC`, `0x0083C4F9`, `0x0083C51C` |
| `\Rising Eagle\code\nebula2\src\frontline\nlightmapserver_main.cc` | `0x0083B59E` |
| `\Rising Eagle\code\nebula2\src\frontline\nsettings_main.cc` | `0x0080766F`, `0x00807A2F`, `0x00807BEF`, `0x00807C4F`, `0x00807CAF`, `0x00807D0F` |
| `\Rising Eagle\code\nebula2\src\frontline\nsfxserver_main.cc` | `0x0080021D`, `0x00800243`, `0x0080054A`, `0x00800633`, `0x008006F5`, `0x00800FD3` |
| `\Rising Eagle\code\nebula2\src\frontline\nsoundbuffer.cc` | `0x007FE501` |
| `\Rising Eagle\code\nebula2\src\frontline\nsoundmanager.cc` | `0x0083AB17`, `0x0083AB85` |
| `\Rising Eagle\code\nebula2\src\frontline\nsoundnode_main.cc` | `0x007F0172` |
| `\Rising Eagle\code\nebula2\src\gfx2\nd3d9font_main.cc` | `0x00419F61`, `0x00419F7F`, `0x0041A060`, `0x0041A18E`, `0x0041A1A4`, `0x0041A233` |
| `\Rising Eagle\code\nebula2\src\gfx2\nd3d9mesh_main.cc` | `0x00419242`, `0x00419263`, `0x00419284`, `0x004192E3`, `0x00419392`, `0x004193A8` |
| `\Rising Eagle\code\nebula2\src\gfx2\nd3d9mesharray_main.cc` | `0x00418CA7`, `0x00418F53`, `0x00418F66` |
| `\Rising Eagle\code\nebula2\src\gfx2\nd3d9rendertotexture_main.cc` | `0x00418503`, `0x004185E5`, `0x00418742`, `0x0041897B` |
| `\Rising Eagle\code\nebula2\src\gfx2\nd3d9server_device.cc` | `0x00410D05`, `0x00410D94`, `0x00410DF1`, `0x00410FF8`, `0x004110BB`, `0x004112EC` |
| `\Rising Eagle\code\nebula2\src\gfx2\nd3d9server_lines.cc` | `0x0042244F`, `0x00422483`, `0x004224A0`, `0x004224BC`, `0x004224D7`, `0x004224F5` |
| `\Rising Eagle\code\nebula2\src\gfx2\nd3d9server_main.cc` | `0x0041A51F`, `0x0041A572`, `0x0041A593`, `0x0041A5DF`, `0x0041A704`, `0x0041A894` |
| `\Rising Eagle\code\nebula2\src\gfx2\nd3d9server_profile.cc` | `0x0041D09D` |
| `\Rising Eagle\code\nebula2\src\gfx2\nd3d9server_render.cc` | `0x0041F1C2`, `0x0041F1DF`, `0x0041F200`, `0x0041F232`, `0x0041F289`, `0x0041F2CB` |
| `\Rising Eagle\code\nebula2\src\gfx2\nd3d9server_resource.cc` | `0x0041C387`, `0x0041C798`, `0x0041C87D`, `0x0041C891`, `0x0041C8D4`, `0x0041C8E8` |
| `\Rising Eagle\code\nebula2\src\gfx2\nd3d9server_shapes.cc` | `0x004222F2`, `0x00422325`, `0x00422340`, `0x004223DE` |
| `\Rising Eagle\code\nebula2\src\gfx2\nd3d9server_text.cc` | `0x0041D713`, `0x0041D9C3`, `0x0041DC13`, `0x0041DC96`, `0x0041DF08`, `0x0041DF86` |
| `\Rising Eagle\code\nebula2\src\gfx2\nd3d9shader_main.cc` | `0x00415B66`, `0x00415BB9`, `0x00415BEC`, `0x00415C53`, `0x00415CA2`, `0x00415CE2` |
| `\Rising Eagle\code\nebula2\src\gfx2\nd3d9surface.cc` | `0x0041BEE2`, `0x0041BF4F`, `0x0041BFC5`, `0x0041BFF2`, `0x0041C020`, `0x0041C07F` |
| `\Rising Eagle\code\nebula2\src\gfx2\nd3d9texture_main.cc` | `0x00412E01`, `0x00412E21`, `0x00412E4A`, `0x00412EAF`, `0x00412ED0`, `0x00412EF1` |
| `\Rising Eagle\code\nebula2\src\gfx2\nd3d9windowhandler.cc` | `0x0042271E`, `0x0042276F`, `0x0042280F`, `0x0042286F`, `0x0042291F` |
| `\Rising Eagle\code\nebula2\src\gfx2\ndynamicindexmesh.cc` | `0x009655B9` |
| `\Rising Eagle\code\nebula2\src\gfx2\ndynamicmesh.cc` | `0x0054619F`, `0x00546251`, `0x0054631F`, `0x005463C1`, `0x00546470`, `0x005469C2` |
| `\Rising Eagle\code\nebula2\src\gfx2\ndynamicshadermesh.cc` | `0x0058FE1C`, `0x0058FE90`, `0x0058FFC7`, `0x00590264`, `0x0059038E` |
| `\Rising Eagle\code\nebula2\src\gfx2\ngfxserver2_main.cc` | `0x00516C8F`, `0x00516CBF`, `0x00516CEF`, `0x00516D2F`, `0x00516D5C`, `0x00516DC7` |
| `\Rising Eagle\code\nebula2\src\gfx2\ninstancestream_main.cc` | `0x00515E52`, `0x00515E6E`, `0x00515E8C`, `0x00515ECE`, `0x00515F0F`, `0x00515F54` |
| `\Rising Eagle\code\nebula2\src\gfx2\nmesh2_fls.cc` | `0x00544F8D`, `0x00544FA8`, `0x00544FC3`, `0x0054502D`, `0x0054504E`, `0x005450EA` |
| `\Rising Eagle\code\nebula2\src\gfx2\nmesh2_main.cc` | `0x00513222`, `0x00513252`, `0x00513273`, `0x005132A4`, `0x005134EE`, `0x0051352E` |
| `\Rising Eagle\code\nebula2\src\gfx2\nmesharray_main.cc` | `0x00512CC0` |
| `\Rising Eagle\code\nebula2\src\gfx2\nmousecursor.cc` | `0x0053948C`, `0x00539651`, `0x0053969E` |
| `\Rising Eagle\code\nebula2\src\gfx2\nshaderstate.cc` | `0x00541083`, `0x005410B1` |
| `\Rising Eagle\code\nebula2\src\gfx2\nwin32windowhandler.cc` | `0x00539862`, `0x00539883`, `0x005398AE`, `0x00539932`, `0x00539953`, `0x00539974` |
| `\Rising Eagle\code\nebula2\src\gfx2\nwireframerenderer.cc` | `0x005497E3`, `0x005499E2`, `0x0054A578`, `0x0054A598`, `0x0054A750`, `0x0054A8B8` |
| `\Rising Eagle\code\nebula2\src\gui\nguiabe_main.cc` | `0x005E59C2`, `0x005E9510`, `0x005E9743`, `0x005E98E0`, `0x005E9A79`, `0x005E9D03` |
| `\Rising Eagle\code\nebula2\src\gui\nguiabeweaponselectionscreen_main.cc` | `0x007BD2AC`, `0x007BD454`, `0x007BD74D`, `0x007BDA4E`, `0x007BDD4A`, `0x007BE054` |
| `\Rising Eagle\code\nebula2\src\gui\nguiaudioscreen_main.cc` | `0x007B3CA7`, `0x007B3E55`, `0x007B4159`, `0x007B445D`, `0x007B4784`, `0x007B4B20` |
| `\Rising Eagle\code\nebula2\src\gui\nguibasehudcomponents_main.cc` | `0x00631FC7`, `0x0064049C`, `0x00641396`, `0x00641608`, `0x0064276B`, `0x00642EAC` |
| `\Rising Eagle\code\nebula2\src\gui\nguibattlehacker_main.cc` | `0x005CCA5A`, `0x005CCB1F`, `0x005CCBE4`, `0x005CCCD7`, `0x005CCE41`, `0x005CCF7F` |
| `\Rising Eagle\code\nebula2\src\gui\nguibattlemapscreen_main.cc` | `0x007A8FAC`, `0x007A9167`, `0x007A92E4`, `0x007A95AC`, `0x007A9740`, `0x007A9A0B` |
| `\Rising Eagle\code\nebula2\src\gui\nguibriefingscreen_main.cc` | `0x007A187F`, `0x007A19FB`, `0x007A1C47`, `0x007A1DC3`, `0x007A200F`, `0x007A225B` |
| `\Rising Eagle\code\nebula2\src\gui\nguibrush.cc` | `0x007E625C`, `0x007E633B` |
| `\Rising Eagle\code\nebula2\src\gui\nguicanvas_main.cc` | `0x007DC83F`, `0x007DC85D`, `0x007DCEFE`, `0x007DD5F0` |
| `\Rising Eagle\code\nebula2\src\gui\nguiclientwindow_main.cc` | `0x00607A31`, `0x00607AD4`, `0x00607E80`, `0x00608243`, `0x00608299`, `0x006082EF` |
| `\Rising Eagle\code\nebula2\src\gui\nguicombobox_main.cc` | `0x0079D9BE`, `0x0079DC64`, `0x0079DDE4`, `0x0079E440`, `0x0079E75A` |
| `\Rising Eagle\code\nebula2\src\gui\nguicommandmenu_main.cc` | `0x0079A4F7`, `0x0079A58E`, `0x0079A650`, `0x0079A76E`, `0x0079B1B6`, `0x0079B3B8` |
| `\Rising Eagle\code\nebula2\src\gui\nguicontrolscommonscreen_main.cc` | `0x0078BB5A`, `0x0078BE5D`, `0x0078E869`, `0x00791C6A`, `0x00792943`, `0x00794255` |
| `\Rising Eagle\code\nebula2\src\gui\nguicontrolsscreen_main.cc` | `0x007859EF`, `0x00785BBB`, `0x00785D77`, `0x00785F33`, `0x007860EF`, `0x007862B7` |
| `\Rising Eagle\code\nebula2\src\gui\nguicontrolsspeceficscreen_main.cc` | `0x0077782A`, `0x00777B2D`, `0x0077A384` |
| `\Rising Eagle\code\nebula2\src\gui\nguicreatenewaccountscreen_main.cc` | `0x0076DBB4`, `0x0076DCD3`, `0x0076DDF2`, `0x0076DF24`, `0x0076E0C4`, `0x0076E200` |
| `\Rising Eagle\code\nebula2\src\gui\nguicreditsscreen_main.cc` | `0x00766019`, `0x0076613E`, `0x00766279` |
| `\Rising Eagle\code\nebula2\src\gui\nguideployorderofbattlescreen_main.cc` | `0x007640C9`, `0x007643AE`, `0x0076470F`, `0x00764A87`, `0x00764D75`, `0x0076505C` |
| `\Rising Eagle\code\nebula2\src\gui\nguideployscreen_main.cc` | `0x007625F0`, `0x0076272F`, `0x00762872`, `0x007629AF`, `0x00762B4E`, `0x00762CAA` |
| `\Rising Eagle\code\nebula2\src\gui\nguidisconnectserverscreen_main.cc` | `0x0075C66B`, `0x0075C81B`, `0x0075C93C`, `0x0075CA8B`, `0x0075CBAC`, `0x0075CCFB` |
| `\Rising Eagle\code\nebula2\src\gui\nguidragbox_main.cc` | `0x007DC3C5` |
| `\Rising Eagle\code\nebula2\src\gui\nguiformlayout_cmds.cc` | `0x007E68DD`, `0x007E6AD2`, `0x007E6B04`, `0x007E6CAD` |
| `\Rising Eagle\code\nebula2\src\gui\nguiformlayout_main.cc` | `0x007D832B`, `0x007D867F`, `0x007D8717`, `0x007D88B5`, `0x007D8930`, `0x007D8A15` |
| `\Rising Eagle\code\nebula2\src\gui\nguigamesettingsabescreen_main.cc` | `0x00756ACA`, `0x00756BF2`, `0x00756D31`, `0x00756F4C`, `0x00757273`, `0x0075759D` |
| `\Rising Eagle\code\nebula2\src\gui\nguigamesettingsdronescreen_main.cc` | `0x0074E6BC`, `0x0074E8A9`, `0x0074EB16`, `0x0074ED83`, `0x0074F033`, `0x0074F24B` |
| `\Rising Eagle\code\nebula2\src\gui\nguigamesettingsscreen_main.cc` | `0x0074B785`, `0x0074B84B`, `0x0074B9D9`, `0x0074BB6F`, `0x0074BD13`, `0x0074BE96` |
| `\Rising Eagle\code\nebula2\src\gui\nguigamesettingstroopersscreen_main.cc` | `0x0074403D`, `0x0074415B`, `0x0074426C`, `0x0074437C`, `0x007446A3`, `0x007449CD` |
| `\Rising Eagle\code\nebula2\src\gui\nguihistoryscreen_main.cc` | `0x0073B69E`, `0x0073B838`, `0x0073BB0B`, `0x0073BD79`, `0x0073BEA0`, `0x0073C16E` |
| `\Rising Eagle\code\nebula2\src\gui\nguihostscreen_main.cc` | `0x007388E7`, `0x00738A18`, `0x00738BB7`, `0x00738CEE`, `0x00738E31`, `0x00738EC0` |
| `\Rising Eagle\code\nebula2\src\gui\nguiinternetgamescreen_main.cc` | `0x0072E2C4`, `0x0072E492`, `0x0072E8CB`, `0x0072E9F7`, `0x0072ECF0`, `0x0072EE61` |
| `\Rising Eagle\code\nebula2\src\gui\nguileaderboardsscreen_main.cc` | `0x0071FB91`, `0x0071FD7F`, `0x0072026D`, `0x00720476`, `0x0072073D`, `0x00720854` |
| `\Rising Eagle\code\nebula2\src\gui\nguiloadwindow_main.cc` | `0x0071D5E2`, `0x0071D733` |
| `\Rising Eagle\code\nebula2\src\gui\nguiloginscreen_main.cc` | `0x005F8178`, `0x00601AE8`, `0x00601BEB`, `0x00601D33`, `0x00601E7F`, `0x0060228D` |
| `\Rising Eagle\code\nebula2\src\gui\nguimedalsscreen_main.cc` | `0x0071B05D`, `0x0071B38D`, `0x0071B54E`, `0x0071B709`, `0x0071B8CF` |
| `\Rising Eagle\code\nebula2\src\gui\nguimessagebox2_main.cc` | `0x005F12C7`, `0x005F131D`, `0x005F1373`, `0x005F161D`, `0x005F16D9`, `0x005F179A` |
| `\Rising Eagle\code\nebula2\src\gui\nguimessagebox_main.cc` | `0x005CF547`, `0x005CF59D`, `0x005CF5F3`, `0x005CF649`, `0x005CF82F`, `0x005CF8FD` |
| `\Rising Eagle\code\nebula2\src\gui\nguimissionpreperationscreen_main.cc` | `0x0070CADC`, `0x0070CC1C`, `0x0070CD60`, `0x0070CE9E`, `0x0070D03E`, `0x0070D16C` |
| `\Rising Eagle\code\nebula2\src\gui\nguimultilinetextentry_main.cc` | `0x007D686C` |
| `\Rising Eagle\code\nebula2\src\gui\nguioptionsscreen_main.cc` | `0x00708C27`, `0x00708D6A`, `0x00708EAB`, `0x00708FEC`, `0x0070912D`, `0x0070926D` |
| `\Rising Eagle\code\nebula2\src\gui\nguiorderofbattlescreen_main.cc` | `0x006FDB7E`, `0x006FDCEB`, `0x006FDE58`, `0x006FDF8A`, `0x006FE0CE`, `0x006FE20A` |
| `\Rising Eagle\code\nebula2\src\gui\nguipersonalinfoscreen_main.cc` | `0x006EB992`, `0x006EBB15`, `0x006EBDE3`, `0x006EC026`, `0x006EC2F5`, `0x006EC53A` |
| `\Rising Eagle\code\nebula2\src\gui\nguipersonalprofilescreen_main.cc` | `0x006E4708`, `0x006E484A`, `0x006E4998`, `0x006E4ADE`, `0x006E4C30`, `0x006E4D9A` |
| `\Rising Eagle\code\nebula2\src\gui\nguiplatoonleader_main.cc` | `0x005C2F81`, `0x005C3177`, `0x005C357A`, `0x005C3761`, `0x005C3A24`, `0x005C3C84` |
| `\Rising Eagle\code\nebula2\src\gui\nguiprogressbar_main.cc` | `0x006E2DDB`, `0x006E2F2D` |
| `\Rising Eagle\code\nebula2\src\gui\nguipublicprofilescreen_main.cc` | `0x006DBE4B`, `0x006DC04F`, `0x006DC34E`, `0x006DC4AB`, `0x006DC6B8`, `0x006DC8C6` |
| `\Rising Eagle\code\nebula2\src\gui\nguiqualificationsscreen_main.cc` | `0x006CDD11`, `0x006CDE44`, `0x006CDF77`, `0x006CE0AE`, `0x006CE1E1`, `0x006CE314` |
| `\Rising Eagle\code\nebula2\src\gui\nguiresource.cc` | `0x007E2B9F`, `0x007E2C16`, `0x007E2C3F` |
| `\Rising Eagle\code\nebula2\src\gui\nguiselectionbox_main.cc` | `0x006C7DBD` |
| `\Rising Eagle\code\nebula2\src\gui\nguiselectionscreen_main.cc` | `0x006C6BCA`, `0x006C6D09`, `0x006C6E7B`, `0x006C6FB8`, `0x006C7157`, `0x006C72B5` |
| `\Rising Eagle\code\nebula2\src\gui\nguiselectpositionscreen_main.cc` | `0x006BB662`, `0x006BB7CF`, `0x006BB997`, `0x006BBB58`, `0x006BBE2E`, `0x006BC08C` |
| `\Rising Eagle\code\nebula2\src\gui\nguiselectsidescreen_main.cc` | `0x006B0D22`, `0x006B0E90`, `0x006B0FA0`, `0x006B10B8`, `0x006B12D6`, `0x006B14EE` |
| `\Rising Eagle\code\nebula2\src\gui\nguiserver_cmds.cc` | `0x007E5D80`, `0x007E5E20`, `0x007E5EC0`, `0x007E5F60` |
| `\Rising Eagle\code\nebula2\src\gui\nguiserver_main.cc` | `0x007C446D`, `0x007C45C6`, `0x007C5E53`, `0x007C5E72`, `0x007C5F2E`, `0x007C6532` |
| `\Rising Eagle\code\nebula2\src\gui\nguiserverconfigscreen_main.cc` | `0x0069E875`, `0x0069E9E2`, `0x0069EB4F`, `0x0069EC8D`, `0x0069EDD4`, `0x0069EF09` |
| `\Rising Eagle\code\nebula2\src\gui\nguiserverinfoscreen_main.cc` | `0x0068D812`, `0x0068D9DD`, `0x0068DD1E`, `0x0068DF30`, `0x0068E182`, `0x0068E3B2` |
| `\Rising Eagle\code\nebula2\src\gui\nguisessionstatsscreen_main.cc` | `0x006829C6`, `0x00682B57`, `0x00682E38`, `0x0068311E`, `0x00683404`, `0x006836EA` |
| `\Rising Eagle\code\nebula2\src\gui\nguisidetrainingscreen_main.cc` | `0x0067CF9C`, `0x0067D1E9`, `0x0067D43D`, `0x0067D5DB`, `0x0067D77D`, `0x0067D91F` |
| `\Rising Eagle\code\nebula2\src\gui\nguiskin_main.cc` | `0x007E0134`, `0x007E021C`, `0x007E028A`, `0x007E02C4`, `0x007E1FAE`, `0x007E1FCB` |
| `\Rising Eagle\code\nebula2\src\gui\nguislider2_main.cc` | `0x007D41F8`, `0x007D44E3`, `0x007D4543`, `0x007D4854`, `0x007D49A4`, `0x007D4B05` |
| `\Rising Eagle\code\nebula2\src\gui\nguislider_main.cc` | `0x0067AB58`, `0x0067ACE8`, `0x0067B0BB`, `0x0067B250` |
| `\Rising Eagle\code\nebula2\src\gui\nguisniperweaponselectionscreen_main.cc` | `0x00678223`, `0x006783CD`, `0x006786E9`, `0x006789F0`, `0x00678C48`, `0x00678E52` |
| `\Rising Eagle\code\nebula2\src\gui\nguisquadleader_main.cc` | `0x005B56A7`, `0x005B5887`, `0x005B5A6D`, `0x005B5C47`, `0x005B6046`, `0x005B61FC` |
| `\Rising Eagle\code\nebula2\src\gui\nguitextentry_main.cc` | `0x005EE983`, `0x005EE9B1`, `0x005EEAB2`, `0x005EEAF6`, `0x005EEBD4`, `0x005EFC17` |
| `\Rising Eagle\code\nebula2\src\gui\nguitextlabel_main.cc` | `0x0065DEDE`, `0x0065DF4E` |
| `\Rising Eagle\code\nebula2\src\gui\nguitexttable_main.cc` | `0x00673153`, `0x00673835`, `0x006747C3`, `0x0067644A` |
| `\Rising Eagle\code\nebula2\src\gui\nguitextview_main.cc` | `0x0066E977`, `0x0066EB01`, `0x00670577` |
| `\Rising Eagle\code\nebula2\src\gui\nguitrainingscreen_main.cc` | `0x0066C557`, `0x0066C688`, `0x0066C827`, `0x0066C95E`, `0x0066CAA1`, `0x0066CB91` |
| `\Rising Eagle\code\nebula2\src\gui\nguitrooper_main.cc` | `0x005D66F7`, `0x005D67D9`, `0x005D68B5`, `0x005D6991`, `0x005D6A4D`, `0x005DA8D1` |
| `\Rising Eagle\code\nebula2\src\gui\nguivideoscreen_main.cc` | `0x006676E9`, `0x006677FC`, `0x006679A6`, `0x00667C56`, `0x00667F06`, `0x006681B6` |
| `\Rising Eagle\code\nebula2\src\gui\nguivideotrainingscreen_main.cc` | `0x00661057`, `0x00661197`, `0x006613EA`, `0x006615C3`, `0x006616F4` |
| `\Rising Eagle\code\nebula2\src\gui\nguiwidget_main.cc` | `0x007DFCE2` |
| `\Rising Eagle\code\nebula2\src\gui\nguiwindow_main.cc` | `0x007D33B8`, `0x007D348E`, `0x007D34BD`, `0x007D34E4`, `0x007D34FC` |
| `\Rising Eagle\code\nebula2\src\gui\nguixrangescreen_main.cc` | `0x0065FD5C`, `0x0065FE9D`, `0x00660154`, `0x006602B8`, `0x00660467`, `0x0066069C` |
| `\Rising Eagle\code\nebula2\src\input\ndi8server_dinput.cc` | `0x005A93AC`, `0x005A94CF`, `0x005A96DC`, `0x005A9777`, `0x005A99E2`, `0x005A9AA0` |
| `\Rising Eagle\code\nebula2\src\input\ninput_cmds.cc` | `0x00599B0C` |
| `\Rising Eagle\code\nebula2\src\input\ninput_events.cc` | `0x0054AF8F` |
| `\Rising Eagle\code\nebula2\src\input\ninput_inpmap.cc` | `0x00599F80`, `0x0059A01E`, `0x0059A06C`, `0x0059A09E` |
| `\Rising Eagle\code\nebula2\src\input\ninput_main.cc` | `0x0052E26B`, `0x0052E701`, `0x0052E978` |
| `\Rising Eagle\code\nebula2\src\input\ninputdevice.cc` | `0x009638F1`, `0x0096390A`, `0x009639B7`, `0x00963A17`, `0x00963A67`, `0x00963B24` |
| `\Rising Eagle\code\nebula2\src\input\njoystickdevice.cc` | `0x009646F3`, `0x00964762`, `0x00964B47`, `0x00964B63`, `0x00964C16`, `0x00964CC6` |
| `\Rising Eagle\code\nebula2\src\input\nkeyboarddevice.cc` | `0x00963E47`, `0x00963E62`, `0x00963E8A`, `0x00963EAF` |
| `\Rising Eagle\code\nebula2\src\input\nrelmousedevice.cc` | `0x00964092`, `0x00964105`, `0x00964486` |
| `\Rising Eagle\code\nebula2\src\intersect\nintersectserver_main.cc` | `0x00527A81`, `0x0052B347`, `0x0052B487`, `0x0052B5DA`, `0x0052B622`, `0x0052B6F2` |
| `\Rising Eagle\code\nebula2\src\kernel\ncmdproto.cc` | `0x0040D026`, `0x0040D071`, `0x0040D0D5`, `0x0040D781`, `0x0040D7D8` |
| `\Rising Eagle\code\nebula2\src\kernel\ncmdprotonative.cc` | `0x0041071C` |
| `\Rising Eagle\code\nebula2\src\kernel\ndefaultloghandler.cc` | `0x0040AF37`, `0x0040AF62` |
| `\Rising Eagle\code\nebula2\src\kernel\ndirectory.cc` | `0x0040DCEF`, `0x0040DD3E`, `0x0040DD71`, `0x0040DD8F`, `0x0040DDAC`, `0x0040DDF1` |
| `\Rising Eagle\code\nebula2\src\kernel\nfile.cc` | `0x0040B21F`, `0x0040B23C`, `0x0040B259`, `0x0040B36F`, `0x0040B3B0`, `0x0040B420` |
| `\Rising Eagle\code\nebula2\src\kernel\nfilenode_main.cc` | `0x00408A3E`, `0x00408A62`, `0x00408A89`, `0x00408B0D`, `0x00408B8D`, `0x00408BA9` |
| `\Rising Eagle\code\nebula2\src\kernel\nfileserver2_main.cc` | `0x00406BB1`, `0x00406C71`, `0x00406CD1`, `0x004073E5`, `0x00408032`, `0x0040804E` |
| `\Rising Eagle\code\nebula2\src\kernel\nkernel.cc` | `0x00403BBE`, `0x00403C4E` |
| `\Rising Eagle\code\nebula2\src\kernel\nkernelserver.cc` | `0x0040417A`, `0x004041D7`, `0x004041FE`, `0x00404223`, `0x00404288`, `0x00404350` |
| `\Rising Eagle\code\nebula2\src\kernel\nloghandler.cc` | `0x0040B12C`, `0x0040B15C` |
| `\Rising Eagle\code\nebula2\src\kernel\npersistserver_beginend.cc` | `0x0040C78D`, `0x0040C7A9`, `0x0040C7C5`, `0x0040C840`, `0x0040C85C`, `0x0040C886` |
| `\Rising Eagle\code\nebula2\src\kernel\npersistserver_load.cc` | `0x0040A8A1`, `0x0040AB72`, `0x0040AC53` |
| `\Rising Eagle\code\nebula2\src\kernel\npersistserver_main.cc` | `0x004060F0`, `0x004061C0`, `0x00406242`, `0x00406313`, `0x00406483`, `0x00406582` |
| `\Rising Eagle\code\nebula2\src\kernel\nrefcounted.cc` | `0x0041075F` |
| `\Rising Eagle\code\nebula2\src\kernel\nremoteserver_main.cc` | `0x00405E90`, `0x00405EA9`, `0x00405FDE` |
| `\Rising Eagle\code\nebula2\src\kernel\nroot_cmds.cc` | `0x0040FE6D` |
| `\Rising Eagle\code\nebula2\src\kernel\nroot_main.cc` | `0x00408E32`, `0x00409123`, `0x004092A3`, `0x004092C6`, `0x004093E3`, `0x00409408` |
| `\Rising Eagle\code\nebula2\src\kernel\nthread.cc` | `0x004108A7`, `0x0041092C` |
| `\Rising Eagle\code\nebula2\src\kernel\ntime_main.cc` | `0x00405862`, `0x00405A49`, `0x00405AB9`, `0x00405BD4` |
| `\Rising Eagle\code\nebula2\src\kernel\nwin32loghandler.cc` | `0x00405393`, `0x00405490` |
| `\Rising Eagle\code\nebula2\src\map\mapblock.cc` | `0x00543345`, `0x00543797`, `0x00543827`, `0x00543A43`, `0x00543A8A` |
| `\Rising Eagle\code\nebula2\src\map\nbmpfile.cc` | `0x00547042`, `0x005472E5`, `0x00547531`, `0x0054754C`, `0x00547568`, `0x0054767F` |
| `\Rising Eagle\code\nebula2\src\map\nimagefile.cc` | `0x00549482`, `0x0054949E`, `0x005494CF`, `0x005494EB`, `0x00549506`, `0x005495AF` |
| `\Rising Eagle\code\nebula2\src\map\npixelformat.cc` | `0x00544891`, `0x0054491B` |
| `\Rising Eagle\code\nebula2\src\microtcl\tclNebula.cc` | `0x00931941`, `0x00931963`, `0x009319BD`, `0x00931A2B` |
| `\Rising Eagle\code\nebula2\src\misc\ncsrv_main.cc` | `0x005315F7`, `0x00531618`, `0x00531637`, `0x00531656`, `0x00531B97`, `0x00531D63` |
| `\Rising Eagle\code\nebula2\src\misc\noctree_collect.cc` | `0x00598C46`, `0x00598C67`, `0x00598CF6`, `0x00598D17`, `0x00598DD1`, `0x00598DF2` |
| `\Rising Eagle\code\nebula2\src\misc\noctree_main.cc` | `0x00523D55`, `0x00523D73`, `0x00523D91`, `0x00523DAF`, `0x00523DCD`, `0x00523DEB` |
| `\Rising Eagle\code\nebula2\src\misc\nprefserver_main.cc` | `0x00521571`, `0x0052159C`, `0x005215C3`, `0x005215EA`, `0x0052161C`, `0x00521B30` |
| `\Rising Eagle\code\nebula2\src\misc\nwin32prefserver_main.cc` | `0x00518543`, `0x0051863C`, `0x00518657`, `0x00518679`, `0x005186AE`, `0x005186D8` |
| `\Rising Eagle\code\nebula2\src\nature\nswingshapenode_main.cc` | `0x004F07C5`, `0x004F08A8`, `0x004F0A83` |
| `\Rising Eagle\code\nebula2\src\network\nnetnode.cc` | `0x005A5685`, `0x005A5F4D`, `0x005A687B`, `0x005A6D7C`, `0x005A6DC6`, `0x005A7507` |
| `\Rising Eagle\code\nebula2\src\network\nnetserver.cc` | `0x005A513E` |
| `\Rising Eagle\code\nebula2\src\nopenal\nopenalserver_load.cc` | `0x0042C944` |
| `\Rising Eagle\code\nebula2\src\nopenal\nopenalserver_main.cc` | `0x0042795F`, `0x004283F1`, `0x004288F5` |
| `\Rising Eagle\code\nebula2\src\nopenal\nopenalserver_update.cc` | `0x0042BADB`, `0x0042BB0B`, `0x0042BB3B`, `0x0042BBEE` |
| `\Rising Eagle\code\nebula2\src\particle\nparticleemitter_main.cc` | `0x00579CA0` |
| `\Rising Eagle\code\nebula2\src\particle\nparticleserver_main.cc` | `0x00522A7D`, `0x00522F7F`, `0x005231F5`, `0x0052321B`, `0x005238F2` |
| `\Rising Eagle\code\nebula2\src\physiq\nphysique_main.cc` | `0x004D2741`, `0x004D2794`, `0x004D27C3`, `0x004D302D`, `0x004D30B1`, `0x004D3112` |
| `\Rising Eagle\code\nebula2\src\resource\nresource_main.cc` | `0x00521072` |
| `\Rising Eagle\code\nebula2\src\resource\nresourcebundle_main.cc` | `0x00511C7F`, `0x00511C9C`, `0x00511CB9`, `0x00511D03`, `0x00511E3D`, `0x00511E5C` |
| `\Rising Eagle\code\nebula2\src\resource\nresourceserver_main.cc` | `0x0051FA88`, `0x0051FAA6`, `0x0051FBD1`, `0x0051FD28`, `0x0051FD94`, `0x0051FDB8` |
| `\Rising Eagle\code\nebula2\src\scene\nabstractshadernode_main.cc` | `0x004FFF0E`, `0x00500187`, `0x005007C3` |
| `\Rising Eagle\code\nebula2\src\scene\nanimator_main.cc` | `0x0050FF0E` |
| `\Rising Eagle\code\nebula2\src\scene\neditsceneserver_help.cc` | `0x0054B547`, `0x0054B9D3`, `0x0054B9F2`, `0x0054C428`, `0x0054C47E`, `0x0054C4D4` |
| `\Rising Eagle\code\nebula2\src\scene\neditsceneserver_main.cc` | `0x004D4BDF`, `0x004D4CC1`, `0x004D8F1A`, `0x004D901F`, `0x004D9258`, `0x004D9321` |
| `\Rising Eagle\code\nebula2\src\scene\nhdrsceneserver_main.cc` | `0x0050CD17`, `0x0050D1A3`, `0x0050D1C2`, `0x0050D794`, `0x0050D7E7`, `0x0050D83A` |
| `\Rising Eagle\code\nebula2\src\scene\nintanimator_main.cc` | `0x005066CE`, `0x00506882`, `0x005068DF`, `0x00506B2E`, `0x00506B4B`, `0x00506B68` |
| `\Rising Eagle\code\nebula2\src\scene\nkeyanimator_main.cc` | `0x00506592` |
| `\Rising Eagle\code\nebula2\src\scene\nlightnode_main.cc` | `0x004FBCDF` |
| `\Rising Eagle\code\nebula2\src\scene\nlodnode_main.cc` | `0x004FDCD0`, `0x004FDCEC` |
| `\Rising Eagle\code\nebula2\src\scene\nmaterialnode_main.cc` | `0x004FA979`, `0x004FA998`, `0x004FACF1`, `0x004FB230`, `0x004FB385`, `0x004FB3A4` |
| `\Rising Eagle\code\nebula2\src\scene\nparticleshapenode_main.cc` | `0x004F1BE1`, `0x004F1BFD`, `0x004F1C4F`, `0x004F1DE0`, `0x004F1E00`, `0x004F1E2B` |
| `\Rising Eagle\code\nebula2\src\scene\nscenenode_main.cc` | `0x0051DC11`, `0x0051DCB2`, `0x0051DCD1`, `0x0051E791`, `0x0051EBC7`, `0x0051F7D7` |
| `\Rising Eagle\code\nebula2\src\scene\nsceneserver_main.cc` | `0x0051B192`, `0x0051B1C2`, `0x0051B89A`, `0x0051B952`, `0x0051B993`, `0x0051BD70` |
| `\Rising Eagle\code\nebula2\src\scene\nshadownode_main.cc` | `0x004FD58E`, `0x004FD7BB`, `0x004FD8BF` |
| `\Rising Eagle\code\nebula2\src\scene\nshadowskinshapenode_main.cc` | `0x004FCE4E`, `0x004FCF2B`, `0x004FD02F`, `0x004FD2A3`, `0x004FD2C4`, `0x004FD391` |
| `\Rising Eagle\code\nebula2\src\scene\nshapenode_main.cc` | `0x004F38E5`, `0x004F3A01`, `0x004F43FB`, `0x004F47AD`, `0x004F487D`, `0x004F4FA6` |
| `\Rising Eagle\code\nebula2\src\scene\nskinanimator_main.cc` | `0x005023C1`, `0x005024FA`, `0x005037DD`, `0x00503BA6`, `0x00503BC6`, `0x00503C54` |
| `\Rising Eagle\code\nebula2\src\scene\nskinshapenode_main.cc` | `0x004F0C01`, `0x004F1075`, `0x004F108F`, `0x004F14CE`, `0x004F1781` |
| `\Rising Eagle\code\nebula2\src\scene\ntransformanimator_main.cc` | `0x004FC8D0`, `0x004FC8EC`, `0x004FC909` |
| `\Rising Eagle\code\nebula2\src\scene\ntransformcurveanimator_main.cc` | `0x00500C7E`, `0x00500CD3`, `0x00500CF2`, `0x00500D12`, `0x00500D8B`, `0x00500DB8` |
| `\Rising Eagle\code\nebula2\src\scene\nuvanimator_main.cc` | `0x004FC472`, `0x004FC650`, `0x004FC66C`, `0x004FC689`, `0x004FC6B1` |
| `\Rising Eagle\code\nebula2\src\scene\nvectoranimator_main.cc` | `0x004FBFAE`, `0x004FC301`, `0x004FC31E`, `0x004FC33B`, `0x004FC363` |
| `\Rising Eagle\code\nebula2\src\script\nbinscriptserver_main.cc` | `0x0050B26B`, `0x0050B2CF`, `0x0050B2EB`, `0x0050B307`, `0x0050B323`, `0x0050B3EE` |
| `\Rising Eagle\code\nebula2\src\script\ntclserver_commands.cc` | `0x0058D8CC`, `0x0058DB42`, `0x0058DC4E`, `0x0058E175`, `0x0058EC51` |
| `\Rising Eagle\code\nebula2\src\script\ntclserver_main.cc` | `0x0050A34D`, `0x0050A4D0`, `0x0050A5BE`, `0x0050A5E0`, `0x0050A679`, `0x0050A7D1` |
| `\Rising Eagle\code\nebula2\src\sdkmodule\competition.cc` | `0x00442562` |
| `\Rising Eagle\code\nebula2\src\sdkmodule\gcdkey.cc` | `0x0095352C` |
| `\Rising Eagle\code\nebula2\src\sdkmodule\nadserver.cc` | `0x0042AEBC`, `0x0042B6F3` |
| `\Rising Eagle\code\nebula2\src\sdkmodule\natnegotiation.cc` | `0x00446850` |
| `\Rising Eagle\code\nebula2\src\sdkmodule\ngamespyserver.cc` | `0x00429DA6` |
| `\Rising Eagle\code\nebula2\src\sdkmodule\queryandreporting.cc` | `0x009541B4` |
| `\Rising Eagle\code\nebula2\src\sdkmodule\sake.cc` | `0x00432917` |
| `\Rising Eagle\code\nebula2\src\sdkmodule\serverbrowsing.cc` | `0x004379D9`, `0x004379F6`, `0x00437E5D`, `0x00438089`, `0x00438D2A`, `0x004395A0` |
| `\Rising Eagle\code\nebula2\src\shadow\nshadowcaster_main.cc` | `0x00510603`, `0x00510640`, `0x00510661`, `0x00510682`, `0x005106B0`, `0x005106DA` |
| `\Rising Eagle\code\nebula2\src\shadow\nshadowserver_main.cc` | `0x0051A03D`, `0x0051A168`, `0x0051A1A5`, `0x0051A36C`, `0x0051A8C6`, `0x0051A9C8` |
| `\Rising Eagle\code\nebula2\src\shadow\nskinshadowcaster_main.cc` | `0x0050745F`, `0x0050747D`, `0x005074BA`, `0x005074D9`, `0x005074F8`, `0x00507517` |
| `\Rising Eagle\code\nebula2\src\shadow\nstaticshadowcaster_main.cc` | `0x00506D6A`, `0x00506D91`, `0x00506DE8`, `0x00506FB1`, `0x00507103`, `0x0050713D` |
| `\Rising Eagle\code\nebula2\src\tools\nmeshbuilder.cc` | `0x0094FD06` |
| `\Rising Eagle\code\nebula2\src\tools\nmeshbuilder_loadsave.cc` | `0x009509C3`, `0x009509E2`, `0x00950A08`, `0x00950AA1`, `0x00950ABF`, `0x00950B14` |
| `\Rising Eagle\code\nebula2\src\tools\nnpkbuilder.cc` | `0x009523EA`, `0x00952406`, `0x00952434`, `0x00952450`, `0x009526BE`, `0x009526DC` |
| `\Rising Eagle\code\nebula2\src\tools\nviewerapp.cc` | `0x00423C76`, `0x00425FD1` |
| `\Rising Eagle\code\nebula2\src\variable\nvariableserver_main.cc` | `0x005195E1`, `0x005196D3`, `0x00519752`, `0x0051997E`, `0x005199B7`, `0x00519D43` |
| `\Rising Eagle\code\nebula2\src\video\ndshowserver_main.cc` | `0x004D0E5C`, `0x004D0E77`, `0x004D0E95`, `0x004D0EB3`, `0x004D0ED1`, `0x004D0EFC` |
| `\Rising Eagle\code\nebula2\src\video\nvideoserver_main.cc` | `0x004D1CC3`, `0x004D1CF2`, `0x004D1D0D`, `0x004D1D2A`, `0x004D1D5C`, `0x004D1D8C` |
| `c:\rising eagle\code\nebula2\commonsource\IdvDirectX9.h` | `0x005514FB`, `0x0055346D`, `0x005534B6`, `0x00553509`, `0x0055367B`, `0x005536D9` |
| `r1?../../code/nebula2/inc\gui/nguiresource.h` | _none direct_ |
| `r1?../../code/nebula2/inc\input/naxisfilter.h` | _none direct_ |
| `r1?../../code/nebula2/inc\input/ndi8device.h` | _none direct_ |
| `r1?../../code/nebula2/inc\resource/nresourceserver.h` | _none direct_ |
| `r1?\Rising Eagle\code\nebula2\src\gfx2\nwindowhandler.cc` | _none direct_ |
| `r1?\Rising Eagle\code\nebula2\src\input\ninput_states.cc` | _none direct_ |
| `r1?\Rising Eagle\code\nebula2\src\kernel\nclass.cc` | _none direct_ |

## 8. Verified Binary Patch Offsets (Vanilla vs Patched Variants)
### `RisingEagle_patched_clantag.exe` (1 patch regions)
| File Offset | Virtual Address (VA) | Len | Original Hex | Patched Hex |
| :--- | :--- | ---: | :--- | :--- |
| `0x0002F9C0` | `0x0042F9C0` | 1 | `55` | `c3` |
### `RisingEagle_patched_host.exe` (1 patch regions)
| File Offset | Virtual Address (VA) | Len | Original Hex | Patched Hex |
| :--- | :--- | ---: | :--- | :--- |
| `0x0002F9C0` | `0x0042F9C0` | 1 | `55` | `c3` |
### `RisingEagle_patched_network_safe.exe` (4 patch regions)
| File Offset | Virtual Address (VA) | Len | Original Hex | Patched Hex |
| :--- | :--- | ---: | :--- | :--- |
| `0x0002F9C0` | `0x0042F9C0` | 1 | `55` | `c3` |
| `0x004B17D8` | `0x008B17D8` | 6 | `ff2510d49600` | `33c0c2040090` |
| `0x004B84EB` | `0x008B84EB` | 6 | `ff1510d49600` | `5a33c0909090` |
| `0x004B8530` | `0x008B8530` | 6 | `ff15f8d39600` | `83c40c83c8ff` |
