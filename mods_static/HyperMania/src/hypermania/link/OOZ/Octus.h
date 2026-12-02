#pragma once

extern ObjectOctus* Octus;
// [Modernized: uses native Octus_State_Shot]

void Octus_EnemyInfoHook();

#define OBJ_OCTUS_SETUP \
  IMPORT_PUBLIC_FUNC(Octus_State_Shot); \
  REGISTER_ENEMY(Octus)