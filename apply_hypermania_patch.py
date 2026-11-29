with open("dependencies/RSDKv5/RSDKv5/RSDK/Core/ModAPI.cpp", "r", encoding="utf-8") as f:
    modapi = f.read()

if 'Link::GetSymbol(gameLogicHandle, "HyperMania_LinkModLogic")' not in modapi:
    decl_marker = "bool32 RSDK::LoadMod("
    assert decl_marker in modapi, "LoadMod decl not found"
    modapi = modapi.replace(
        decl_marker,
        'namespace RSDK { extern Link::Handle gameLogicHandle; }\n\nbool32 RSDK::LoadMod(',
        1
    )

    open_marker = 'fs::path file(modDir + "/" + buf);'
    assert open_marker in modapi, "open_marker not found"
    modapi = modapi.replace(
        open_marker,
        'if (buf == "hypermania") {\n'
        '                    modLink hmLink = (modLink)Link::GetSymbol(gameLogicHandle, "HyperMania_LinkModLogic");\n'
        '                    if (hmLink) {\n'
        '                        info->linkModLogic.push_back(hmLink);\n'
        '                        linked = true;\n'
        '                        continue;\n'
        '                    }\n'
        '                }\n'
        '                fs::path file(modDir + "/" + buf);',
        1
    )

    with open("dependencies/RSDKv5/RSDKv5/RSDK/Core/ModAPI.cpp", "w", encoding="utf-8") as f:
        f.write(modapi)

print("GAMELOGICHANDLE_HYPERMANIA_VERIFIED")
