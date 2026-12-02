#pragma once

extern ObjectMeterDroid* MeterDroid;
// [Modernized: uses native MeterDroid_State_TurningValve]
// [Modernized: uses native MeterDroid_State_StopTurningValve]
// [Modernized: uses native MeterDroid_State_WatchPlatformsPopUp]
// [Modernized: uses native MeterDroid_State_Destroyed]
// [Modernized: uses native MeterDroid_State_FinishAct]
// [Modernized: uses native MeterDroid_Hit]

void MeterDroid_EnemyInfoHook();

#define OBJ_METERDROID_SETUP \
  IMPORT_PUBLIC_FUNC(MeterDroid_State_TurningValve); \
  IMPORT_PUBLIC_FUNC(MeterDroid_State_StopTurningValve); \
  IMPORT_PUBLIC_FUNC(MeterDroid_State_WatchPlatformsPopUp); \
  IMPORT_PUBLIC_FUNC(MeterDroid_State_Destroyed); \
  IMPORT_PUBLIC_FUNC(MeterDroid_State_FinishAct); \
  IMPORT_PUBLIC_FUNC(MeterDroid_Hit); \
  REGISTER_ENEMY(MeterDroid)