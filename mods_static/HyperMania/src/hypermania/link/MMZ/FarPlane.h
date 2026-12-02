#pragma once

extern ObjectFarPlane* FarPlane;
// [Modernized: uses native FarPlane_SetupEntities]
// [Modernized: uses native FarPlane_SetEntityActivities]

void FarPlane_LateUpdate_OVERLOAD();

void FarPlane_DrawHook_ApplyFarPlane();
void FarPlane_DrawHook_RemoveFarPlane();

#define OBJ_FARPLANE_SETUP \
  IMPORT_PUBLIC_FUNC(FarPlane_SetupEntities); \
  IMPORT_PUBLIC_FUNC(FarPlane_SetEntityActivities); \
  MOD_REGISTER_OBJ_OVERLOAD(FarPlane, NULL, FarPlane_LateUpdate_OVERLOAD, NULL, NULL, NULL, NULL, NULL, NULL, NULL)