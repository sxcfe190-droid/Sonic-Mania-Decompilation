#pragma once

extern ObjectMusic *Music;
// [Modernized: uses native Music_PlayTrack]
// [Modernized: uses native Music_SetMusicTrack]
// [Modernized: uses native Music_FadeOut]
// [Modernized: uses native Music_PlayJingle]

#define OBJ_MUSIC_SETUP \
  IMPORT_PUBLIC_FUNC(Music_PlayTrack); \
  IMPORT_PUBLIC_FUNC(Music_SetMusicTrack); \
  IMPORT_PUBLIC_FUNC(Music_FadeOut); \
  IMPORT_PUBLIC_FUNC(Music_PlayJingle); \
  MOD_REGISTER_OBJECT_HOOK(Music)