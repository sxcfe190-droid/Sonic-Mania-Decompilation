#include "Drillerdroid.h"

ObjectDrillerdroid* Drillerdroid;
// [Modernized native C def: Drillerdroid_State_SetupArena]
// [Modernized native C def: Drillerdroid_State_AwaitPlayer]
// [Modernized native C def: Drillerdroid_State_FinishDrilling]
// [Modernized native C def: Drillerdroid_State_JumpTargeting]
// [Modernized native C def: Drillerdroid_State_DecidingDropPos]
// [Modernized native C def: Drillerdroid_State_DropFailReset]
// [Modernized native C def: Drillerdroid_State_Destroyed]
// [Modernized native C def: Drillerdroid_State_Finish]
// [Modernized native C def: Drillerdroid_State_DropSignPost]
// [Modernized native C def: Drillerdroid_State_Target]
// [Modernized native C def: Drillerdroid_Hit]

bool32 Drillerdroid_CheckVulnerable(Entity* self) {
	if (((EntityDrillerdroid*)self)->invincibilityTimer || Drillerdroid->armorHealth > 1) return false;
	return (
	    ((EntityDrillerdroid*)self)->state != Drillerdroid_State_SetupArena
	 && ((EntityDrillerdroid*)self)->state != Drillerdroid_State_AwaitPlayer
	 && ((EntityDrillerdroid*)self)->state != Drillerdroid_State_FinishDrilling
	 && ((EntityDrillerdroid*)self)->state != Drillerdroid_State_JumpTargeting
	 && ((EntityDrillerdroid*)self)->state != Drillerdroid_State_DecidingDropPos
	 && ((EntityDrillerdroid*)self)->state != Drillerdroid_State_DropFailReset
	 && ((EntityDrillerdroid*)self)->state != Drillerdroid_State_Destroyed
	 && ((EntityDrillerdroid*)self)->state != Drillerdroid_State_Finish
	 && ((EntityDrillerdroid*)self)->state != Drillerdroid_State_DropSignPost
	 && ((EntityDrillerdroid*)self)->state != Drillerdroid_State_Target
	);
}

Hitbox* Drillerdroid_GetHitbox(Entity* self) { return &(Drillerdroid->hitboxCore); }

void Drillerdroid_OnHit(EntityPlayer* player, Entity* self) {
	Entity* old_entity = SceneInfo->entity;
	SceneInfo->entity = self;
	Drillerdroid_Hit();
	SceneInfo->entity = old_entity;
}

void Drillerdroid_EnemyInfoHook() {
	Mod.Super(Drillerdroid->classID, SUPER_STAGELOAD, NULL);
	ADD_ATTACKABLE_CLASS(Drillerdroid->classID, Drillerdroid_CheckVulnerable, Drillerdroid_GetHitbox, Drillerdroid_OnHit, NULL, ATKFLAG_ISBOSS);
}
