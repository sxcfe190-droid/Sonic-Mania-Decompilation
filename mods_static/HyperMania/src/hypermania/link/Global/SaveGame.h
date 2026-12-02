#pragma once
// [Modernized: uses native SaveGame_GetSaveRAM]
// [Modernized: uses native SaveGame_SaveGameState]
// [Modernized: uses native SaveGame_GetDataPtr]

#define OBJ_SAVE_SETUP \
  IMPORT_PUBLIC_FUNC(SaveGame_GetSaveRAM); \
  IMPORT_PUBLIC_FUNC(SaveGame_SaveGameState); \
  IMPORT_PUBLIC_FUNC(SaveGame_GetDataPtr)