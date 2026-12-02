#pragma once

extern ObjectHeavyRider* HeavyRider;
// [Modernized: uses native HeavyRider_State_Moving]
// [Modernized: uses native HeavyRider_State_Turning]
// [Modernized: uses native HeavyRider_Hit]

void HeavyRider_EnemyInfoHook();

#define OBJ_HEAVYRIDER_SETUP \
  IMPORT_PUBLIC_FUNC(HeavyRider_State_Moving); \
  IMPORT_PUBLIC_FUNC(HeavyRider_State_Turning); \
  IMPORT_PUBLIC_FUNC(HeavyRider_Hit); \
  REGISTER_ENEMY(HeavyRider)