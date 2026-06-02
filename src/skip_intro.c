#include "modding.h"

#include "system/globalSprites.h"
#include "assetIndices/sprites.h"

#include "game/initialize.h"

void initializeLoadGameScreen(bool controllerPakEnabled);
extern void initializeTitleScreen(u8 arg0);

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
    initializeAll();
    initializeTitleScreen(0);
    deactivateTitleScreenSprites();
    initializeLoadGameScreen(FALSE);
}
