#pragma once

extern ObjectDBTower* DBTower;
// [Modernized: uses native DBTower_State_HandleBoss]
// [Modernized: uses native DBTower_State_Destroyed]

void DBTower_EnemyInfoHook();

#define OBJ_DBTOWER_SETUP \
  IMPORT_PUBLIC_FUNC(DBTower_State_HandleBoss); \
  IMPORT_PUBLIC_FUNC(DBTower_State_Destroyed); \
  REGISTER_ENEMY(DBTower)