#pragma once

extern ObjectMegaOctus* MegaOctus;
// [Modernized: uses native MegaOctus_State_EnterMegaOctus]
// [Modernized: uses native MegaOctus_State_OpenHatchAndLaugh]
// [Modernized: uses native MegaOctus_State_CloseHatch]
// [Modernized: uses native MegaOctus_State_DiveIntoOil]
// [Modernized: uses native MegaOctus_State_SpawnWeapons]
// [Modernized: uses native MegaOctus_State_CannonThenSpawnOrbs]
// [Modernized: uses native MegaOctus_StateOrb_Wait]
// [Modernized: uses native MegaOctus_StateOrb_FireShot]
// [Modernized: uses native MegaOctus_StateOrb_Idle]
// [Modernized: uses native MegaOctus_StateOrb_Destroyed]
// [Modernized: uses native MegaOctus_Hit]

void MegaOctus_EnemyInfoHook();

#define OBJ_MEGAOCTUS_SETUP \
  IMPORT_PUBLIC_FUNC(MegaOctus_Hit); \
  IMPORT_PUBLIC_FUNC(MegaOctus_State_OpenHatchAndLaugh); \
  IMPORT_PUBLIC_FUNC(MegaOctus_State_CloseHatch); \
  IMPORT_PUBLIC_FUNC(MegaOctus_State_DiveIntoOil); \
  IMPORT_PUBLIC_FUNC(MegaOctus_State_SpawnWeapons); \
  IMPORT_PUBLIC_FUNC(MegaOctus_State_CannonThenSpawnOrbs); \
  IMPORT_PUBLIC_FUNC(MegaOctus_StateOrb_Wait); \
  IMPORT_PUBLIC_FUNC(MegaOctus_StateOrb_FireShot); \
  IMPORT_PUBLIC_FUNC(MegaOctus_StateOrb_Idle); \
  IMPORT_PUBLIC_FUNC(MegaOctus_StateOrb_Destroyed); \
  REGISTER_ENEMY(MegaOctus)