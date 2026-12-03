import os, re

def patch_file(path, fn):
    with open(path, "r", encoding="utf-8") as f:
        orig = f.read()
    new = fn(orig)
    assert new != orig, f"Patch failed or already applied on {path}"
    with open(path, "w", encoding="utf-8") as f:
        f.write(new)
    print(f"[OK] Patched {path}")

# 1. UFO_Player.c: Hyper transform (Air Up+Y), all-char abilities, invincibility, all-map out-of-bounds prevention
def patch_ufo_player(txt):
    header_inject = """#include "Game.h"

static bool32 s_ufoHyper = false;
static int32 s_ufoSafeX = 0;
static int32 s_ufoSafeY = 0;
static int32 s_ufoSafeAngle = 0x200;
static uint32 s_ufoPalTick = 0;
bool32 UFO_IsHyperActive(void) { return s_ufoHyper; }
"""
    txt = txt.replace('#include "Game.h"', header_inject, 1)

    create_inject = """        s_ufoHyper = false;
        s_ufoSafeX = self->position.x;
        s_ufoSafeY = self->position.y;
        s_ufoSafeAngle = self->angle;
        RSDK.SetModelAnimation(UFO_Player->jogModel, &self->animator, 128, 0, true, 0);"""
    txt = txt.replace('        RSDK.SetModelAnimation(UFO_Player->jogModel, &self->animator, 128, 0, true, 0);', create_inject, 1)

    input_inject = """    RSDKControllerState *controller = &ControllerInfo[self->controllerID];
    if (!self->onGround && controller->keyY.press) {
        if (self->up) {
            if (!s_ufoHyper) {
                s_ufoHyper = true;
                RSDK.PlaySfx(UFO_Player->sfxCharge, false, 0xFF);
            }
        } else if (s_ufoHyper) {
            s_ufoHyper = false;
        }
    }
    if (s_ufoHyper) {
        ++s_ufoPalTick;
        if (UFO_Setup->machLevel < 2) {
            UFO_Setup->machLevel = 2;
            UFO_Player_ChangeMachState();
        }
        int32 hyperMax = (UFO_Player->maxSpeed * 8) / 5;
        if (self->groundVel < hyperMax) self->groundVel += 0x2800;
        if (self->groundVel > hyperMax) self->groundVel = hyperMax;
        int32 charID = GET_CHARACTER_ID(1);
        if (!self->onGround) {
            if (charID == ID_SONIC && self->jumpPress) {
                self->groundVel = (UFO_Player->maxSpeed * 9) / 5;
                self->gravityStrength = 0x4000;
                RSDK.PlaySfx(UFO_Player->sfxCharge, false, 0xFF);
            } else if (charID == ID_TAILS && (controller->keyA.down || controller->keyB.down || controller->keyC.down || controller->keyX.down)) {
                if (self->gravityStrength < 0x8000) self->gravityStrength = 0x8000;
            } else if ((charID == ID_KNUCKLES || charID == ID_RAY) && (controller->keyA.down || controller->keyB.down || controller->keyC.down || controller->keyX.down)) {
                if (self->gravityStrength < 0) self->gravityStrength = 0;
            } else if (charID == ID_MIGHTY && self->down) {
                self->gravityStrength = -0x30000;
            }
        }
    }"""
    txt = txt.replace('    RSDKControllerState *controller = &ControllerInfo[self->controllerID];', input_inject, 1)

    oob_old = """    uint16 tile = RSDK.GetTile(UFO_Setup->playFieldLayer, self->position.x >> 20, self->position.y >> 20);
    if (tile == (uint16)-1) {
        if (++self->courseOutTimer >= 2) {
            self->interaction = 0;
            self->timer       = 0;
            self->state       = UFO_Player_State_CourseOut;
            UFO_Camera->state = UFO_Camera_State_CourseOut;

            if (!UFO_Setup->timedOut)
                RSDK.PlaySfx(UFO_Player->sfxDrop, false, 0xFF);

            return;
        }
    }
    else {
        self->courseOutTimer = 0;
    }"""
    oob_new = """    uint16 tile = RSDK.GetTile(UFO_Setup->playFieldLayer, self->position.x >> 20, self->position.y >> 20);
    if (tile == (uint16)-1) {
        self->courseOutTimer = 0;
        self->position.x = s_ufoSafeX;
        self->position.y = s_ufoSafeY;
        if (self->height < 0x180000) self->height = 0x180000;
        if (self->gravityStrength < 0) self->gravityStrength = 0x10000;
        self->angle = (self->angle + 0x10) & 0x3FF;
    }
    else {
        self->courseOutTimer = 0;
        s_ufoSafeX = self->position.x;
        s_ufoSafeY = self->position.y;
        s_ufoSafeAngle = self->angle;
    }"""
    pat = re.compile(r'    uint16 tile = RSDK\.GetTile\(UFO_Setup->playFieldLayer, self->position\.x >> 20, self->position\.y >> 20\);\s*if \(tile == \(uint16\)-1\) \{.*?\}\s*else \{\s*self->courseOutTimer = 0;\s*\}', re.S)
    assert pat.search(txt), "OOB regex not found"
    txt = pat.sub(oob_new, txt, 1)

    trip_inject = """void UFO_Player_State_Trip(void)
{
    RSDK_THIS(UFO_Player);
    if (s_ufoHyper) {
        self->timer = 0;
        self->state = UFO_Player_State_Run;
        return;
    }"""
    txt = txt.replace("""void UFO_Player_State_Trip(void)
{
    RSDK_THIS(UFO_Player);""", trip_inject, 1)

    draw_old = "                                   &self->matNormal, 0xFFFFFF);"
    draw_new = "                                   &self->matNormal, s_ufoHyper ? (0xFF8080 | (((s_ufoPalTick * 29) & 0xFF) << 8) | ((s_ufoPalTick * 53) & 0xFF)) : 0xFFFFFF);"
    txt = txt.replace(draw_old, draw_new)
    return txt

