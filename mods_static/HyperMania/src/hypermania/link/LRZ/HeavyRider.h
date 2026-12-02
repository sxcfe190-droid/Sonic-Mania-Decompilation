#pragma once

extern ObjectHeavyKing* HeavyKing;
// [Modernized: uses native HeavyKing_State_JumpToTargetEmerald]
// [Modernized: uses native HeavyKing_State_Leaping]
// [Modernized: uses native HeavyKing_State_LeapToMasterEmerald]
// [Modernized: uses native HeavyKing_State_LandedOnMasterEmerald]
// [Modernized: uses native HeavyKing_State_ChargeStart]
// [Modernized: uses native HeavyKing_State_ChargeStop]
// [Modernized: uses native HeavyKing_State_PrepareHover]
// [Modernized: uses native HeavyKing_State_StartHovering]
// [Modernized: uses native HeavyKing_State_Hovering]
// [Modernized: uses native HeavyKing_State_LaserAttack]
// [Modernized: uses native HeavyKing_State_ExpandRingAttack]
// [Modernized: uses native HeavyKing_State_TwinChargeAttack]
// [Modernized: uses native HeavyKing_Hit]

void HeavyKing_EnemyInfoHook();

#define OBJ_HEAVYKING_SETUP \
  IMPORT_PUBLIC_FUNC(HeavyKing_State_JumpToTargetEmerald); \
  IMPORT_PUBLIC_FUNC(HeavyKing_State_Leaping); \
  IMPORT_PUBLIC_FUNC(HeavyKing_State_LeapToMasterEmerald); \
  IMPORT_PUBLIC_FUNC(HeavyKing_State_LandedOnMasterEmerald); \
  IMPORT_PUBLIC_FUNC(HeavyKing_State_ChargeStart); \
  IMPORT_PUBLIC_FUNC(HeavyKing_State_ChargeStop); \
  IMPORT_PUBLIC_FUNC(HeavyKing_State_PrepareHover); \
  IMPORT_PUBLIC_FUNC(HeavyKing_State_StartHovering); \
  IMPORT_PUBLIC_FUNC(HeavyKing_State_Hovering); \
  IMPORT_PUBLIC_FUNC(HeavyKing_State_LaserAttack); \
  IMPORT_PUBLIC_FUNC(HeavyKing_State_ExpandRingAttack); \
  IMPORT_PUBLIC_FUNC(HeavyKing_State_TwinChargeAttack); \
  IMPORT_PUBLIC_FUNC(HeavyKing_Hit); \
  REGISTER_ENEMY(HeavyKing)