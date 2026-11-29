with open("dependencies/RSDKv5/RSDKv5/RSDK/Core/ModAPI.cpp", "r", encoding="utf-8") as f:
    modapi = f.read()

if 'buf == "hypermania"' not in modapi:
    open_marker = 'fs::path file(modDir + "/" + buf);'
    assert open_marker in modapi, "open_marker not found"
    modapi = modapi.replace(
        open_marker,
        'if (buf == "hypermania") {\n'
        '                    linked = true;\n'
        '                    continue;\n'
        '                }\n'
        '                fs::path file(modDir + "/" + buf);',
        1
    )
    with open("dependencies/RSDKv5/RSDKv5/RSDK/Core/ModAPI.cpp", "w", encoding="utf-8") as f:
        f.write(modapi)

print("MODAPI_BYPASS_VERIFIED")
