#ifndef GUARD_PLAYER_STATS_H
#define GUARD_PLAYER_STATS_H

// The player's own stats: AP, IP, TP and KP. Their settings are in constants/player_stats.h.
#include "constants/player_stats.h"

void ResetPlayerStats(void);
void RefillPlayerPoints(void);
void GiveGymLeaderPoints(void);

void SetPlayerAP(u32 ap);
u32 GetPlayerAP(void);
u32 GetPlayerAPMax(void);

void SetPlayerIP(u32 ip);
u32 GetPlayerIP(void);
void SetPlayerIPMax(u32 maxIp);
u32 GetPlayerIPMax(void);
void IncreasePlayerIP(void);

void SetPlayerTP(u32 tp);
u32 GetPlayerTP(void);
void AddPlayerTP(u32 tp);
void CountBeatenTrainersForTP(u32 trainers);
u32 GetPlayerTPShopDiscount(void);

u32 GetPlayerKP(void);
void AddPlayerKP(u32 kp);

#endif // GUARD_PLAYER_STATS_H
