#include "DrillerdroidO.h"

ObjectDrillerdroidO* DrillerdroidO;
// [Modernized native C def: DrillerdroidO_State_Dropping]
// [Modernized native C def: DrillerdroidO_State_Landed]
// [Modernized native C def: DrillerdroidO_State_LandRecoil]
// [Modernized native C def: DrillerdroidO_State_BeginDrilling]
// [Modernized native C def: DrillerdroidO_State_Drilling]
// [Modernized native C def: DrillerdroidO_State_FinishDrilling]
// [Modernized native C def: DrillerdroidO_State_Overheat]
// [Modernized native C def: DrillerdroidO_State_OverheatRecoil]
// [Modernized native C def: DrillerdroidO_State_JumpTargetDelay]
// [Modernized native C def: DrillerdroidO_State_OverheatRecoil_DestroyedSegment]
// [Modernized native C def: DrillerdroidO_State_Cooldown]
// [Modernized native C def: DrillerdroidO_State_ResetFromCooldown]
// [Modernized native C def: DrillerdroidO_State_Destroyed]

bool32 DrillerdroidO_CheckVulnerable(Entity* self) {
	if (((EntityDrillerdroidO*)self)->invincibilityTimer) return false;
	return (
	    ((EntityDrillerdroidO*)self)->state == DrillerdroidO_State_Dropping
	 || ((EntityDrillerdroidO*)self)->state == DrillerdroidO_State_Landed
	 || ((EntityDrillerdroidO*)self)->state == DrillerdroidO_State_LandRecoil
	 || ((EntityDrillerdroidO*)self)->state == DrillerdroidO_State_BeginDrilling
	 || ((EntityDrillerdroidO*)self)->state == DrillerdroidO_State_Drilling
	 || ((EntityDrillerdroidO*)self)->state == DrillerdroidO_State_FinishDrilling
	 || ((EntityDrillerdroidO*)self)->state == DrillerdroidO_State_Overheat
	 || ((EntityDrillerdroidO*)self)->state == DrillerdroidO_State_OverheatRecoil
	 || ((EntityDrillerdroidO*)self)->state == DrillerdroidO_State_JumpTargetDelay
	 || ((EntityDrillerdroidO*)self)->state == DrillerdroidO_State_OverheatRecoil_DestroyedSegment
	 || ((EntityDrillerdroidO*)self)->state == DrillerdroidO_State_Cooldown
	 || ((EntityDrillerdroidO*)self)->state == DrillerdroidO_State_ResetFromCooldown
	);
}

Hitbox* DrillerdroidO_GetHitbox(Entity* self) { return &(DrillerdroidO->hitboxCore); }

void DrillerdroidO_OnHit(EntityPlayer* player, Entity* self) {
	if (!--((EntityDrillerdroidO*)self)->health) {
		SceneInfo->timeEnabled = false;
		Player_GiveScore(RSDK_GET_ENTITY(SLOT_PLAYER1, Player), 1000);
		((EntityDrillerdroidO*)self)->invincibilityTimer = 60;
		DrillerdroidO->emitFireballs                     = false;
		((EntityDrillerdroidO*)self)->state              = DrillerdroidO_State_Destroyed;
	} else {
		RSDK.PlaySfx(DrillerdroidO->sfxHit, false, 255);
		((EntityDrillerdroidO*)self)->invincibilityTimer = 30;
	}
}

void DrillerdroidO_EnemyInfoHook() {
	Mod.Super(DrillerdroidO->classID, SUPER_STAGELOAD, NULL);
	ADD_ATTACKABLE_CLASS(DrillerdroidO->classID, DrillerdroidO_CheckVulnerable, DrillerdroidO_GetHitbox, DrillerdroidO_OnHit, NULL, ATKFLAG_ISBOSS);
}
