#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#include <SDL.h>
#include <unistd.h>
#include "RSDK/Core/RetroEngine.hpp"

#define main unused_rsdk_main
#include "main.cpp"
#undef main

#if RETRO_STANDALONE
#define LinkGameLogic RSDK::LinkGameLogic
#else
#define EngineInfo RSDK::EngineInfo
#include "GameMain.h"
#define LinkGameLogic LinkGameLogicDLL
#endif

extern "C" int SDL_main(int argc, char *argv[]) {
    @autoreleasepool {
        NSArray *paths = NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES);
        NSString *documentsDirectory = [paths firstObject];
        if (documentsDirectory) {
            chdir([documentsDirectory UTF8String]);

            NSString *dirWithSlash = [documentsDirectory stringByAppendingString:@"/"];
            strncpy(RSDK::SKU::userFileDir, [dirWithSlash UTF8String], sizeof(RSDK::SKU::userFileDir) - 1);
            RSDK::SKU::userFileDir[sizeof(RSDK::SKU::userFileDir) - 1] = '\0';

            NSString *modsDir = [documentsDirectory stringByAppendingPathComponent:@"mods"];
            [[NSFileManager defaultManager] createDirectoryAtPath:modsDir withIntermediateDirectories:YES attributes:nil error:nil];
        }

        SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
        SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");

        return RSDK_main(argc, argv, (void *)LinkGameLogic);
    }
}
