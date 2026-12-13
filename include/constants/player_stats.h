#ifndef GUARD_CONSTANTS_PLAYER_STATS_H
#define GUARD_CONSTANTS_PLAYER_STATS_H

// The settings of the player's own stats: AP, IP, TP and KP. Change the numbers here; the code
// that uses them is src/player_stats.c (its functions: include/player_stats.h).
//
// The scripts see this file too (data/event_scripts.s), so it holds nothing but #defines.
// The trainer card keeps each stat in a byte and the bag shows 2 digits of AP: no cap can be
// over 255, and PLAYER_AP_MAX not over 99. The build stops if one is (src/player_stats.c).
//
// Set elsewhere: what an item costs (.ipCost, src/data/items.h) and the TP a trainer stops
// walking up to the player at (.tpLimit of the trainer files, filled by tech/trainer_tp.py).

// ---------------------------------------------------------------------------------------------
// AP (action points): using an item that costs IP in battle takes ITEM_AP_COST of them, and
// without that many the item can't be used. They are full again after every battle.
// ---------------------------------------------------------------------------------------------
#define PLAYER_AP_START           1  // max AP with no GYM leader beaten
#define PLAYER_AP_PER_GYM_LEADER  1  // max AP for every GYM leader beaten
#define PLAYER_AP_MAX             10 // the cap: max AP never gets higher
#define ITEM_AP_COST              1

// ---------------------------------------------------------------------------------------------
// IP (item points): what the items used in a battle cost. They are full again after every
// battle. Max IP goes up with the GYM leaders and in scripts (Common_EventScript_GainIP).
// ---------------------------------------------------------------------------------------------
#define PLAYER_IP_START           3   // max IP of a new game
#define PLAYER_IP_PER_GYM_LEADER  1   // max IP for every GYM leader beaten
#define PLAYER_IP_MAX             100 // the cap: max IP never gets higher

// An item can still be used in battle when it costs more IP than the player has left, but each part
// of it may fail: the more IP they are short by the likelier, up to half the time when short by this
#define ITEM_OVERDRAFT_LIMIT      16

// ---------------------------------------------------------------------------------------------
// TP (trainer points): for the trainers and GYM leaders the player beats. They make the Poke
// Marts cheaper, and a trainer the player has more TP than the .tpLimit of no longer walks up
// to them and may ask for a rematch on a new day.
// ---------------------------------------------------------------------------------------------
#define PLAYER_TP_MAX             100 // the cap
#define PLAYER_TP_PER_GYM_LEADER  1   // TP for every GYM leader beaten
#define TRAINERS_PER_TP           3   // how many trainers the player beats for 1 TP
#define TP_REMATCH_CHANCE         10  // the chance in percent that such a trainer asks for a rematch on a new day

// What the player's TP take off the prices of the Poke Marts: { from this many TP, percent off }.
// The player gets the most of the ones they have the TP for.
#define PLAYER_TP_SHOP_DISCOUNTS \
    {  25,  5 }, \
    {  50, 10 }, \
    { 100, 20 },

// ---------------------------------------------------------------------------------------------
// KP (knowledge points): only the GYM leaders give any yet, and only the trainer card shows them.
// ---------------------------------------------------------------------------------------------
#define PLAYER_KP_MAX             100 // the cap
#define PLAYER_KP_PER_GYM_LEADER  1   // KP for every GYM leader beaten

#endif // GUARD_CONSTANTS_PLAYER_STATS_H
