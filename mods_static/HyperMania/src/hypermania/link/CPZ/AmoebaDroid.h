#pragma once

extern ObjectAmoebaDroid* AmoebaDroid;
// [Modernized: uses native AmoebaDroid_State_DropIn]
// [Modernized: uses native AmoebaDroid_State_DropIntoPool]
// [Modernized: uses native AmoebaDroid_State_SurfaceFromPool]
// [Modernized: uses native AmoebaDroid_State_ChooseAttack]
// [Modernized: uses native AmoebaDroid_State_ExitPool]
// [Modernized: uses native AmoebaDroid_State_BounceAttack]
// [Modernized: uses native AmoebaDroid_State_GatherBlobs]
// [Modernized: uses native AmoebaDroid_State_SpinBlobs]
// [Modernized: uses native AmoebaDroid_Hit]

void AmoebaDroid_EnemyInfoHook();

#define OBJ_AMOEBADROID_SETUP \
  IMPORT_PUBLIC_FUNC(AmoebaDroid_State_DropIn); \
  IMPORT_PUBLIC_FUNC(AmoebaDroid_State_DropIntoPool); \
  IMPORT_PUBLIC_FUNC(AmoebaDroid_State_SurfaceFromPool); \
  IMPORT_PUBLIC_FUNC(AmoebaDroid_State_ChooseAttack); \
  IMPORT_PUBLIC_FUNC(AmoebaDroid_State_ExitPool); \
  IMPORT_PUBLIC_FUNC(AmoebaDroid_State_BounceAttack); \
  IMPORT_PUBLIC_FUNC(AmoebaDroid_State_GatherBlobs); \
  IMPORT_PUBLIC_FUNC(AmoebaDroid_State_SpinBlobs); \
  IMPORT_PUBLIC_FUNC(AmoebaDroid_Hit); \
  REGISTER_ENEMY(AmoebaDroid)