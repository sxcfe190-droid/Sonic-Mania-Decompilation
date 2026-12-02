#define RETRO_REVISION 3
#define RETRO_MOD_LOADER_VER 2
#define GAME_VERSION 6
#define RETRO_USE_MOD_LOADER 1
#define RSDK_AUTOBUILD 0

#include "HM_ModernObjects.h"

extern RSDKFunctionTable RSDK;
extern APIFunctionTable API;
extern ModFunctionTable Mod;
const char *modID = "HYPERMANIA";

#include "hypermania/hm_forensic.c"
#include "hypermania/All.c"
#include "hypermania/dllmain.c"

static void HM_LinkGameLogicDLL(EngineInfo *info) {
    if (!info) return;
    if (info->functionTable && HM_CheckPtrValid(info->functionTable, "functionTable"))
        memcpy(&RSDK, info->functionTable, sizeof(RSDKFunctionTable));
    if (info->APITable && HM_CheckPtrValid(info->APITable, "APITable"))
        memcpy(&API, info->APITable, sizeof(APIFunctionTable));
    if (info->modTable && HM_CheckPtrValid(info->modTable, "modTable"))
        memcpy(&Mod, info->modTable, sizeof(ModFunctionTable));
}

bool32 HyperMania_LinkModLogic(EngineInfo *info, const char *id) {
    HM_InstallForensicCrashHandler();
    HM_FlightRecord("HM_CORE", "HyperMania_LinkModLogic", "Entry", info, NULL);
    static int hm_linked = 0;
    if (hm_linked) return true;
    if (!info) return false;
    hm_linked = 1;

    HM_LinkGameLogicDLL(info);
    if (RSDK.PrintLog) RSDK.PrintLog(PRINT_NORMAL, "[HM_TRACE] 0. HM_LinkGameLogicDLL ok");

    globals = Mod.GetGlobals ? Mod.GetGlobals() : NULL;
    modID = id ? id : "HYPERMANIA";
    InitModAPI();
    return true;
}