# 2. UFO_Setup.c: Unlimited time (no ring drain)
def patch_ufo_setup(txt):
    old = """    if (++self->timer == 60) {
        self->timer = 0;

        if (UFO_Setup->rings > 0 && SceneInfo->timeEnabled)
            UFO_Setup->rings--;"""
    new = """        if (++self->timer == 60) {
            self->timer = 0;
        if (UFO_Setup->rings < 50) UFO_Setup->rings = 50;
        if (false && UFO_Setup->rings > 0 && SceneInfo->timeEnabled)
            UFO_Setup->rings--;"""
    assert old in txt, "UFO_Setup timer block not found"
    return txt.replace(old, new, 1)

# 3. UFO_Sphere.c: Invincible against spikes/obstacles while Hyper
def patch_ufo_sphere(txt):
    header = '#include "Game.h"\nextern bool32 UFO_IsHyperActive(void);\n'
    txt = txt.replace('#include "Game.h"\n', header, 1)
    txt = txt.replace('player->state = UFO_Player_State_Trip;', 'if (!UFO_IsHyperActive()) player->state = UFO_Player_State_Trip;')
    return txt

# 4. BSS_Player.c & BSS_Setup.c: Hyper transform (Air Up+Y), all-char abilities, Red Sphere invincibility
def patch_bss_player(txt):
    header = """#include "Game.h"

bool32 g_bssHyper = false;
static uint32 s_bssPalTick = 0;
"""
    txt = txt.replace('#include "Game.h"', header, 1)
    txt = txt.replace('    if (!SceneInfo->inEditor) {', '    if (!SceneInfo->inEditor) {\n        g_bssHyper = false;', 1)

    upd_inject = """    EntityBSS_Setup *setup = RSDK_GET_ENTITY(SLOT_BSS_SETUP, BSS_Setup);

    StateMachine_Run(self->stateInput);

    if (!self->sidekick && self->controllerID < PLAYER_COUNT) {
        RSDKControllerState *ctrl = &ControllerInfo[self->controllerID];
        if (!self->onGround && ctrl->keyY.press) {
            if (self->up) {
                g_bssHyper = true;
                RSDK.PlaySfx(BSS_Player->sfxJump, false, 255);
            } else if (g_bssHyper) {
                g_bssHyper = false;
            }
        }
    }
    if (g_bssHyper) {
        ++s_bssPalTick;
        int32 charID = GET_CHARACTER_ID(1);
        RSDKControllerState *ctrl = (self->controllerID < PLAYER_COUNT) ? &ControllerInfo[self->controllerID] : NULL;
        if (!self->onGround && ctrl) {
            if (charID == ID_SONIC && self->jumpPress) {
                setup->globeSpeed = (setup->globeSpeed >= 0) ? 0x18 : -0x18;
                self->velocity.y = -TO_FIXED(4);
            } else if ((charID == ID_TAILS || charID == ID_RAY || charID == ID_KNUCKLES) && (ctrl->keyA.down || ctrl->keyB.down || ctrl->keyC.down || ctrl->keyX.down)) {
                if (self->velocity.y > 0) self->velocity.y = 0;
            }
        }
        if (setup->globeSpeed > 0 && setup->globeSpeed < 0x12) setup->globeSpeed = 0x12;
        if (setup->globeSpeed < 0 && setup->globeSpeed > -0x12) setup->globeSpeed = -0x12;
    }"""
    old_upd = """    EntityBSS_Setup *setup = RSDK_GET_ENTITY(SLOT_BSS_SETUP, BSS_Setup);

    StateMachine_Run(self->stateInput);"""
    assert old_upd in txt, "BSS_Player_Update anchor not found"
    txt = txt.replace(old_upd, upd_inject, 1)

    draw_old = """    RSDK.DrawSprite(&self->animator, &drawPos, true);"""
    draw_new = """    if (g_bssHyper) {
        self->inkEffect = INK_ADD;
        self->alpha = 0xC0 + ((s_bssPalTick & 7) << 3);
    } else {
        self->inkEffect = INK_NONE;
        self->alpha = 0xFF;
    }
    RSDK.DrawSprite(&self->animator, &drawPos, true);"""
    txt = txt.replace(draw_old, draw_new, 1)
    return txt

def patch_bss_setup(txt):
    header = '#include "Game.h"\nextern bool32 g_bssHyper;\n'
    txt = txt.replace('#include "Game.h"\n', header, 1)
    old_red = """        case BSS_SPHERE_RED:
            if (self->state != BSS_Setup_State_GlobeExit && self->globeTimer < 32) {"""
    new_red = """        case BSS_SPHERE_RED:
            if (!g_bssHyper && self->state != BSS_Setup_State_GlobeExit && self->globeTimer < 32) {"""
    assert old_red in txt, "BSS_SPHERE_RED block not found"
    return txt.replace(old_red, new_red, 1)

patch_file("SonicMania/Objects/UFO/UFO_Player.c", patch_ufo_player)
patch_file("SonicMania/Objects/UFO/UFO_Setup.c", patch_ufo_setup)
patch_file("SonicMania/Objects/UFO/UFO_Sphere.c", patch_ufo_sphere)
patch_file("SonicMania/Objects/BSS/BSS_Player.c", patch_bss_player)
patch_file("SonicMania/Objects/BSS/BSS_Setup.c", patch_bss_setup)
