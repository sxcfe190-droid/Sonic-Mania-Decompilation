with open("dependencies/RSDKv5/RSDKv5/RSDK/Core/ModAPI.cpp", "r", encoding="utf-8") as f:
    s = f.read()
if "HyperMania_LinkModLogic" not in s:
    inc = '#include "RSDK/Core/RetroEngine.hpp"'
    assert inc in s
    s = s.replace(inc, inc + "\n#include <algorithm>\n#include <cctype>\n#if RETRO_PLATFORM == RETRO_OSX || RETRO_PLATFORM == RETRO_iOS\n#include <dlfcn.h>\n#endif", 1)
    dl = "bool32 RSDK::LoadMod("
    assert dl in s
    s = s.replace(dl, "extern RSDK::Link::Handle gameLogicHandle;\n" + dl, 1)
    op = 'fs::path file(modDir + "/" + buf);'
    assert op in s
    by = op + '\n                std::string lb = buf; std::transform(lb.begin(), lb.end(), lb.begin(), [](unsigned char c){ return std::tolower(c); }); if (lb == "hypermania") { modLinkSTD h = (modLinkSTD)Link::GetSymbol(::gameLogicHandle, "HyperMania_LinkModLogic"); #if RETRO_PLATFORM == RETRO_OSX || RETRO_PLATFORM == RETRO_iOS\n if (!h) h = (modLinkSTD)dlsym(RTLD_DEFAULT, "HyperMania_LinkModLogic"); #endif\n if (h) { PrintLog(PRINT_NORMAL, "[MOD] Linked static HyperMania_LinkModLogic!"); info->linkModLogic.push_back(h); linked = true; continue; } }'
    s = s.replace(op, by, 1)
with open("dependencies/RSDKv5/RSDKv5/RSDK/Core/ModAPI.cpp", "w", encoding="utf-8") as f:
    f.write(s)
print("GAMELOGICHANDLE_HYPERMANIA_VERIFIED")
