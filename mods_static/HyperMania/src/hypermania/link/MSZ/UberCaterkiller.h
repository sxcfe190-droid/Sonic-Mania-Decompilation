#pragma once

extern ObjectUberCaterkiller* UberCaterkiller;
// [Modernized: uses native UberCaterkiller_State_HorizontalJump]
// [Modernized: uses native UberCaterkiller_State_FirstJump]
// [Modernized: uses native UberCaterkiller_State_RepeatedJumps]
// [Modernized: uses native UberCaterkiller_Hit]

void UberCaterkiller_EnemyInfoHook();

#define OBJ_UBERCATERKILLER_SETUP \
  IMPORT_PUBLIC_FUNC(UberCaterkiller_State_HorizontalJump); \
  IMPORT_PUBLIC_FUNC(UberCaterkiller_State_FirstJump); \
  IMPORT_PUBLIC_FUNC(UberCaterkiller_State_RepeatedJumps); \
  IMPORT_PUBLIC_FUNC(UberCaterkiller_Hit); \
  REGISTER_ENEMY(UberCaterkiller)