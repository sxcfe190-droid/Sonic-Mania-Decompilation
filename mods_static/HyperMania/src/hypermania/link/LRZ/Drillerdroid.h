#pragma once

extern ObjectDrillerdroid* Drillerdroid;
// [Modernized: uses native Drillerdroid_State_SetupArena]
// [Modernized: uses native Drillerdroid_State_AwaitPlayer]
// [Modernized: uses native Drillerdroid_State_FinishDrilling]
// [Modernized: uses native Drillerdroid_State_JumpTargeting]
// [Modernized: uses native Drillerdroid_State_DecidingDropPos]
// [Modernized: uses native Drillerdroid_State_DropFailReset]
// [Modernized: uses native Drillerdroid_State_Destroyed]
// [Modernized: uses native Drillerdroid_State_Finish]
// [Modernized: uses native Drillerdroid_State_DropSignPost]
// [Modernized: uses native Drillerdroid_State_Target]
// [Modernized: uses native Drillerdroid_Hit]

void Drillerdroid_EnemyInfoHook();

#define OBJ_DRILLERDROID_SETUP \
  IMPORT_PUBLIC_FUNC(Drillerdroid_State_SetupArena); \
  IMPORT_PUBLIC_FUNC(Drillerdroid_State_AwaitPlayer); \
  IMPORT_PUBLIC_FUNC(Drillerdroid_State_FinishDrilling); \
  IMPORT_PUBLIC_FUNC(Drillerdroid_State_JumpTargeting); \
  IMPORT_PUBLIC_FUNC(Drillerdroid_State_DecidingDropPos); \
  IMPORT_PUBLIC_FUNC(Drillerdroid_State_DropFailReset); \
  IMPORT_PUBLIC_FUNC(Drillerdroid_State_Destroyed); \
  IMPORT_PUBLIC_FUNC(Drillerdroid_State_Finish); \
  IMPORT_PUBLIC_FUNC(Drillerdroid_State_DropSignPost); \
  IMPORT_PUBLIC_FUNC(Drillerdroid_State_Target); \
  IMPORT_PUBLIC_FUNC(Drillerdroid_Hit); \
  REGISTER_ENEMY(Drillerdroid)