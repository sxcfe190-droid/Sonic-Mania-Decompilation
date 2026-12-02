#pragma once

extern ObjectDERobot* DERobot;
// [Modernized: uses native DERobot_State_FallLand]
// [Modernized: uses native DERobot_State_Walk]
// [Modernized: uses native DERobot_State_ArmAttack]
// [Modernized: uses native DERobot_Hit]

void DERobot_EnemyInfoHook();

#define OBJ_DEROBOT_SETUP \
  IMPORT_PUBLIC_FUNC(DERobot_State_FallLand); \
  IMPORT_PUBLIC_FUNC(DERobot_State_Walk); \
  IMPORT_PUBLIC_FUNC(DERobot_State_ArmAttack); \
  IMPORT_PUBLIC_FUNC(DERobot_Hit); \
  REGISTER_ENEMY(DERobot)
