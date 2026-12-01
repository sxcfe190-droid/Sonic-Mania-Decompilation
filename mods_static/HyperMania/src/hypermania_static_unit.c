#include "hypermania/hm_forensic.c"
#define RETRO_REVISION 3
#define RETRO_MOD_LOADER_VER 2
#define GAME_VERSION 6
#define RETRO_USE_MOD_LOADER 1

#define RSDK HM_RSDK
#define API HM_API
#define Mod HM_Mod
#define modInfo HM_modInfo
#define modID HM_modID
#define RSDKRevision HM_RSDKRevision
#define SceneInfo HM_SceneInfo
#define GameInfo HM_GameInfo
#define SKU HM_SKU
#define ControllerInfo HM_ControllerInfo
#define AnalogStickInfoL HM_AnalogStickInfoL
#define AnalogStickInfoR HM_AnalogStickInfoR
#define TriggerInfoL HM_TriggerInfoL
#define TriggerInfoR HM_TriggerInfoR
#define TouchInfo HM_TouchInfo
#define UnknownInfo HM_UnknownInfo
#define ScreenInfo HM_ScreenInfo
#define globals HM_EngineGlobals
#define LinkGameLogicDLL HM_LinkGameLogicDLL
#define LinkModLogic HyperMania_LinkModLogic

#include "GameAPI/C/GameAPI/Game.h"
#include "GameAPI/C/GameAPI/Game.c"

typedef void (*StateHook)(void);

#include "hypermania/dllmain.c"
#include "hypermania/hm_forensic.c"
