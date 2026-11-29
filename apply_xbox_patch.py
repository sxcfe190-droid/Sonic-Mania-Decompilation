import re
p1 = "dependencies/RSDKv5/RSDKv5/RSDK/User/Core/UserCore.cpp"
t1 = open(p1).read()
t1 = t1.replace("iniparser_getboolean(ini, \"Game:devMenu\", false)", "iniparser_getboolean(ini, \"Game:devMenu\", true)")
t1 = t1.replace("engine.devMenu = false;", "engine.devMenu = true;")
t1 = re.sub(r"defaultKeyMaps\[i\]\[[A-Z_]+\]", "0", t1)
open(p1, "w").write(t1)
open(p2, "w").write(open(p2).read().replace("case SDL_SCANCODE_ESCAPE:", "case SDL_SCANCODE_ESCAPE: break;"))
p3 = "dependencies/RSDKv5/RSDKv5/RSDK/Input/SDL2/SDL2InputDevice.cpp"
t3 = open(p3).read()
if "DevMenu_MainMenu" not in t3: t3 = "namespace RSDK { void DevMenu_MainMenu(); }\n" + t3
t3 = t3.replace("SDL_CONTROLLER_BUTTON_INVALID,      SDL_CONTROLLER_BUTTON_X", "SDL_CONTROLLER_BUTTON_X,            SDL_CONTROLLER_BUTTON_RIGHTSHOULDER")
t3 = t3.replace("SDL_CONTROLLER_BUTTON_LEFTSHOULDER, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER,", "SDL_CONTROLLER_BUTTON_LEFTSHOULDER, SDL_CONTROLLER_BUTTON_INVALID,")
t3 = re.sub(r"stickL\[controllerID\]\.key(Up|Down|Left|Right)\.press\s*\|=[^;]+;", "", t3)
t3 = t3.replace("controller[controllerID].keyStart.press |= this->stateStart;", "controller[controllerID].keyStart.press = this->stateStart;")
t3 = t3.replace("controller[controllerID].keySelect.press |= this->stateSelect;", "controller[controllerID].keySelect.press = 0; static uint8 pv=0; if(this->stateSelect && !pv && !RSDK::devMenu.state){RSDK::engine.devMenu=true; RSDK::DevMenu_MainMenu();} pv=this->stateSelect;")
open(p3, "w").write(t3)
p_in = "dependencies/RSDKv5/RSDKv5/RSDK/Input/Input.cpp"
tin = open(p_in).read().replace("case VK_ESCAPE:", "case 0xFFFE:")
open(p_in, "w").write(tin)
print("PATCH_OK")
