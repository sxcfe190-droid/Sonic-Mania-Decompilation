#pragma once

extern ObjectRing *Ring;

// Imported Functions
// [Modernized: uses native Ring_State_Lost]
// [Modernized: uses native Ring_Draw_Normal]
// [Modernized: uses native Ring_State_Sparkle]
// [Modernized: uses native Ring_Draw_Sparkle]
// [Modernized: uses native Ring_Collect]

#define OBJ_RING_SETUP \
  IMPORT_PUBLIC_FUNC(Ring_State_Lost); \
  IMPORT_PUBLIC_FUNC(Ring_State_Lost); \
  IMPORT_PUBLIC_FUNC(Ring_State_Sparkle); \
  IMPORT_PUBLIC_FUNC(Ring_Draw_Sparkle); \
  IMPORT_PUBLIC_FUNC(Ring_Collect); \
  MOD_REGISTER_OBJECT_HOOK(Ring)