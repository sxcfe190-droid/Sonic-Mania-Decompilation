#pragma once

extern ObjectDango* Dango;
// [Modernized: uses native Dango_State_Walking]
// [Modernized: uses native Dango_State_Turning]
// [Modernized: uses native Dango_State_Falling_Uncurled]
// [Modernized: uses native Dango_State_Curling]
// [Modernized: uses native Dango_State_Rolling]
// [Modernized: uses native Dango_State_Falling_Curled]
// [Modernized: uses native Dango_State_Uncurling]

void Dango_EnemyInfoHook();

#define OBJ_DANGO_SETUP \
  IMPORT_PUBLIC_FUNC(Dango_State_Walking); \
  IMPORT_PUBLIC_FUNC(Dango_State_Turning); \
  IMPORT_PUBLIC_FUNC(Dango_State_Falling_Uncurled); \
  IMPORT_PUBLIC_FUNC(Dango_State_Curling); \
  IMPORT_PUBLIC_FUNC(Dango_State_Rolling); \
  IMPORT_PUBLIC_FUNC(Dango_State_Falling_Curled); \
  IMPORT_PUBLIC_FUNC(Dango_State_Uncurling); \
  REGISTER_ENEMY(Dango)