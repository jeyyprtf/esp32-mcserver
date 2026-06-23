#ifndef H_CONFIG
#define H_CONFIG

// ============================================================================
//  esp32-mcserver — EDIT THIS FILE
//  Everything you'd normally want to change lives here. After editing, rebuild
//  and flash. See README.md for the full guide.
// ============================================================================

// --- WiFi (2.4 GHz only — the ESP32 cannot use 5 GHz networks) --------------
#define WIFI_SSID "your-wifi-name"
#define WIFI_PASS "your-wifi-password"

// --- Server identity --------------------------------------------------------
// SERVER_MOTD is the text shown in the Minecraft multiplayer server list.
#define SERVER_MOTD "My ESP32 Minecraft Server"

// --- Gameplay ---------------------------------------------------------------
// Starting game mode: 0 survival, 1 creative, 2 adventure, 3 spectator.
// (Can also be changed live in-game with the !gm command.)
#define INITIAL_GAMEMODE 0

// Render/simulation distance in chunks. 2 is the safe default. Raising this
// makes the world feel bigger but costs CPU (world generation) and RAM —
// bump it one step at a time and watch the "RAM:" line after a build.
#define VIEW_DISTANCE 2

// Max simultaneous players.
#define MAX_PLAYERS 16

// World-edit budget: how many player-placed/broken blocks are remembered
// (~6 bytes each, kept in internal SRAM). 20000 boots comfortably on N16R8.
#define MAX_BLOCK_CHANGES 20000

#endif
