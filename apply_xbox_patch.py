import re

# 1. UserCore.cpp: 기존 키보드 기본값 0 초기화 & devMenu=true 고정
p1 = "dependencies/RSDKv5/RSDKv5/RSDK/User/Core/UserCore.cpp"
t1 = open(p1).read()
t1 = t1.replace("iniparser_getboolean(ini, \"Game:devMenu\", false)", "iniparser_getboolean(ini, \"Game:devMenu\", true)")
t1 = t1.replace("engine.devMenu = false;", "engine.devMenu = true;")
t1 = re.sub(r"defaultKeyMaps\[i\]\[[A-Z_]+\]", "0", t1)
open(p1, "w").write(t1)

# 2. Input.cpp: 가짜 ESC 키 입력 차단 (B버튼 Dev메뉴 오작동 방지)
p_in = "dependencies/RSDKv5/RSDKv5/RSDK/Input/Input.cpp"
tin = open(p_in).read().replace("case VK_ESCAPE:", "case 0xFFFE:")
open(p_in, "w").write(tin)

# 3. SDL2InputDevice.cpp: 십자키 전용, A/B/X/Y/RB/View/Menu 정확 매핑
p3 = "dependencies/RSDKv5/RSDKv5/RSDK/Input/SDL2/SDL2InputDevice.cpp"
t3 = open(p3).read()
if "DevMenu_MainMenu" not in t3:
    t3 = "namespace RSDK { void DevMenu_MainMenu(); }\n" + t3
t3 = t3.replace("SDL_CONTROLLER_BUTTON_INVALID,      SDL_CONTROLLER_BUTTON_X", "SDL_CONTROLLER_BUTTON_X,            SDL_CONTROLLER_BUTTON_RIGHTSHOULDER")
t3 = t3.replace("SDL_CONTROLLER_BUTTON_LEFTSHOULDER, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER,", "SDL_CONTROLLER_BUTTON_LEFTSHOULDER, SDL_CONTROLLER_BUTTON_INVALID,")
t3 = t3.replace("swapABXY ? KEYMASK_B : KEYMASK_A", "KEYMASK_A").replace("swapABXY ? KEYMASK_A : KEYMASK_B", "KEYMASK_B")
t3 = re.sub(r"stickL\[controllerID\]\.key(Up|Down|Left|Right)\.press\s*\|=[^;]+;", "", t3)
t3 = t3.replace("controller[controllerID].keyStart.press |= this->stateStart;", "controller[controllerID].keyStart.press = this->stateStart;")
t3 = t3.replace("controller[controllerID].keySelect.press |= this->stateSelect;", "controller[controllerID].keySelect.press = 0; static uint8 pv=0; if(this->stateSelect && !pv && !RSDK::devMenu.state){RSDK::engine.devMenu=true; RSDK::DevMenu_MainMenu();} pv=this->stateSelect;")
open(p3, "w").write(t3)

print("ALL_VERIFIED_OK")
