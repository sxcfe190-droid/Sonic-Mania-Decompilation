import os

# 1. UserCore.cpp: 기존 키보드 기본값 전부 0으로 제거 & devMenu=y 고정
user_core = "dependencies/RSDKv5/RSDKv5/RSDK/Core/UserCore.cpp"
with open(user_core, "r", encoding="utf-8") as f:
    txt = f.read()

txt = txt.replace('iniparser_getboolean(ini, "Game:devMenu", false)', 'iniparser_getboolean(ini, "Game:devMenu", true)')

for key_name in ["up", "down", "left", "right", "buttonA", "buttonB", "buttonC", "buttonX", "buttonY", "buttonZ", "start", "select"]:
    # Replace default key assignment patterns with 0
    import re
    txt = re.sub(rf'(sprintf_s\(buffer,\s*sizeof\(buffer\),\s*"Keyboard Map %d:{key_name}",\s*i\);\s*[^;]+=\s*)[^;]+;', r'\g<1>0;', txt)

with open(user_core, "w", encoding="utf-8") as f:
    f.write(txt)

# 2. SDL2InputDevice.cpp:
# - 십자키 전용 (아날로그 스틱 -> 십자키 합산 제거)
# - RB(RIGHTSHOULDER) -> KEYMASK_X (앙코르 교대 전용)
# - View(BACK) -> KEYMASK_SELECT (Dev 메뉴 호출 전용)
# - Menu(START) -> KEYMASK_START (일시정지)
# - swapABXY 강제 false (A=A, B=B, X=C, Y=Y 고정)
sdl_input = "dependencies/RSDKv5/RSDKv5/RSDK/Input/SDL2/SDL2InputDevice.cpp"
with open(sdl_input, "r", encoding="utf-8") as f:
    stxt = f.read()

# RB를 KEYMASK_X(앙코르 교대)로 매핑
stxt = stxt.replace("KEYMASK_BUMPERR", "KEYMASK_X")

# swapABXY 비활성화 (X=buttonC, Y=buttonY 고정)
stxt = stxt.replace("swapABXY ? KEYMASK_Y : KEYMASK_X", "KEYMASK_X")
stxt = stxt.replace("swapABXY ? KEYMASK_X : KEYMASK_Y", "KEYMASK_Y")

# 왼쪽 아날로그 스틱이 십자키(controller[controllerID].keyUp/Down/Left/Right)에 섞이는 현상 방지
# (stickL은 유지하되 십자키만 순수 D-Pad로 동작하도록)
old_dpad = """    controller[controllerID].keyUp.press |= this->stateUp;
    controller[controllerID].keyDown.press |= this->stateDown;
    controller[controllerID].keyLeft.press |= this->stateLeft;
    controller[controllerID].keyRight.press |= this->stateRight;"""

new_dpad = """    controller[controllerID].keyUp.press = this->stateUp;
    controller[controllerID].keyDown.press = this->stateDown;
    controller[controllerID].keyLeft.press = this->stateLeft;
    controller[controllerID].keyRight.press = this->stateRight;"""

stxt = stxt.replace(old_dpad, new_dpad)

# View(가운데 왼쪽, stateSelect) 눌림 시에만 Dev 메뉴 직접 호출 (B버튼 오작동 차단)
old_sel = """    controller[controllerID].keyStart.press |= this->stateStart;
    controller[controllerID].keySelect.press |= this->stateSelect;"""

new_sel = """    controller[controllerID].keyStart.press = this->stateStart;
    controller[controllerID].keySelect.press = 0;
    static uint8 prevViewBtn = 0;
    if (this->stateSelect && !prevViewBtn) {
        if (!devMenu.state) {
            engine.devMenu = true;
            RSDK::DevMenu_MainMenu();
        }
    }
    prevViewBtn = this->stateSelect;"""

stxt = stxt.replace(old_sel, new_sel)

with open(sdl_input, "w", encoding="utf-8") as f:
    f.write(stxt)

print("SUCCESS: Xbox controller & clean input patch applied!")
