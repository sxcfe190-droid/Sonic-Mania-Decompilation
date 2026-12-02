p_path = "mods_static/HyperMania/src/hypermania/mod/Global/Player.c"
f_path = "mods_static/HyperMania/src/hypermania/new/Global/SuperFlicky.c"
with open(p_path, "r") as f: p = f.read()
with open(f_path, "r") as f: s = f.read()
old_tf = """    if (!ext) return;
    if (self->superState == SUPERSTATE_NONE) {
        ext->is_hyper = false;
        return;
    }

    // hyper transformation
    RSDKControllerState* controller = &ControllerInfo[self->controllerID];
    if (!ext->is_hyper
        && (HM_globals->currentSave->superEmeralds == 0b01111111 || SceneInfo->debugMode)
        && ((!HM_globals->config.twoHeavensMode && HM_globals->currentSave->superEmeralds == 0b01111111) || (self->superState == SUPERSTATE_SUPER && self->up && controller->keyY.press))) {"""
new_tf = """    if (!ext) return;
    SaveRAM *sram = SaveGame_GetSaveRAM();
    if (HM_globals->currentSave && ((sram && sram->collectedEmeralds == 0x7F) || SceneInfo->debugMode))
        HM_globals->currentSave->superEmeralds = 0b01111111;
    RSDKControllerState* controller = &ControllerInfo[self->controllerID];
    bool32 hasEmeralds = (HM_globals->currentSave && HM_globals->currentSave->superEmeralds == 0b01111111) || SceneInfo->debugMode;
    if (self == RSDK_GET_ENTITY(SLOT_PLAYER1, Player) && !self->onGround && controller->keyY.press && hasEmeralds) {
        if (self->up && !ext->is_hyper) {
            if (self->superState == SUPERSTATE_NONE) Player_TryTransform(self, 0);
            self->superState = SUPERSTATE_SUPER;
            ext->is_hyper = true; ext->can_dash = true;
            ext->blend.state = HYPERBLEND_FADEIN; ext->blend.amount = 0;
        } else if (self->superState != SUPERSTATE_NONE) {
            self->superState = SUPERSTATE_FADEOUT; ext->is_hyper = false;
        } else {
            Player_TryTransform(self, 0); ext->is_hyper = false;
        }
    }
    EntityPlayer *p1 = RSDK_GET_ENTITY(SLOT_PLAYER1, Player);
    if (self != p1 && p1) {
        PlayerExt *p1ext = (PlayerExt*)GetExtMem(SLOT_PLAYER1);
        if (p1->superState == SUPERSTATE_SUPER && self->superState == SUPERSTATE_NONE) Player_TryTransform(self, 0);
        else if (p1->superState == SUPERSTATE_NONE && self->superState == SUPERSTATE_SUPER) self->superState = SUPERSTATE_FADEOUT;
        if (p1ext) {
            if (p1ext->is_hyper && !ext->is_hyper) {
                ext->is_hyper = true; ext->can_dash = true;
                ext->blend.state = HYPERBLEND_FADEIN; ext->blend.amount = 0;
            } else if (!p1ext->is_hyper) ext->is_hyper = false;
        }
    }
    if (self->superState == SUPERSTATE_NONE) { ext->is_hyper = false; return; }
    if (ext->is_hyper) { ext->can_dash = true; if (self->jumpAbilityState == 0) self->jumpAbilityState = 1; }
    if (false) {"""
assert old_tf in p, "old_tf not found"
p = p.replace(old_tf, new_tf)
p = p.replace("self->velocity.x = 0x80000 *", "self->velocity.x = 0xA8000 *")
p = p.replace("self->velocity.y = 0x80000 *", "self->velocity.y = 0xA8000 *")
p = p.replace("? 0x90000 : 0x70000", "? 0xB0000 : 0x70000")
s = s.replace("instanceCooldown[i] = 120;", "instanceCooldown[i] = 15;")
s = s.replace("instanceCooldown[slot] = 12;", "instanceCooldown[slot] = 2;")
with open(p_path, "w") as f: f.write(p)
with open(f_path, "w") as f: f.write(s)
print("APPLIED_ALL_HYPER_FEATURES_OK")
