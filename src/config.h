#pragma once

#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720

#define HP_FONT_SIZE 32
#define HP_FONT_COLOR RED
#define HP_FONT_PADDING 5

/*
 * Maximum number of enemies alive at any given time
 */
#define MAX_ENEMIES 10

/*
 * Maximum number of projectiles alive at any given time
 */
#define MAX_PROJECTILES 100
#define MAX_PROJECTILE_SPREAD 15.0f // degrees

/*
 * Item drops
 */
#define MAX_ITEMS MAX_ENEMIES * 10
#define ITEM_LIFETIME 10.0f // seconds

#define INITIAL_XP_LEVEL 5.0f
#define XP_LEVEL_MULTIPLIER 1.5f

#define PROJECTILE_BASE_DAMAGE 5

/*
 * Starting values for player and enemies. These can be tweaked to adjust the
 * difficulty of the game.
 */
#define PLAYER_SPEED 120.0f
#define PLAYER_RADIUS 15.0f
#define PLAYER_COLOR BLUE
#define PLAYER_INITIAL_HP 100
#define PLAYER_HP_MULTIPLIER 1
#define PLAYER_INVINCIBILITY_TIME 0.75f // seconds
#define PLAYER_BLINK_PERIOD 0.1f        // seconds
#define PLAYER_BLINK_DUTY_CYCLE PLAYER_BLINK_PERIOD / 2.0f
#define PLAYER_BASE_FIRE_INTERVAL 2.0f // seconds
#define PLAYER_PROJECTILE_SPEED 180.0f // pixels/second
#define PLAYER_ACCURACY 0.0f

#define ENEMY_SPEED 50.0f
#define ENEMY_RADIUS 15.0f
#define ENEMY_COLOR RED
#define ENEMY_SPAWN_INTERVAL 1.5f
#define ENEMY_INITIAL_HP 10
#define ENEMY_DAMAGE 20
#define ENEMY_MIN_SPAWN_DISTANCE 120.f
#define ENEMY_XP_REWARD 1

#define DMG_INDICATOR_DURATION 0.5f  // seconds
#define DMG_INDICATOR_DISTANCE 30.0f // pixels
