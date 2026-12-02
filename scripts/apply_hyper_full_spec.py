import re

p1 = "mods_static/HyperMania/src/hypermania/mod/Global/Player.c"
s1 = open(p1, encoding="utf-8").read()

old_block = """    if (!ext->is_hyper
        && (HM_globals->currentSave->superEmeralds == 0b01111111 || SceneInfo->debugMode)
        && ((!HM_globals->config.twoHeavensMode && HM_globals->currentSave->superEmeralds == 0b01111111) ||
            (self->superState == SUPERSTATE_SUPER && self->up && controller->keyY.press))) {"""

new_block = """    bool32 hasEmeralds = SceneInfo->debugMode;
    if (HM_globals && HM_globals->currentSave && (HM_globals->currentSave->superEmeralds == 0x7F)) hasEmeralds = true;
    if (SaveGame && SaveGame->saveRAM && (SaveGame->saveRAM->collectedEmeralds == 0x7F)) hasEmeralds = true;
    if (!self->onGround && controller->keyY.press) {
        if (self->up && hasEmeralds) {
            if (self->superState != SUPERSTATE_SUPER) Player_TryTransform(self, 0);
            self->superState = SUPERSTATE_SUPER;
            ext->is_hyper = true;
            ext->can_dash = true;
        } else if (!self->up) {
            if (self->superState == SUPERSTATE_SUPER) {
                self->superState = SUPERSTATE_NONE;
                ext->is_hyper = false;
            } else if (hasEmeralds) {
                ext->is_hyper = false;
                Player_TryTransform(self, 0);
                self->superState = SUPERSTATE_SUPER;
            }
        }
    }
    if (ext->is_hyper && self->superState == SUPERSTATE_SUPER) {
        if (self->topSpeed < 0xB8000) self->topSpeed = 0xB8000;
        if (self->acceleration < 0x3000) self->acceleration = 0x3000;
        if (self->airAcceleration < 0x4800) self->airAcceleration = 0x4800;
        if (self->jumpStrength < 0x88000) self->jumpStrength = 0x88000;
        if (self->characterID == ID_SONIC) ext->can_dash = true;
    }
    if (self == RSDK_GET_ENTITY(SLOT_PLAYER1, Player)) {
        EntityPlayer *p2 = RSDK_GET_ENTITY(SLOT_PLAYER2, Player);
        PlayerExt *ext2 = p2 ? (PlayerExt *)GetExtMem(SLOT_PLAYER2) : NULL;
        if (p2 && p2->classID == Player->classID && ext2) {
            if (self->superState == SUPERSTATE_SUPER) {
                if (p2->superState != SUPERSTATE_SUPER) p2->superState = SUPERSTATE_SUPER;
                ext2->is_hyper = ext->is_hyper;
                if (ext2->is_hyper) {
                    if (p2->topSpeed < 0xB8000) p2->topSpeed = 0xB8000;
                    if (p2->acceleration < 0x3000) p2->acceleration = 0x3000;
                    if (p2->airAcceleration < 0x4800) p2->airAcceleration = 0x4800;
                    if (p2->jumpStrength < 0x88000) p2->jumpStrength = 0x88000;
                    if (p2->characterID == ID_SONIC) ext2->can_dash = true;
                }
            } else if (p2->superState == SUPERSTATE_SUPER) {
                p2->superState = SUPERSTATE_NONE;
                ext2->is_hyper = false;
            }
        }
    }
    if (!ext->is_hyper && hasEmeralds && self->superState == SUPERSTATE_SUPER && self->up && controller->keyY.press) {"""

s1, n = re.subn(r"if\s*\(!ext->is_hyper[\s\S]*?controller->keyY\.press\)\)\)\s*\{", new_block, s1, count=1); assert n == 1
s1 = s1.replace("if (sidekick_ext && ext->prev_ID == RSDK_GET_ENTITY(SLOT_PLAYER2, Player)->characterID) {\n            sidekick_ext->is_hyper = true;",
                "if (sidekick_ext && ext->prev_ID == RSDK_GET_ENTITY(SLOT_PLAYER2, Player)->characterID) {\n            bool32 tmp_h = ext->is_hyper; ext->is_hyper = sidekick_ext->is_hyper; sidekick_ext->is_hyper = tmp_h;")
open(p1, "w", encoding="utf-8").write(s1)

p2 = "mods_static/HyperMania/src/hypermania/new/Global/SuperFlicky.c"
s2 = open(p2, encoding="utf-8").read()
s2 = s2.replace("self->instanceCooldown[i] = 120;", "self->instanceCooldown[i] = 6;")
s2 = s2.replace("self->instanceCooldown[slot] = 12;", "self->instanceCooldown[slot] = 2;")
open(p2, "w", encoding="utf-8").write(s2)

p3 = "SonicMania/Objects/Global/Player.c"
s3 = open(p3, encoding="utf-8").read()
s3 = re.sub(r'(\+\+self->abilityTimer;|self->abilityTimer\+\+;)', 'self->abilityTimer = 0; // infinite Tails flight', s3)
open(p3, "w", encoding="utf-8").write(s3)
print("ALL_HYPER_SPECS_PATCHED_OK")
