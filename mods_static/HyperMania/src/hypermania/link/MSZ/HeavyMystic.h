#pragma once

extern ObjectHeavyMystic* HeavyMystic;
// [Modernized: uses native HeavyMystic_Hit]
// [Modernized: uses native HeavyMystic_StateBoss_RougeHit]
// [Modernized: uses native HeavyMystic_StateBoss_MysticReveal]
// [Modernized: uses native HeavyMystic_StateBoss_FangIdle]
// [Modernized: uses native HeavyMystic_StateBoss_FangTell]
// [Modernized: uses native HeavyMystic_StateBoss_FangHop]
// [Modernized: uses native HeavyMystic_StateBoss_BarkIdle]
// [Modernized: uses native HeavyMystic_StateBoss_BarkPounding]
// [Modernized: uses native HeavyMystic_StateBoss_BarkJump]
// [Modernized: uses native HeavyMystic_StateBoss_BeanIdle]
// [Modernized: uses native HeavyMystic_StateBoss_BeanBomb1Throw]
// [Modernized: uses native HeavyMystic_StateBoss_BeanBomb2Throw]
// [Modernized: uses native HeavyMystic_StateBoss_BeanJump]

void HeavyMystic_EnemyInfoHook();

#define OBJ_HEAVYMYSTIC_SETUP \
  IMPORT_PUBLIC_FUNC(HeavyMystic_Hit); \
  IMPORT_PUBLIC_FUNC(HeavyMystic_StateBoss_MysticReveal); \
  IMPORT_PUBLIC_FUNC(HeavyMystic_StateBoss_FangIdle); \
  IMPORT_PUBLIC_FUNC(HeavyMystic_StateBoss_FangTell); \
  IMPORT_PUBLIC_FUNC(HeavyMystic_StateBoss_FangHop); \
  IMPORT_PUBLIC_FUNC(HeavyMystic_StateBoss_BarkIdle); \
  IMPORT_PUBLIC_FUNC(HeavyMystic_StateBoss_BarkPounding); \
  IMPORT_PUBLIC_FUNC(HeavyMystic_StateBoss_BarkJump); \
  IMPORT_PUBLIC_FUNC(HeavyMystic_StateBoss_BeanIdle); \
  IMPORT_PUBLIC_FUNC(HeavyMystic_StateBoss_BeanBomb1Throw); \
  IMPORT_PUBLIC_FUNC(HeavyMystic_StateBoss_BeanBomb2Throw); \
  IMPORT_PUBLIC_FUNC(HeavyMystic_StateBoss_BeanJump); \
  REGISTER_ENEMY(HeavyMystic)