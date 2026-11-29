import re

def patch_regex(path, replacements):
    with open(path, "r", encoding="utf-8", errors="ignore") as f:
        text = f.read()
    for pat, repl in replacements:
        new_text, count = re.subn(pat, repl, text, count=1)
        assert count == 1, f"Pattern not matched in {path}: {pat}"
        text = new_text
    with open(path, "w", encoding="utf-8") as f:
        f.write(text)
    print(f"Patched {path} OK")

# 1. GameVariables.h
patch_regex("SonicMania/GameVariables.h", [
    (r"(ID_RAY\s*=\s*1\s*<<\s*4,)", r"\1\n    ID_AMY      = 1 << 5,")
])

# 2. Player.h
patch_regex("SonicMania/Objects/Global/Player.h", [
    (r"(uint16\s+rayFrames;)", r"\1\n    uint16 amyFrames;"),
    (r"(uint16\s+sfxPeelCharge;)", r"\1\n    uint16 sfxAmyHammer;"),
    (r"(void\s+Player_JumpAbility_Ray\(void\);)", r"\1\nvoid Player_JumpAbility_Amy(void);")
])

# 3. Player.c
patch_regex("SonicMania/Objects/Global/Player.c", [
    (
        r'(case ID_RAY:\s*Player->rayFrames\s*=\s*RSDK\.LoadSpriteAnimation\("Players/Ray\.bin",\s*SCOPE_STAGE\);\s*break;)',
        r'\1\n            case ID_AMY: Player->amyFrames = RSDK.LoadSpriteAnimation("Players/Amy.bin", SCOPE_STAGE); break;'
    ),
    (
        r'(case ID_RAY:\s*Player->rayFrames\s*=\s*RSDK\.LoadSpriteAnimation\("Players/Ray\.bin",\s*SCOPE_STAGE\);\s*break;)',
        r'\1\n        case ID_AMY: Player->amyFrames = RSDK.LoadSpriteAnimation("Players/Amy.bin", SCOPE_STAGE); break;'
    ),
    (
        r'(case ID_RAY:\s*Player->rayFrames\s*=\s*RSDK\.LoadSpriteAnimation\("Players/Ray\.bin",\s*SCOPE_STAGE\);\s*break;)',
        r'\1\n            case ID_AMY:\n                Player->amyFrames = RSDK.LoadSpriteAnimation("Players/Amy.bin", SCOPE_STAGE);\n                break;'
    ),
    (
        r'(Player->sfxPeelCharge\s*=\s*RSDK\.GetSfx\("Global/PeelCharge\.wav"\);)',
        r'\1\n    Player->sfxAmyHammer     = RSDK.GetSfx("Amy/AmyHammerFly.wav");'
    ),
    (
        r'(case ID_RAY:\s*self->aniFrames\s*=\s*Player->rayFrames;[\s\S]*?break;)',
        r'\1\n        case ID_AMY:\n            self->aniFrames     = Player->amyFrames;\n            self->tailFrames    = -1;\n            self->jumpOffset    = TO_FIXED(5);\n            self->stateAbility  = Player_JumpAbility_Amy;\n            self->sensorY       = TO_FIXED(20);\n            break;'
    ),
    (
        r'(case ID_RAY:\s*self->stateAbility\s*=\s*Player_JumpAbility_Ray;\s*break;)',
        r'\1\n        case ID_AMY: self->stateAbility = Player_JumpAbility_Amy; break;'
    ),
    (
        r'(case ID_RAY:\s*tablePtr\s*=\s*Player->rayPhysicsTable;\s*break;)',
        r'\1\n        case ID_AMY: tablePtr = Player->sonicPhysicsTable; break;'
    ),
    (
        r'(case ID_RAY:\s*player->aniFrames\s*=\s*Player->rayFrames;\s*break;)',
        r'\1\n        case ID_AMY:\n            player->aniFrames = Player->amyFrames;\n            break;'
    ),
    (
        r'(void\s+Player_JumpAbility_Sonic\(void\))',
        r'void Player_JumpAbility_Amy(void)\n{\n    RSDK_THIS(Player);\n    if (self->jumpPress) {\n        self->jumpAbilityState = 1;\n        self->attacking = true;\n        RSDK.SetSpriteAnimation(self->aniFrames, 44, &self->animator, true, 0);\n        RSDK.PlaySfx(Player->sfxAmyHammer, false, 255);\n    }\n}\n\n\1'
    )
])

# 4. UISaveSlot.c
patch_regex("SonicMania/Objects/Menu/UISaveSlot.c", [
    (r"(case 5:\s*return ID_RAY;)", r"\1\n        case 6: return ID_AMY;"),
    (r"(case ID_RAY:\s*return 5;)", r"\1\n        case ID_AMY: return 6;"),
    (r"(case ID_RAY:\s*animator->frameID\s*=\s*4;\s*break;)", r"\1\n        case ID_AMY: animator->frameID = 5; break;"),
    (r"(case ID_RAY:\s*playerID\s*=\s*5;\s*break;)", r"\1\n        case ID_AMY: playerID = 6; break;"),
    (r"(case ID_RAY:\s*playerID\s*=\s*4;\s*break;)", r"\1\n        case ID_AMY: playerID = 5; break;")
])

# 5. Announcer.c
patch_regex("SonicMania/Objects/Global/Announcer.c", [
    (r"(case ID_RAY:\s*frame\s*=\s*4;\s*break;)", r"\1\n        case ID_AMY: frame = 5; break;")
])

print("ALL_AMY_PATCHES_VERIFIED_OK")
