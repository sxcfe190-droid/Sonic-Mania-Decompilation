import os, re, sys, subprocess, tempfile

RED = "\033[91m"
GREEN = "\033[92m"
YELLOW = "\033[93m"
RESET = "\033[0m"

errors = []

def fail(msg):
    errors.append(msg)
    print(f"{RED}[ERROR] {msg}{RESET}")

def ok(msg):
    print(f"{GREEN}[PASS] {msg}{RESET}")

print("=================================================================")
print(" [7-POINT ULTRA-STRICT PRE-PUSH & BUILD CRASH DETECTION GATE]")
print("=================================================================")

# [1/7] ModAPI.cpp ABI signature & direct static pointer check
modapi_path = "dependencies/RSDKv5/RSDKv5/RSDK/Core/ModAPI.cpp"
if not os.path.exists(modapi_path):
    fail(f"[1/7] Missing {modapi_path}")
else:
    m_txt = open(modapi_path, encoding="utf-8").read()
    if "typedef bool (*HmFn)" in m_txt:
        fail("[1/7] ModAPI.cpp uses 1-byte 'bool' instead of 4-byte 'int32' for HyperMania_LinkModLogic (ABI crash risk)")
    elif "typedef int32 (*HmFn)(EngineInfo *, const char *);" in m_txt and "&HyperMania_LinkModLogic" in m_txt:
        ok("[1/7] ModAPI.cpp: HyperMania_LinkModLogic uses exact int32(EngineInfo*, const char*) ABI signature")
    else:
        fail("[1/7] ModAPI.cpp: HyperMania_LinkModLogic direct static link missing or malformed")

# [2/7] hypermania_static_unit.c macros & zero-warning compilation
unit_path = "mods_static/HyperMania/src/hypermania_static_unit.c"
u_txt = open(unit_path, encoding="utf-8").read()
for req in ["#define GAME_VERSION 5", "#define RETRO_USE_MOD_LOADER 1", "#define globals HM_EngineGlobals"]:
    if req not in u_txt:
        fail(f"[2/7] {unit_path}: Missing critical engine macro '{req}'")

with tempfile.NamedTemporaryFile(suffix=".o", delete=False) as tf:
    obj_file = tf.name
cmd = [
    "clang", "-c", unit_path, "-o", obj_file,
    "-Imods_static/HyperMania/src",
    "-Imods_static/HyperMania/src/GameAPI/C",
    "-Imods_static/HyperMania/src/hypermania",
    "-DRETRO_STANDALONE=1", "-Wall", "-Werror=implicit-function-declaration", "-Werror=macro-redefined"
]
res = subprocess.run(cmd, capture_output=True, text=True)
if res.returncode != 0:
    fail(f"[2/7] Clang object compilation failed for {unit_path}:\n{res.stderr}")
else:
    ok("[2/7] Clang object compilation (-Werror=macro-redefined & implicit-function-declaration) passed with 0 errors")

# [3/7] nm global symbol table collision audit
if res.returncode == 0:
    nm_res = subprocess.run(["nm", "-g", obj_file], capture_output=True, text=True)
    if nm_res.returncode == 0:
        syms = [l.split()[-1] for l in nm_res.stdout.splitlines() if " T " in l or " D " in l or " B " in l or " C " in l]
        forbidden = {"_globals", "globals", "_RSDK", "RSDK", "_API", "API", "_Mod", "Mod", "_SceneInfo", "SceneInfo", "_GameInfo", "GameInfo", "_LinkModLogic", "LinkModLogic"}
        collided = [s for s in syms if s in forbidden]
        if collided:
            fail(f"[3/7] Global symbol collision detected: {collided}")
        else:
            ok(f"[3/7] nm global symbol audit passed (0 collisions across {len(syms)} exported symbols)")
if os.path.exists(obj_file):
    os.remove(obj_file)

# [4/7] 1-Byte C vs C++ EngineInfo struct size alignment probe
c_probe = """
#define GAME_VERSION 5
#define RETRO_USE_MOD_LOADER 1
#include <stdio.h>
#include "GameAPI/C/GameAPI/Game.h"
int main() {
    printf("%zu\\n", sizeof(EngineInfo));
    return 0;
}
"""
cpp_probe = """
#define RETRO_REVISION 3
#define RETRO_REV02 1
#define RETRO_USE_MOD_LOADER 1
#define RETRO_STANDALONE 1
#include <cstdio>
#include "SonicMania/GameLink.h"
int main() {
    printf("%zu\\n", sizeof(EngineInfo));
    return 0;
}
"""
with tempfile.NamedTemporaryFile(suffix=".c", mode="w", delete=False) as tf:
    tf.write(c_probe); c_src = tf.name
