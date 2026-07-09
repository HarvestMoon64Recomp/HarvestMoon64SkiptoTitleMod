#include "modding.h"
#include "recompconfig.h"

#include "system/globalSprites.h"
#include "system/controller.h"
#include "system/message.h"
#include "assetIndices/sprites.h"
#include "assetIndices/cutscenes.h"
#include "assetIndices/maps.h"
#include "assetIndices/texts.h"

#include "game/initialize.h"
#include "game/transition.h"

#include "mainLoop.h"

void initializeLoadGameScreen(bool controllerPakEnabled);
extern void initializeTitleScreen(u8 arg0);

// Skip targets that are from the config, in the order the options are
// declared in mod.toml.
typedef enum {
    SKIP_TARGET_DEFAULT = 0,
    SKIP_TARGET_PROLOGUE = 1,
    SKIP_TARGET_TITLE_SCREEN = 2,
    SKIP_TARGET_FILE_SELECT = 3,
} SkipTarget;

void deactivateTitleScreenSprites() {

    deactivateSprite(HARVEST_MOON_64_LOGO);
    deactivateSprite(MARVCOME_VICTOR_COPYRIGHT_INFO);
    deactivateSprite(DOG_TITLE_SPRITE);
    deactivateSprite(PUSH_THE_START_SIGN_2);
    deactivateSprite(PUSH_THE_START_SIGN_1);
    deactivateSprite(HOW_TO_PLAY_SIGN);
    deactivateSprite(DIRT_ROAD);
    deactivateSprite(SIGN_POST_1);
    deactivateSprite(SIGN_POST_2);
    deactivateSprite(SIGN_POST_3);
    deactivateSprite(FRONT_GRASS_2_1);
    deactivateSprite(FAR_GRASS_3_1);
    deactivateSprite(FAR_GRASS_2_1);
    deactivateSprite(FRONT_GRASS_2_2);
    deactivateSprite(BACK_GRASS_3_2);
    deactivateSprite(BACK_GRASS_2);
    deactivateSprite(FAR_GRASS_1_1);
    deactivateSprite(FAR_GRASS_1_2);
    deactivateSprite(CLOUD_1_1);
    deactivateSprite(CLOUD_1_2);
    deactivateSprite(CLOUD_2_1);
    deactivateSprite(CLOUD_3_1);
    deactivateSprite(LICENSED_BY_NINTENDO_1);
    deactivateSprite(LICENSED_BY_NINTENDO_2);
    deactivateSprite(CLOUD_3_2);
    deactivateSprite(CLOUD_2_2);
}


RECOMP_PATCH void setupGameStart(void) {

    unsigned long skipTarget = recomp_get_config_u32("skip_target");

    initializeAll();

    switch (skipTarget) {

        case SKIP_TARGET_PROLOGUE:
            // Skip the opening logos, landing directly on the intro (prologue) cutscene.
            launchIntroCutscene(CUTSCENE_FUNERAL, SQUARE_SPAWN_POINT_1, 1);
            break;

        case SKIP_TARGET_TITLE_SCREEN:
            initializeTitleScreen(0);
            break;

        case SKIP_TARGET_FILE_SELECT:
            initializeTitleScreen(0);
            deactivateTitleScreenSprites();
            initializeLoadGameScreen(FALSE);
            break;

        case SKIP_TARGET_DEFAULT:
        default:
            // Vanilla behavior: play the opening logos into the intro cutscene, unless no
            // controller is connected, in which case show the "no controller" message.
            if (contPattern & 1) {
                launchIntroCutscene(CUTSCENE_OPENING_LOGOS, SQUARE_SPAWN_POINT_1, 1);
            } else {
                setMainLoopCallbackFunctionIndex(NO_OP);
                setMessageBoxViewSpacePosition(0, 0, -64.0f, 352.0f);
                setMessageBoxSpriteIndices(0, 1, 0, 0);
                setMessageBoxInterpolationWithFlags(0, -4, 2);
                initializeMessageBox(MAIN_MESSAGE_BOX_INDEX, TEXT_1_TEXT_INDEX, 25, MESSAGE_BOX_MODE_NO_INPUT);
            }
            break;

    }

}
