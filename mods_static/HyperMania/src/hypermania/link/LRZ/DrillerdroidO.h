#pragma once

extern ObjectDrillerdroidO* DrillerdroidO;
// [Modernized: uses native DrillerdroidO_State_Dropping]
// [Modernized: uses native DrillerdroidO_State_Landed]
// [Modernized: uses native DrillerdroidO_State_LandRecoil]
// [Modernized: uses native DrillerdroidO_State_BeginDrilling]
// [Modernized: uses native DrillerdroidO_State_Drilling]
// [Modernized: uses native DrillerdroidO_State_FinishDrilling]
// [Modernized: uses native DrillerdroidO_State_Overheat]
// [Modernized: uses native DrillerdroidO_State_OverheatRecoil]
// [Modernized: uses native DrillerdroidO_State_JumpTargetDelay]
// [Modernized: uses native DrillerdroidO_State_OverheatRecoil_DestroyedSegment]
// [Modernized: uses native DrillerdroidO_State_Cooldown]
// [Modernized: uses native DrillerdroidO_State_ResetFromCooldown]
// [Modernized: uses native DrillerdroidO_State_Destroyed]

void DrillerdroidO_EnemyInfoHook();

#define OBJ_DRILLERDROIDO_SETUP \
  IMPORT_PUBLIC_FUNC(DrillerdroidO_State_Dropping); \
  IMPORT_PUBLIC_FUNC(DrillerdroidO_State_Landed); \
  IMPORT_PUBLIC_FUNC(DrillerdroidO_State_LandRecoil); \
  IMPORT_PUBLIC_FUNC(DrillerdroidO_State_BeginDrilling); \
  IMPORT_PUBLIC_FUNC(DrillerdroidO_State_Drilling); \
  IMPORT_PUBLIC_FUNC(DrillerdroidO_State_FinishDrilling); \
  IMPORT_PUBLIC_FUNC(DrillerdroidO_State_Overheat); \
  IMPORT_PUBLIC_FUNC(DrillerdroidO_State_OverheatRecoil); \
  IMPORT_PUBLIC_FUNC(DrillerdroidO_State_JumpTargetDelay); \
  IMPORT_PUBLIC_FUNC(DrillerdroidO_State_OverheatRecoil_DestroyedSegment); \
  IMPORT_PUBLIC_FUNC(DrillerdroidO_State_Cooldown); \
  IMPORT_PUBLIC_FUNC(DrillerdroidO_State_ResetFromCooldown); \
  IMPORT_PUBLIC_FUNC(DrillerdroidO_State_Destroyed); \
  REGISTER_ENEMY(DrillerdroidO)