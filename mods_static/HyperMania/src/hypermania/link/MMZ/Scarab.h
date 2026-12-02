#pragma once

extern ObjectScarab* Scarab;
// [Modernized: uses native Scarab_HandlePlayerRelease]

void Scarab_EnemyInfoHook();

#define OBJ_SCARAB_SETUP \
  IMPORT_PUBLIC_FUNC(Scarab_HandlePlayerRelease); \
  REGISTER_ENEMY(Scarab)