#include "HotaruHiWatt.h"

ObjectHotaruHiWatt* HotaruHiWatt;

// [Modernized native C def: HotaruHiWatt_StateBoss_Appear]
// [Modernized native C def: HotaruHiWatt_StateBoss_FlyUp]
// [Modernized native C def: HotaruHiWatt_StateBoss_LaserAttackDelay]
// [Modernized native C def: HotaruHiWatt_StateBoss_ChargingLaser]
// [Modernized native C def: HotaruHiWatt_StateBoss_FinishedLaserAttack]
// [Modernized native C def: HotaruHiWatt_StateBoss_LaserAttack_Left]
// [Modernized native C def: HotaruHiWatt_StateBoss_LaserAttack_Right]
// [Modernized native C def: HotaruHiWatt_StateHotaru_Charging]
// [Modernized native C def: HotaruHiWatt_StateHotaru_Attacking]
// [Modernized native C def: HotaruHiWatt_StateHotaru_FinishedAttack]
// [Modernized native C def: HotaruHiWatt_StateHotaru_EndAttackSequence]
// [Modernized native C def: HotaruHiWatt_StateHotaruPair_AttackMovingDown]
// [Modernized native C def: HotaruHiWatt_StateHotaruPair_AttackMovingUp]
// [Modernized native C def: HotaruHiWatt_SetupHHWReappear]
// [Modernized native C def: HotaruHiWatt_SpawnPairHotarus]
// [Modernized native C def: HotaruHiWatt_Hit]

bool32 HotaruHiWatt_CheckVulnerable(Entity* self) {
	const uint32 index = self->classID - HM_globals->AttackableClasses_startidx;
	HM_globals->AttackableClasses[index].flags &= ~ATKFLAG_ISBOSS;
	if (((EntityHotaruHiWatt*)self)->type == HHW_BOSS) {
		HM_globals->AttackableClasses[index].flags |= ATKFLAG_ISBOSS;
	}

	if (((EntityHotaruHiWatt*)self)->invincibilityTimer) return false;
	return (
	    ((EntityHotaruHiWatt*)self)->state == HotaruHiWatt_StateBoss_Appear
	 || ((EntityHotaruHiWatt*)self)->state == HotaruHiWatt_StateBoss_FlyUp
	 || ((EntityHotaruHiWatt*)self)->state == HotaruHiWatt_StateBoss_LaserAttackDelay
	 || ((EntityHotaruHiWatt*)self)->state == HotaruHiWatt_StateBoss_LaserAttack_Left
	 || ((EntityHotaruHiWatt*)self)->state == HotaruHiWatt_StateBoss_LaserAttack_Right
	 || ((EntityHotaruHiWatt*)self)->state == HotaruHiWatt_StateBoss_ChargingLaser
	 || ((EntityHotaruHiWatt*)self)->state == HotaruHiWatt_StateBoss_FinishedLaserAttack
	 || ((EntityHotaruHiWatt*)self)->state == HotaruHiWatt_StateHotaru_Charging
	 || ((EntityHotaruHiWatt*)self)->state == HotaruHiWatt_StateHotaru_Attacking
	 || ((EntityHotaruHiWatt*)self)->state == HotaruHiWatt_StateHotaru_FinishedAttack
	 || ((EntityHotaruHiWatt*)self)->state == HotaruHiWatt_StateHotaru_EndAttackSequence
	 || ((EntityHotaruHiWatt*)self)->state == HotaruHiWatt_StateHotaruPair_AttackMovingDown
	 || ((EntityHotaruHiWatt*)self)->state == HotaruHiWatt_StateHotaruPair_AttackMovingUp
	);
}

Hitbox* HotaruHiWatt_GetHitbox(Entity* self) { return &(((EntityHotaruHiWatt*)self)->hitbox); }

void HotaruHiWatt_OnHit(EntityPlayer* player, Entity* self) {
	Entity* old_entity = SceneInfo->entity;
	SceneInfo->entity = self;
	if (((EntityHotaruHiWatt*)self)->type == HHW_BOSS) {
		HotaruHiWatt_Hit();
	} else {
		if (((EntityHotaruHiWatt*)self)->type == HHW_SINGLE_HOTARU) {
			HotaruHiWatt_SpawnPairHotarus();
		} else {
			int32 hotaruPairCount = 0;
			foreach_active(HotaruHiWatt, boss) {
				if (boss->type == HHW_PAIR_HOTARU)
				hotaruPairCount++;
			}

			if (hotaruPairCount == 1) HotaruHiWatt_SetupHHWReappear();
		}
		Generic_BadnikBreak(player, self, true);
	}
	SceneInfo->entity = old_entity;
}

void HotaruHiWatt_EnemyInfoHook() {
	Mod.Super(HotaruHiWatt->classID, SUPER_STAGELOAD, NULL);
	ADD_ATTACKABLE_CLASS(HotaruHiWatt->classID, HotaruHiWatt_CheckVulnerable, HotaruHiWatt_GetHitbox, HotaruHiWatt_OnHit, NULL, 0);
}
