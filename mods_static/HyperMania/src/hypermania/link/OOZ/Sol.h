#pragma once

extern ObjectSol* Sol;
// [Modernized: uses native Sol_State_Moving]
// [Modernized: uses native Sol_State_ShootingOrbs]
// [Modernized: uses native Sol_State_NoOrbs]
// [Modernized: uses native Sol_State_ActiveFireball]

void Sol_EnemyInfoHook();

#define OBJ_SOL_SETUP \
  IMPORT_PUBLIC_FUNC(Sol_State_Moving); \
  IMPORT_PUBLIC_FUNC(Sol_State_ShootingOrbs); \
  IMPORT_PUBLIC_FUNC(Sol_State_NoOrbs); \
  IMPORT_PUBLIC_FUNC(Sol_State_ActiveFireball); \
  REGISTER_ENEMY(Sol)
