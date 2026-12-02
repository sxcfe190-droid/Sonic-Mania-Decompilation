#ifndef OBJ_BUZZBOMBER_LINK_H
#define OBJ_BUZZBOMBER_LINK_H

extern ObjectBuzzBomber* BuzzBomber;
// [Modernized: uses native BuzzBomber_State_Flying]
// [Modernized: uses native BuzzBomber_State_Idle]
// [Modernized: uses native BuzzBomber_State_DetectedPlayer]

void BuzzBomber_EnemyInfoHook();

#define OBJ_BUZZBOMBER_SETUP \
  IMPORT_PUBLIC_FUNC(BuzzBomber_State_Flying); \
  IMPORT_PUBLIC_FUNC(BuzzBomber_State_Idle); \
  IMPORT_PUBLIC_FUNC(BuzzBomber_State_DetectedPlayer); \
  REGISTER_ENEMY(BuzzBomber)

#endif