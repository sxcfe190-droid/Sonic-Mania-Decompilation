#import <Foundation/Foundation.h>
#include <SDL.h>
#include "RSDK/Core/RetroEngine.hpp"
#define main unused_rsdk_main
#include "main.cpp"
#undef main

#if RETRO_STANDALONE
#define LinkGameLogic RSDK::LinkGameLogic
#else
#define EngineInfo RSDK::EngineInfo
#include <GameMain.h>
#define LinkGameLogic LinkGameLogicDLL
#endif

extern "C" int SDL_main(int argc, char *argv[]) {
    NSArray *paths = NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES);
    NSString *documentsDirectory = [paths firstObject];
    if (documentsDirectory) {
        NSString *dirWithSlash = [documentsDirectory stringByAppendingString:@"/"];
        strncpy(RSDK::SKU::userFileDir, [dirWithSlash UTF8String], sizeof(RSDK::SKU::userFileDir) - 1);
        RSDK::SKU::userFileDir[sizeof(RSDK::SKU::userFileDir) - 1] = '\0';

        // Ensure Documents/mods directory exists for Files app visibility
        NSString *modsDir = [documentsDirectory stringByAppendingPathComponent:@"mods"];
        [[NSFileManager defaultManager] createDirectoryAtPath:modsDir withIntermediateDirectories:YES attributes:nil error:nil];
    }

    return RSDK_main(argc, argv, (void *)LinkGameLogic);
}
