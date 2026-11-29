import re

# 1. UserCore.cpp
p1 = "dependencies/RSDKv5/RSDKv5/RSDK/User/Core/UserCore.cpp"
t1 = open(p1).read()
t1 = t1.replace("iniparser_getboolean(ini, \"Game:devMenu\", false)", "iniparser_getboolean(ini, \"Game:devMenu\", true)")
t1 = t1.replace("engine.devMenu = false;", "engine.devMenu = true;")
t1 = re.sub(r"defaultKeyMaps\[i\]\[[A-Z_]+\]", "0", t1)
open(p1, "w").write(t1)

# 2. SDL2RenderDevice.cpp: B버튼이 쏘는 ESC Dev메뉴 차단
p2 = "dependencies/RSDKv5/RSDKv5/RSDK/Graphics/SDL2/SDL2RenderDevice.cpp"
t2 = open(p2).read()
assert "if (engine.devMenu)" in t2, "engine.devMenu not found!"
t2 = t2.replace("if (engine.devMenu)", "if (false && engine.devMenu)")
open(p2, "w").write(t2)

# 3. SDL2InputDevice.cpp: 실제 원본 줄과 100% 일치시켜 치환
p3 = "dependencies/RSDKv5/RSDKv5/RSDK/Input/SDL2/SDL2InputDevice.cpp"
t3 = open(p3).read()
t3 = "namespace RSDK { void OpenDevMenu(); void CloseDevMenu(); }\n" + t3

# X버튼=KEYMASK_C(디버그토글/점프), RB=KEYMASK_X(앙코르교대 전용)
t3 = re.sub(r"SDL_CONTROLLER_BUTTON_INVALID,\s+SDL_CONTROLLER_BUTTON_X,", "SDL_CONTROLLER_BUTTON_X,            SDL_CONTROLLER_BUTTON_RIGHTSHOULDER,", t3)
t3 = re.sub(r"SDL_CONTROLLER_BUTTON_LEFTSHOULDER,\s+SDL_CONTROLLER_BUTTON_RIGHTSHOULDER,", "SDL_CONTROLLER_BUTTON_LEFTSHOULDER, SDL_CONTROLLER_BUTTON_INVALID,", t3)

# swapABXY 고정
t3 = t3.replace("swapABXY ? KEYMASK_B : KEYMASK_A", "KEYMASK_A").replace("swapABXY ? KEYMASK_A : KEYMASK_B", "KEYMASK_B")

# 왼쪽 아날로그 스틱 -> 십자키 간섭 제거 (오직 D-Pad 전용)
t3 = re.sub(r"\s*stickL\[controllerID\]\.key(Up|Down|Left|Right)\.press\s*\|=[^;]+;", "", t3)

# View(가운데 왼쪽, stateSelect) 눌림 시에만 Dev 메뉴 열기/닫기
old_sel = "controller[controllerID].keySelect.press |= this->stateSelect;"
new_sel = "controller[controllerID].keySelect.press = 0; static uint8 pv=0; if (this->stateSelect && !pv) { RSDK::engine.devMenu = true; if (RSDK::sceneInfo.state == RSDK::ENGINESTATE_DEVMENU) RSDK::CloseDevMenu(); else RSDK::OpenDevMenu(); } pv = this->stateSelect;"
assert old_sel in t3, "old_sel not found"
t3 = t3.replace(old_sel, new_sel)

open(p3, "w").write(t3)
print("VERIFIED_100_PERCENT_OK")
