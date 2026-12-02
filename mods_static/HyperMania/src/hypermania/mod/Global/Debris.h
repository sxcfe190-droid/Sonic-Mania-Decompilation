#pragma once

extern ObjectDebris* Debris;
// [Modernized: uses native Debris_State_Move]
// [Modernized: uses native Debris_State_FallAndFlicker]

void Debris_Draw_OVERLOAD();

#define OBJ_DEBRIS_SETUP \
  MOD_REGISTER_OBJ_OVERLOAD(Debris, NULL, NULL, NULL, Debris_Draw_OVERLOAD, NULL, NULL, NULL, NULL, NULL)