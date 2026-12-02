#pragma once

extern ObjectShiversaw* Shiversaw;
// [Modernized: uses native Shiversaw_State_Idle]
// [Modernized: uses native Shiversaw_State_MoveToPlayer]
// [Modernized: uses native Shiversaw_State_HitRecoil]
// [Modernized: uses native Shiversaw_Hit]

void Shiversaw_EnemyInfoHook();

#define OBJ_SHIVERSAW_SETUP \
  IMPORT_PUBLIC_FUNC(Shiversaw_State_Idle); \
  IMPORT_PUBLIC_FUNC(Shiversaw_State_MoveToPlayer); \
  IMPORT_PUBLIC_FUNC(Shiversaw_State_HitRecoil); \
  IMPORT_PUBLIC_FUNC(Shiversaw_Hit); \
  REGISTER_ENEMY(Shiversaw)