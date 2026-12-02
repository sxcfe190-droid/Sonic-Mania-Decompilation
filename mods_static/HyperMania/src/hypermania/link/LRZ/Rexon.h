#pragma once

extern ObjectRexon* Rexon;
// [Modernized: uses native Rexon_State_Hidden]
// [Modernized: uses native Rexon_State_Rising]
// [Modernized: uses native Rexon_State_Shooting]
// [Modernized: uses native Rexon_State_Destroyed]

void Rexon_EnemyInfoHook();

#define OBJ_REXON_SETUP \
  IMPORT_PUBLIC_FUNC(Rexon_State_Hidden); \
  IMPORT_PUBLIC_FUNC(Rexon_State_Rising); \
  IMPORT_PUBLIC_FUNC(Rexon_State_Shooting); \
  IMPORT_PUBLIC_FUNC(Rexon_State_Destroyed); \
  REGISTER_ENEMY(Rexon)