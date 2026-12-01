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
#define LinkGameLogicDLL HM_LinkGameLogicDLL
#define LinkModLogic HyperMania_LinkModLogic

#include "GameAPI/C/GameAPI/Game.h"
#define globals HM_dummy_globals
#include "GameAPI/C/GameAPI/Game.c"
#undef globals

typedef void (*StateHook)(void);

#include "hypermania/dllmain.c"
