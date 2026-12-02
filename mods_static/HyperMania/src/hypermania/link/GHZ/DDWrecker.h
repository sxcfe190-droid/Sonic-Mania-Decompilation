#pragma once

extern ObjectDDWrecker* DDWrecker;
// [Modernized: uses native DDWrecker_StateBall_Vulnerable]
// [Modernized: uses native DDWrecker_StateBall_Spiked]
// [Modernized: uses native DDWrecker_StateBall_Partnerless]
// [Modernized: uses native DDWrecker_Hit]

void DDWrecker_EnemyInfoHook();

#define OBJ_DDWRECKER_SETUP \
  IMPORT_PUBLIC_FUNC(DDWrecker_StateBall_Vulnerable); \
  IMPORT_PUBLIC_FUNC(DDWrecker_StateBall_Spiked); \
  IMPORT_PUBLIC_FUNC(DDWrecker_StateBall_Partnerless); \
  IMPORT_PUBLIC_FUNC(DDWrecker_Hit); \
  REGISTER_ENEMY(DDWrecker)