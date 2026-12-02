#pragma once

extern ObjectMegaChopper* MegaChopper;
// [Modernized: uses native MegaChopper_State_InWater]
// [Modernized: uses native MegaChopper_State_OutOfWater]

void MegaChopper_EnemyInfoHook();

#define OBJ_MEGACHOPPER_SETUP \
  IMPORT_PUBLIC_FUNC(MegaChopper_State_InWater); \
  IMPORT_PUBLIC_FUNC(MegaChopper_State_OutOfWater); \
  REGISTER_ENEMY(MegaChopper)