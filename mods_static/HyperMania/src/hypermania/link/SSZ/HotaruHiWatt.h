#pragma once

extern ObjectHotaruHiWatt* HotaruHiWatt;
// [Modernized: uses native HotaruHiWatt_StateBoss_Appear]
// [Modernized: uses native HotaruHiWatt_StateBoss_FlyUp]
// [Modernized: uses native HotaruHiWatt_StateBoss_LaserAttackDelay]
// [Modernized: uses native HotaruHiWatt_StateBoss_ChargingLaser]
// [Modernized: uses native HotaruHiWatt_StateBoss_FinishedLaserAttack]
// [Modernized: uses native HotaruHiWatt_StateBoss_LaserAttack_Left]
// [Modernized: uses native HotaruHiWatt_StateBoss_LaserAttack_Right]
// [Modernized: uses native HotaruHiWatt_StateHotaru_Charging]
// [Modernized: uses native HotaruHiWatt_StateHotaru_Attacking]
// [Modernized: uses native HotaruHiWatt_StateHotaru_FinishedAttack]
// [Modernized: uses native HotaruHiWatt_StateHotaru_EndAttackSequence]
// [Modernized: uses native HotaruHiWatt_StateHotaruPair_AttackMovingDown]
// [Modernized: uses native HotaruHiWatt_StateHotaruPair_AttackMovingUp]
// [Modernized: uses native HotaruHiWatt_SetupHHWReappear]
// [Modernized: uses native HotaruHiWatt_SpawnPairHotarus]
// [Modernized: uses native HotaruHiWatt_Hit]

void HotaruHiWatt_EnemyInfoHook();

#define OBJ_HOTARUHIWATT_SETUP \
  IMPORT_PUBLIC_FUNC(HotaruHiWatt_StateBoss_Appear); \
  IMPORT_PUBLIC_FUNC(HotaruHiWatt_StateBoss_FlyUp); \
  IMPORT_PUBLIC_FUNC(HotaruHiWatt_StateBoss_LaserAttackDelay); \
  IMPORT_PUBLIC_FUNC(HotaruHiWatt_StateBoss_LaserAttack_Left); \
  IMPORT_PUBLIC_FUNC(HotaruHiWatt_StateBoss_LaserAttack_Right); \
  IMPORT_PUBLIC_FUNC(HotaruHiWatt_StateBoss_ChargingLaser); \
  IMPORT_PUBLIC_FUNC(HotaruHiWatt_StateBoss_FinishedLaserAttack); \
  IMPORT_PUBLIC_FUNC(HotaruHiWatt_StateHotaru_Charging); \
  IMPORT_PUBLIC_FUNC(HotaruHiWatt_StateHotaru_Attacking); \
  IMPORT_PUBLIC_FUNC(HotaruHiWatt_StateHotaru_FinishedAttack); \
  IMPORT_PUBLIC_FUNC(HotaruHiWatt_StateHotaru_EndAttackSequence); \
  IMPORT_PUBLIC_FUNC(HotaruHiWatt_StateHotaruPair_AttackMovingDown); \
  IMPORT_PUBLIC_FUNC(HotaruHiWatt_StateHotaruPair_AttackMovingUp); \
  IMPORT_PUBLIC_FUNC(HotaruHiWatt_SetupHHWReappear); \
  IMPORT_PUBLIC_FUNC(HotaruHiWatt_SpawnPairHotarus); \
  IMPORT_PUBLIC_FUNC(HotaruHiWatt_Hit); \
  REGISTER_ENEMY(HotaruHiWatt)