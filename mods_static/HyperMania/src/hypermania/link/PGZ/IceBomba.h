#pragma once

extern ObjectIceBomba* IceBomba;
// [Modernized: uses native IceBomba_State_Flying]
// [Modernized: uses native IceBomba_State_Turning]
// [Modernized: uses native IceBomba_State_FlyAway]

void IceBomba_EnemyInfoHook();

#define OBJ_ICEBOMBA_SETUP \
  IMPORT_PUBLIC_FUNC(IceBomba_State_Flying); \
  IMPORT_PUBLIC_FUNC(IceBomba_State_Turning); \
  IMPORT_PUBLIC_FUNC(IceBomba_State_FlyAway); \
  REGISTER_ENEMY(IceBomba)