#pragma once

extern ObjectSentryBug* SentryBug;
// [Modernized: uses native SentryBug_State_AwaitPlayer]
// [Modernized: uses native SentryBug_State_DropOrbs]
// [Modernized: uses native SentryBug_State_NetAppear]
// [Modernized: uses native SentryBug_State_NetShrink]
// [Modernized: uses native SentryBug_State_NetFlash]
// [Modernized: uses native SentryBug_State_ReturnToSlots]

void SentryBug_EnemyInfoHook();

#define OBJ_SENTRYBUG_SETUP \
  IMPORT_PUBLIC_FUNC(SentryBug_State_AwaitPlayer); \
  IMPORT_PUBLIC_FUNC(SentryBug_State_DropOrbs); \
  IMPORT_PUBLIC_FUNC(SentryBug_State_NetAppear); \
  IMPORT_PUBLIC_FUNC(SentryBug_State_NetShrink); \
  IMPORT_PUBLIC_FUNC(SentryBug_State_NetFlash); \
  IMPORT_PUBLIC_FUNC(SentryBug_State_ReturnToSlots); \
  REGISTER_ENEMY(SentryBug)