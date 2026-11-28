set(RETRO_SUBSYSTEM "SDL2" CACHE STRING "The subsystem to use" FORCE)
set(COMPILE_OGG TRUE)
set(COMPILE_THEORA TRUE)
set(USE_SDL_AUDIO ON)

list(REMOVE_ITEM RETRO_FILES RSDKv5/main.cpp)

add_executable(RetroEngine MACOSX_BUNDLE
    ${RETRO_FILES}
    ${CMAKE_SOURCE_DIR}/ios/ios_main.mm
    ${CMAKE_SOURCE_DIR}/ios/cocoaHelpers.mm
)

set_target_properties(RetroEngine PROPERTIES
    OUTPUT_NAME "SonicMania"
    XCODE_ATTRIBUTE_INFOPLIST_FILE "${CMAKE_CURRENT_SOURCE_DIR}/../../ios/Info.plist"
    XCODE_ATTRIBUTE_GENERATE_INFOPLIST_FILE "NO"
    XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER "com.rsdkmodding.sonicmania"
    XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "1,2"
    XCODE_ATTRIBUTE_IPHONEOS_DEPLOYMENT_TARGET "13.0"
    XCODE_ATTRIBUTE_CODE_SIGNING_ALLOWED "NO"
    XCODE_ATTRIBUTE_CODE_SIGNING_REQUIRED "NO"
    XCODE_ATTRIBUTE_CODE_SIGN_IDENTITY ""
)

target_include_directories(RetroEngine PRIVATE
    ${SDL2_INCLUDE_DIRS}
    ${CMAKE_SOURCE_DIR}/dependencies/RSDKv5/RSDKv5
    ${CMAKE_SOURCE_DIR}/dependencies/RSDKv5/dependencies/mac
)

target_compile_definitions(RetroEngine PRIVATE
    RETRO_AUDIODEVICE_SDL2=1
)

target_link_libraries(RetroEngine
    ${SDL2_LIBRARIES}
    "-framework Foundation"
    "-framework UIKit"
    "-framework CoreGraphics"
    "-framework QuartzCore"
    "-framework OpenGLES"
    "-framework AudioToolbox"
    "-framework CoreAudio"
    "-framework CoreMotion"
    "-framework GameController"
    "-framework AVFoundation"
    "-framework CoreHaptics"
    "-framework Metal"
)
