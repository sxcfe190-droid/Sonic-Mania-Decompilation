with open("dependencies/RSDKv5/RSDKv5/RSDK/Core/ModAPI.cpp", "r", encoding="utf-8") as f:
    s = f.read()
if "HyperMania_LinkModLogic" not in s:
    inc = '#include "RSDK/Core/RetroEngine.hpp"'
    assert inc in s
    s = s.replace(inc, inc + "\nextern \"C\" bool HyperMania_LinkModLogic(void *, const char *);" + "\n#include <algorithm>\n#include <cctype>\n#if RETRO_PLATFORM == RETRO_OSX || RETRO_PLATFORM == RETRO_iOS\n#include <dlfcn.h>\n#endif", 1)
    dl = "bool32 RSDK::LoadMod("
    assert dl in s
    s = s.replace(dl, "extern RSDK::Link::Handle gameLogicHandle;\n" + dl, 1)
    op = 'fs::path file(modDir + "/" + buf);'
    assert op in s
    by = op + '\n                std::string lb = buf;\n                std::transform(lb.begin(), lb.end(), lb.begin(), [](unsigned char c){ return std::tolower(c); });\n                if (lb == "hypermania") {\n                    typedef bool (*hmFn)(EngineInfo *, const char *);\n                    hmFn rawFn = (hmFn)Link::GetSymbol(::gameLogicHandle, "HyperMania_LinkModLogic");\n#if RETRO_PLATFORM == RETRO_OSX || RETRO_PLATFORM == RETRO_iOS\n                    if (!rawFn) rawFn = (hmFn)HyperMania_LinkModLogic;\n#endif\n                    if (rawFn) {\n                        PrintLog(PRINT_NORMAL, "[MOD] Linked static HyperMania_LinkModLogic!");\n                        info->linkModLogic.push_back(modLinkSTD(rawFn));\n                        linked = true;\n                        continue;\n                    }\n                }'
    s = s.replace(op, by, 1)
with open("dependencies/RSDKv5/RSDKv5/RSDK/Core/ModAPI.cpp", "w", encoding="utf-8") as f:
    f.write(s)
print("MODAPI_PATCH_OK")
