#include "SaveGame.h"

// [Modernized native ptr-ret: SaveGame_GetSaveRAM]
// [Modernized native C def: SaveGame_SaveGameState]
// [Modernized native ptr-ret: SaveGame_GetDataPtr]

SaveRAM* GetSaveRAM_Safe() {
	if (SaveGame_GetSaveRAM) return SaveGame_GetSaveRAM();
	return (SaveRAM*)((globals->saveSlotID == NO_SAVE_SLOT) ? globals->noSaveSlot : SaveGame_GetDataPtr(globals->saveSlotID, globals->gameMode == MODE_ENCORE));
}
