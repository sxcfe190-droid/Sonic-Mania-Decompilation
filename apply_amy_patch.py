import re

def patch_regex(path, replacements):
    with open(path, "r", encoding="utf-8", errors="ignore") as f:
        text = f.read()
    for pat, repl, cnt in replacements:
        new_text, count = re.subn(pat, repl, text, count=cnt)
        assert count >= 1, f"Pattern not matched in {path}: {pat}"
        text = new_text
    with open(path, "w", encoding="utf-8") as f:
        f.write(text)
    print(f"Patched {path} OK")

# 1. GameVariables.h
patch_regex("SonicMania/GameVariables.h", [
    (r"(ID_RAY\s*=\s*1\s*<<\s*4,)", r"\1\n    ID_AMY      = 1 << 5,", 1)
])

# 2. Player.h
patch_regex("SonicMania/Objects/Global/Player.h", [
    (r"(uint16\s+rayFrames;)", r"\1\n    uint16 amyFrames;", 1),
    (r"(uint16\s+sfxPeelCharge;)", r"\1\n    uint16 sfxAmyHammer;\n    uint16 sfxAmyHammerHit;", 1),
    (r"(void\s+Player_JumpAbility_Ray\(void\);)", r"\1\nvoid Player_JumpAbility_Amy(void);", 1)
])

# 3. Player.c
patch_regex("SonicMania/Objects/Global/Player.c", [
    (
        r'(case ID_RAY:\s*Player->rayFrames\s*=\s*RSDK\.LoadSpriteAnimation\("Players/Ray\.bin",\s*SCOPE_STAGE\);\s*break;)',
        r'\1\n        case ID_AMY: Player->amyFrames = RSDK.LoadSpriteAnimation("Players/Amy.bin", SCOPE_STAGE); break;',
        0
    ),
    (
        r'(case ID_SONIC:\s*for \(int32 c = 0; c < PLAYER_PRIMARY_COLOR_COUNT; \+\+c\) \{[\s\S]*?break;)',
        r'\1\n        case ID_AMY:\n            for (int32 c = 0; c < PLAYER_PRIMARY_COLOR_COUNT; ++c) {\n                colorStore[c] = RSDK.GetPaletteEntry(0, PLAYER_PALETTE_INDEX_SONIC + c);\n                RSDK.SetPaletteEntry(0, PLAYER_PALETTE_INDEX_SONIC + c, Player->superPalette_Sonic[c]);\n            }\n            RSDK.DrawSprite(&self->animator, NULL, false);\n            for (int32 c = 0; c < PLAYER_PRIMARY_COLOR_COUNT; ++c) RSDK.SetPaletteEntry(0, PLAYER_PALETTE_INDEX_SONIC + c, colorStore[c]);\n            break;',
        1
    ),
    (
        r'(Player->sfxPeelCharge\s*=\s*RSDK\.GetSfx\("Global/PeelCharge\.wav"\);)',
        r'\1\n    Player->sfxAmyHammer     = RSDK.GetSfx("Amy/AmyHammerFly.wav");\n    Player->sfxAmyHammerHit  = RSDK.GetSfx("Amy/AmyHammerHit.wav");',
        1
    ),
    (
        r'(case ID_RAY:\s*self->aniFrames\s*=\s*Player->rayFrames;[\s\S]*?break;)',
        r'\1\n        case ID_AMY:\n            self->aniFrames     = Player->amyFrames;\n            self->tailFrames    = -1;\n            self->jumpOffset    = TO_FIXED(5);\n            self->stateAbility  = Player_JumpAbility_Amy;\n            self->sensorY       = TO_FIXED(20);\n            break;',
        1
    ),
    (
        r'(case ID_RAY:\s*self->stateAbility\s*=\s*Player_JumpAbility_Ray;\s*break;)',
        r'\1\n        case ID_AMY: self->stateAbility = Player_JumpAbility_Amy; break;',
        1
    ),
    (
        r'(case ID_RAY:\s*tablePtr\s*=\s*Player->rayPhysicsTable;\s*break;)',
        r'\1\n        case ID_AMY: tablePtr = Player->sonicPhysicsTable; break;',
        1
    ),
    (
        r'(case ID_RAY:\s*player->aniFrames\s*=\s*Player->rayFrames;\s*break;)',
        r'\1\n        case ID_AMY:\n            player->aniFrames = Player->amyFrames;\n            break;',
        1
    ),
    (
        r'(void\s+Player_Action_Jump\(EntityPlayer\s*\*entity\)\s*\{)',
        r'''\1
    if (entity->characterID == ID_AMY) {
        if (entity->up && entity->groundVel == 0) {
            entity->invincibleTimer = MAX(entity->invincibleTimer, 24);
            RSDK.SetSpriteAnimation(entity->aniFrames, 49, &entity->animator, true, 0);
            RSDK.PlaySfx(Player->sfxAmyHammerHit, false, 255);
            return;
        }
        if (abs(entity->groundVel) >= TO_FIXED(6)) {
            RSDK.PlaySfx(Player->sfxAmyHammerHit, false, 255);
            entity->jumpStrength += TO_FIXED(1) + TO_FIXED(1) / 2;
        }
    }''',
        1
    ),
    (
        r'(void\s+Player_JumpAbility_Sonic\(void\))',
        r'''void Player_JumpAbility_Amy(void)
{
    RSDK_THIS(Player);
    if (self->jumpAbilityState == 0) {
        if (self->jumpPress) {
            self->jumpAbilityState = 1;
            self->invincibleTimer = MAX(self->invincibleTimer, 24);
            RSDK.SetSpriteAnimation(self->aniFrames, 50, &self->animator, true, 0);
            RSDK.PlaySfx(Player->sfxAmyHammer, false, 255);
        }
    }
    else if (self->jumpAbilityState == 1) {
        if (self->jumpHold && self->velocity.y > TO_FIXED(1)) {
            self->velocity.y = TO_FIXED(1);
            if (self->animator.animationID != 52) {
                RSDK.SetSpriteAnimation(self->aniFrames, 52, &self->animator, false, 0);
            }
        }
        if (self->onGround) {
            self->jumpAbilityState = 0;
            self->jumpStrength = TO_FIXED(6) + TO_FIXED(1) / 2;
            RSDK.PlaySfx(Player->sfxAmyHammerHit, false, 255);
        }
    }
}

\1''',
        1
    )
])

