#pragma once

extern ObjectWoodrow* Woodrow;
// [Modernized: uses native Woodrow_State_Idle]
// [Modernized: uses native Woodrow_State_MoveUp]
// [Modernized: uses native Woodrow_State_MoveDown]

void Woodrow_EnemyInfoHook();

#define OBJ_WOODROW_SETUP \
  IMPORT_PUBLIC_FUNC(Woodrow_State_Idle); \
  IMPORT_PUBLIC_FUNC(Woodrow_State_MoveUp); \
  IMPORT_PUBLIC_FUNC(Woodrow_State_MoveDown); \
  REGISTER_ENEMY(Woodrow)