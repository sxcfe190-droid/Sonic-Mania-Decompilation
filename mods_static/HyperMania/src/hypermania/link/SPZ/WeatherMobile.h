#pragma once

extern ObjectWeatherMobile* WeatherMobile;
// [Modernized: uses native WeatherMobile_State_EnterEggman]
// [Modernized: uses native WeatherMobile_State_HandleMovement]
// [Modernized: uses native WeatherMobile_State_WindAttack]
// [Modernized: uses native WeatherMobile_State_SunAttack]
// [Modernized: uses native WeatherMobile_Hit]

void WeatherMobile_EnemyInfoHook();

#define OBJ_WEATHERMOBILE_SETUP \
  IMPORT_PUBLIC_FUNC(WeatherMobile_State_EnterEggman); \
  IMPORT_PUBLIC_FUNC(WeatherMobile_State_HandleMovement); \
  IMPORT_PUBLIC_FUNC(WeatherMobile_State_WindAttack); \
  IMPORT_PUBLIC_FUNC(WeatherMobile_State_SunAttack); \
  IMPORT_PUBLIC_FUNC(WeatherMobile_Hit); \
  REGISTER_ENEMY(WeatherMobile)