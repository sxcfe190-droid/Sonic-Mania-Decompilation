#pragma once

extern ObjectEggPistonsMKII* EggPistonsMKII;
// [Modernized: uses native EggPistonsMKII_State_ClassicMode]
// [Modernized: uses native EggPistonsMKII_State_PinchMode]
// [Modernized: uses native EggPistonsMKII_State_Destroyed]
// [Modernized: uses native EggPistonsMKII_Hit]

void EggPistonsMKII_EnemyInfoHook();

#define OBJ_EGGPISTONSMKII_SETUP \
  IMPORT_PUBLIC_FUNC(EggPistonsMKII_State_ClassicMode); \
  IMPORT_PUBLIC_FUNC(EggPistonsMKII_State_PinchMode); \
  IMPORT_PUBLIC_FUNC(EggPistonsMKII_State_Destroyed); \
  IMPORT_PUBLIC_FUNC(EggPistonsMKII_Hit); \
  REGISTER_ENEMY(EggPistonsMKII)