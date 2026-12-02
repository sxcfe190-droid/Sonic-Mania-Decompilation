#pragma once

extern ObjectBigSqueeze* BigSqueeze;
// [Modernized: uses native BigSqueeze_StateBoss_Idle]
// [Modernized: uses native BigSqueeze_StateBoss_Electrified]
// [Modernized: uses native BigSqueeze_Hit]

void BigSqueeze_EnemyInfoHook();

#define OBJ_BIGSQUEEZE_SETUP \
  IMPORT_PUBLIC_FUNC(BigSqueeze_StateBoss_Idle); \
  IMPORT_PUBLIC_FUNC(BigSqueeze_StateBoss_Electrified); \
  IMPORT_PUBLIC_FUNC(BigSqueeze_Hit); \
  REGISTER_ENEMY(BigSqueeze)