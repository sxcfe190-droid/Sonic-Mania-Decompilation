#pragma once

extern ObjectPhantomShinobi* PhantomShinobi;
// [Modernized: uses native PhantomShinobi_State_SetupAttack]
// [Modernized: uses native PhantomShinobi_State_Moving]
// [Modernized: uses native PhantomShinobi_State_PrepareFinAttack]
// [Modernized: uses native PhantomShinobi_State_ExtendFins]
// [Modernized: uses native PhantomShinobi_State_RetractFins]
// [Modernized: uses native PhantomShinobi_Hit]

void PhantomShinobi_EnemyInfoHook();

#define OBJ_PHANTOMSHINOBI_SETUP \
  IMPORT_PUBLIC_FUNC(PhantomShinobi_State_SetupAttack); \
  IMPORT_PUBLIC_FUNC(PhantomShinobi_State_Moving); \
  IMPORT_PUBLIC_FUNC(PhantomShinobi_State_PrepareFinAttack); \
  IMPORT_PUBLIC_FUNC(PhantomShinobi_State_ExtendFins); \
  IMPORT_PUBLIC_FUNC(PhantomShinobi_State_RetractFins); \
  IMPORT_PUBLIC_FUNC(PhantomShinobi_Hit); \
  REGISTER_ENEMY(PhantomShinobi)