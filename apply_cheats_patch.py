with open("SonicMania/Objects/Global/Player.c", "r", encoding="utf-8", errors="ignore") as f:
    text = f.read()

helper = """#include "Game.h"

static bool32 IsCheatModActive(const char *folderName)
{
    int32 count = Mod.GetModCount(true);
    for (int32 i = 0; i < count; ++i) {
        const char *id = Mod.GetModIDByIndex(i);
        if (id && strcmp(id, folderName) == 0)
            return true;
    }
    return false;
}
"""

assert '#include "Game.h"' in text
text = text.replace('#include "Game.h"', helper, 1)

assert "bool32 Player_Hurt(EntityPlayer *player, void *e)\n{" in text
text = text.replace(
    "bool32 Player_Hurt(EntityPlayer *player, void *e)\n{",
    "bool32 Player_Hurt(EntityPlayer *player, void *e)\n{\n    if (IsCheatModActive(\"Cheat 2 - God Mode\"))\n        return false;",
    1
)

assert "if (--self->superRingLossTimer <= 0) {" in text
text = text.replace(
    "if (--self->superRingLossTimer <= 0) {",
    "if (!IsCheatModActive(\"Cheat 3 - Super No Drain\") && --self->superRingLossTimer <= 0) {",
    1
)

target_update = "void Player_Update(void)\n{\n    RSDK_THIS(Player);"
assert target_update in text
text = text.replace(
    target_update,
    target_update + """
    if (IsCheatModActive("Cheat 1 - 999 Rings") && self->rings != 999)
        self->rings = 999;
    if (IsCheatModActive("Cheat 4 - Stop Timer")) {
        SceneInfo->milliseconds = 0;
        SceneInfo->seconds      = 0;
        SceneInfo->minutes      = 0;
    }
    if (IsCheatModActive("Cheat 5 - 7 Emeralds") && SaveGame->saveRAM)
        SaveGame->saveRAM->collectedEmeralds = 0x7F;""",
    1
)

with open("SonicMania/Objects/Global/Player.c", "w", encoding="utf-8") as f:
    f.write(text)

print("CHEATS_5_MODS_PATCHED_OK")