# 4. UISaveSlot.c
patch_regex("SonicMania/Objects/Menu/UISaveSlot.c", [
    (r"(case 5:\s*return ID_RAY;)", r"\1\n        case 6: return ID_AMY;", 1),
    (r"(case ID_RAY:\s*return 5;)", r"\1\n        case ID_AMY: return 6;", 1),
    (r"(case ID_RAY:\s*animator->frameID\s*=\s*4;\s*break;)", r"\1\n        case ID_AMY: animator->frameID = 5; break;", 1),
    (r"(case ID_RAY:\s*playerID\s*=\s*5;\s*break;)", r"\1\n        case ID_AMY: playerID = 6; break;", 1),
    (r"(case ID_RAY:\s*playerID\s*=\s*4;\s*break;)", r"\1\n        case ID_AMY: playerID = 5; break;", 1)
])

# 5. ItemBox.c
patch_regex("SonicMania/Objects/Global/ItemBox.c", [
    (r"(case 4:\s*Player_ChangeCharacter\(player,\s*ID_RAY\);\s*break;)", r"\1\n                case 5: Player_ChangeCharacter(player, ID_AMY); break;", 1)
])

# 6. SignPost.c
patch_regex("SonicMania/Objects/Global/SignPost.c", [
    (r"(case ID_RAY:\s*RSDK\.SetSpriteAnimation\(SignPost->aniFrames,\s*SIGNPOSTANI_RAY,\s*&self->facePlateAnimator,\s*true,\s*0\);\s*break;)", r"\1\n        case ID_AMY: RSDK.SetSpriteAnimation(SignPost->aniFrames, SIGNPOSTANI_RAY + 1, &self->facePlateAnimator, true, 0); break;", 0)
])

# 7. Announcer.c
patch_regex("SonicMania/Objects/Global/Announcer.c", [
    (r"(case ID_RAY:\s*frame\s*=\s*4;\s*break;)", r"\1\n        case ID_AMY: frame = 5; break;", 1)
])

print("100_PERCENT_AMY_PATCH_VERIFIED_OK")
