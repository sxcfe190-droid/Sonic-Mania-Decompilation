import re
p1="dependencies/RSDKv5/RSDKv5/RSDK/User/Core/UserCore.cpp"
t=open(p1).read().replace("iniparser_getboolean(ini, \"Game:devMenu\", false)","iniparser_getboolean(ini, \"Game:devMenu\", true)")
for k in ["up","down","left","right","buttonA","buttonB","buttonC","buttonX","buttonY","buttonZ","start","select"]:
 t=re.sub(rf"(sprintf_s\(buffer,\s*sizeof\(buffer\),\s*\"Keyboard Map %d:{k}\",\s*i\);\s*[^;]+=\s*)[^;]+;",r"\g<1>0;",t)
open(p1,"w").write(t)
p2="dependencies/RSDKv5/RSDKv5/RSDK/Input/SDL2/SDL2InputDevice.cpp"
s=open(p2).read()
if "Debug.hpp" not in s: s="#include \"RSDK/Dev/Debug.hpp\"\n"+s
s=s.replace("KEYMASK_BUMPERR","KEYMASK_X").replace("swapABXY ? KEYMASK_Y : KEYMASK_X","KEYMASK_X").replace("swapABXY ? KEYMASK_X : KEYMASK_Y","KEYMASK_Y")
s=s.replace("keyUp.press |= this->stateUp;","keyUp.press = this->stateUp;").replace("keyDown.press |= this->stateDown;","keyDown.press = this->stateDown;").replace("keyLeft.press |= this->stateLeft;","keyLeft.press = this->stateLeft;").replace("keyRight.press |= this->stateRight;","keyRight.press = this->stateRight;")
s=s.replace("keyStart.press |= this->stateStart;","keyStart.press = this->stateStart;").replace("keySelect.press |= this->stateSelect;","keySelect.press = 0; static uint8 pv=0; if(this->stateSelect && !pv && !RSDK::devMenu.state){RSDK::engine.devMenu=true; RSDK::DevMenu_MainMenu();} pv=this->stateSelect;")
open(p2,"w").write(s)
print("ALL_OK")
