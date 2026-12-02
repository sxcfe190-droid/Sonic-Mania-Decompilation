#pragma once

extern ObjectPhantomShield* PhantomShield;
extern ObjectPhantomEgg* PhantomEgg;
// [Modernized: uses native PhantomEgg_State_MoveAround]
// [Modernized: uses native PhantomEgg_State_Attack_Jumped]
// [Modernized: uses native PhantomEgg_State_Attack_JumpLand]
// [Modernized: uses native PhantomEgg_State_Attack_JumpAttack]
// [Modernized: uses native PhantomEgg_State_Attack_CableShock]
// [Modernized: uses native PhantomEgg_Hit]

void PhantomEgg_EnemyInfoHook();

#define OBJ_PHANTOMEGG_SETUP \
  MOD_REGISTER_OBJECT_HOOK(PhantomShield); \
  IMPORT_PUBLIC_FUNC(PhantomEgg_State_MoveAround); \
  IMPORT_PUBLIC_FUNC(PhantomEgg_State_Attack_Jumped); \
  IMPORT_PUBLIC_FUNC(PhantomEgg_State_Attack_JumpLand); \
  IMPORT_PUBLIC_FUNC(PhantomEgg_State_Attack_JumpAttack); \
  IMPORT_PUBLIC_FUNC(PhantomEgg_State_Attack_CableShock); \
  IMPORT_PUBLIC_FUNC(PhantomEgg_Hit); \
  REGISTER_ENEMY(PhantomEgg)