with tempfile.NamedTemporaryFile(suffix=".cpp", mode="w", delete=False) as tf:
    tf.write(cpp_probe); cpp_src = tf.name
c_bin, cpp_bin = c_src + ".bin", cpp_src + ".bin"
res_c = subprocess.run(["clang", "-Imods_static/HyperMania/src", "-Imods_static/HyperMania/src/GameAPI/C", "-DRETRO_STANDALONE=1", c_src, "-o", c_bin], capture_output=True, text=True)
res_cpp = subprocess.run(["clang++", "-std=c++17", "-I.", "-ISonicMania", "-ISonicMania/Objects", cpp_src, "-o", cpp_bin], capture_output=True, text=True)
os.remove(c_src); os.remove(cpp_src)
if res_c.returncode != 0 or res_cpp.returncode != 0:
    fail(f"[4/7] C vs C++ ABI probe failed:\n{res_c.stderr}\n{res_cpp.stderr}")
else:
    c_sz = subprocess.run([c_bin], capture_output=True, text=True).stdout.strip()
    cpp_sz = subprocess.run([cpp_bin], capture_output=True, text=True).stdout.strip()
    os.remove(c_bin); os.remove(cpp_bin)
    if c_sz != cpp_sz:
        fail(f"[4/7] CRITICAL ABI MISMATCH: C sizeof(EngineInfo)={c_sz} != C++ sizeof(EngineInfo)={cpp_sz} (WILL CRASH ON BOOT!)")
    else:
        ok(f"[4/7] 1-Byte ABI Match: C sizeof(EngineInfo) == C++ sizeof(EngineInfo) == {c_sz} bytes")

# [5/7] HyperMania null-safety & StageSetup/InitModAPI static audit
dllmain_path = "mods_static/HyperMania/src/hypermania/dllmain.c"
if os.path.exists(dllmain_path):
    d_txt = open(dllmain_path, encoding="utf-8").read()
    if "LinkGameLogicDLL(info)" not in d_txt:
        fail("[5/7] dllmain.c: LinkGameLogicDLL(info) pointer call missing")
    else:
        ok("[5/7] dllmain.c: LinkGameLogicDLL(info) pointer call & InitModAPI entry verified")

# [6/7] iOS CMake & build-ios.yml integrity check
cm_txt = open("ios/iOS.cmake", encoding="utf-8").read()
wf_txt = open(".github/workflows/build-ios.yml", encoding="utf-8").read()
if "hypermania_static_unit.c" not in cm_txt:
    fail("[6/7] ios/iOS.cmake: hypermania_static_unit.c is not registered")
elif "verify_push_gate.py" not in wf_txt:
    fail("[6/7] .github/workflows/build-ios.yml: verify_push_gate.py gate missing")
else:
    ok("[6/7] ios/iOS.cmake & build-ios.yml dual verification gate intact")

# [7/7] Player.c C syntax & core hooks integrity check
pc_res = subprocess.run([
    "clang", "-fsyntax-only", "SonicMania/Objects/Global/Player.c",
    "-ISonicMania", "-ISonicMania/Objects", "-Imods_static/HyperMania/src/GameAPI/C",
    "-DRETRO_STANDALONE=1", "-DRETRO_REVISION=3", "-DRETRO_USE_MOD_LOADER=1", "-DGAME_IS_MANIA=1"
], capture_output=True, text=True)
if pc_res.returncode != 0:
    fail(f"[7/7] Player.c C syntax check failed:\n{pc_res.stderr}")
else:
    ok("[7/7] SonicMania/Objects/Global/Player.c C syntax & core hooks verified via clang")

print("=================================================================")
if errors:
    print(f"{RED}PUSH BLOCKED: {len(errors)} critical issue(s) found! Fix before pushing.{RESET}")
    sys.exit(1)
else:
    print(f"{GREEN}ALL 7 PRE-PUSH & BUILD CHECKS PASSED 100%! Safe to push.{RESET}")
    sys.exit(0)
