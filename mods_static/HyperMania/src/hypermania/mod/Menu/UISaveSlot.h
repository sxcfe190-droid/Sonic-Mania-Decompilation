#pragma once

extern ObjectUISaveSlot *UISaveSlot;

typedef struct {
	int32 SEAniFrames;
	Animator SEAnimator;
} UISaveSlotStaticExt_t;

typedef struct {
	HM_SaveRAM* save;
} UISaveSlotExt;

extern UISaveSlotStaticExt_t UISaveSlotStaticExt;


// =============================================================================

// Functions -------------------------------------------------------------------

// =============================================================================
// [Modernized: uses native UIWidgets_DrawRectOutline_Black]
// [Modernized: uses native UIWidgets_DrawRectOutline_Blended]
// [Modernized: uses native UIWidgets_DrawRectOutline_Flash]
// [Modernized: uses native UIWidgets_DrawRightTriangle]
// [Modernized: uses native UIWidgets_DrawUpDownArrows]
// [Modernized: uses native UISaveSlot_DrawPlayerIcons]
// [Modernized: uses native UISaveSlot_DrawPlayerInfo]
// [Modernized: uses native UISaveSlot_State_Selected]

void UISaveSlot_StaticUpdate_OVERLOAD();
void UISaveSlot_Draw_OVERLOAD();
void UISaveSlot_Create_OVERLOAD(void* data);
void UISaveSlot_StageLoad_OVERLOAD();

#define OBJ_UISAVESLOT_SETUP \
  IMPORT_PUBLIC_FUNC(UIWidgets_DrawRightTriangle); \
  IMPORT_PUBLIC_FUNC(UIWidgets_DrawRectOutline_Flash); \
  IMPORT_PUBLIC_FUNC(UIWidgets_DrawRectOutline_Black); \
  IMPORT_PUBLIC_FUNC(UIWidgets_DrawRectOutline_Blended); \
  IMPORT_PUBLIC_FUNC(UIWidgets_DrawUpDownArrows); \
  IMPORT_PUBLIC_FUNC(UISaveSlot_DrawPlayerIcons); \
  IMPORT_PUBLIC_FUNC(UISaveSlot_DrawPlayerInfo); \
  IMPORT_PUBLIC_FUNC(UISaveSlot_State_Selected); \
  MOD_REGISTER_OBJ_OVERLOAD(UISaveSlot, NULL, NULL, UISaveSlot_StaticUpdate_OVERLOAD, UISaveSlot_Draw_OVERLOAD, UISaveSlot_Create_OVERLOAD, UISaveSlot_StageLoad_OVERLOAD, NULL, NULL, NULL)
