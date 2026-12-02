#pragma once

extern ObjectCrimsonEye* CrimsonEye;
// [Modernized: uses native CrimsonEye_StateCore_ContainerActive]
// [Modernized: uses native CrimsonEye_StateCore_Hovering]
// [Modernized: uses native CrimsonEye_StateCore_ImpactLift]
// [Modernized: uses native CrimsonEye_Hit]

void CrimsonEye_EnemyInfoHook();

#define OBJ_CRIMSONEYE_SETUP \
  IMPORT_PUBLIC_FUNC(CrimsonEye_StateCore_ContainerActive); \
  IMPORT_PUBLIC_FUNC(CrimsonEye_StateCore_Hovering); \
  IMPORT_PUBLIC_FUNC(CrimsonEye_StateCore_ImpactLift); \
  IMPORT_PUBLIC_FUNC(CrimsonEye_Hit); \
  REGISTER_ENEMY(CrimsonEye)