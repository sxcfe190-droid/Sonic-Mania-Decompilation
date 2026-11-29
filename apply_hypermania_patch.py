with open("dependencies/RSDKv5/RSDKv5/RSDK/Core/ModAPI.cpp", "r", encoding="utf-8") as f:
    modapi = f.read()

if "dlsym(RTLD_DEFAULT" not in modapi:
    if "#include <dlfcn.h>" not in modapi:
        modapi = "#include <dlfcn.h>\n" + modapi

    open_marker = 'fs::path file(modDir + "/" + buf);'
    assert open_marker in modapi, "open_marker not found"
    modapi = modapi.replace(
        open_marker,
        'if (buf == "hypermania") {\n'
        '                    modLink hmLink = (modLink)dlsym(RTLD_DEFAULT, "HyperMania_LinkModLogic");\n'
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

print("DLSYM_HYPERMANIA_PATCH_VERIFIED")
