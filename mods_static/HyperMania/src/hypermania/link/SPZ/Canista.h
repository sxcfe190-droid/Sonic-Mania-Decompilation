#pragma once

extern ObjectCanista* Canista;
// [Modernized: uses native Canista_State_Moving]
// [Modernized: uses native Canista_State_Idle]

void Canista_EnemyInfoHook();

#define OBJ_CANISTA_SETUP \
  IMPORT_PUBLIC_FUNC(Canista_State_Moving); \
  IMPORT_PUBLIC_FUNC(Canista_State_Idle); \
  REGISTER_ENEMY(Canista)