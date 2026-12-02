#pragma once

extern ObjectNewtron* Newtron;
// [Modernized: uses native Newtron_State_StartFly]
// [Modernized: uses native Newtron_State_Fly]
// [Modernized: uses native Newtron_State_Shoot]

void Newtron_EnemyInfoHook();

#define OBJ_NEWTRON_SETUP \
  IMPORT_PUBLIC_FUNC(Newtron_State_StartFly); \
  IMPORT_PUBLIC_FUNC(Newtron_State_Fly); \
  IMPORT_PUBLIC_FUNC(Newtron_State_Shoot); \
  REGISTER_ENEMY(Newtron)