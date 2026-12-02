#pragma once

extern ObjectGachapandora* Gachapandora;
// [Modernized: uses native Gachapandora_StatePrize_DrillerMove]
// [Modernized: uses native Gachapandora_StatePrize_FireDropperMove]
// [Modernized: uses native Gachapandora_StatePrize_AmyWalk]
// [Modernized: uses native Gachapandora_StatePrize_AmyIdle]
// [Modernized: uses native Gachapandora_StatePrize_Destroyed]

void Gachapandora_EnemyInfoHook();

#define OBJ_GACHAPANDORA_SETUP \
  IMPORT_PUBLIC_FUNC(Gachapandora_StatePrize_DrillerMove); \
  IMPORT_PUBLIC_FUNC(Gachapandora_StatePrize_FireDropperMove); \
  IMPORT_PUBLIC_FUNC(Gachapandora_StatePrize_AmyWalk); \
  IMPORT_PUBLIC_FUNC(Gachapandora_StatePrize_AmyIdle); \
  IMPORT_PUBLIC_FUNC(Gachapandora_StatePrize_Destroyed); \
  REGISTER_ENEMY(Gachapandora)