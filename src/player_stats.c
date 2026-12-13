#include "global.h"
#include "player_stats.h"
#include "event_data.h"
#include "overworld.h"
#include "string_util.h"
#include "constants/flags.h"
#include "constants/game_stat.h"

// The player's own stats: AP, IP, TP and KP. Every number of theirs is a setting of
// include/constants/player_stats.h.

#if PLAYER_AP_MAX > 99
#error "PLAYER_AP_MAX is over 99: the bag shows 2 digits of AP"
#endif
#if PLAYER_IP_MAX > 255 || PLAYER_TP_MAX > 255 || PLAYER_KP_MAX > 255
#error "A cap of the player stats is over 255: the trainer card keeps each stat in a byte"
#endif
#if PLAYER_AP_START > PLAYER_AP_MAX || PLAYER_IP_START > PLAYER_IP_MAX
#error "PLAYER_AP_START or PLAYER_IP_START is over its cap"
#endif
#if PLAYER_IP_START < 1
#error "PLAYER_IP_START is under 1: no max IP counts as a save from before max IP"
#endif
#if TRAINERS_PER_TP < 1
#error "TRAINERS_PER_TP is under 1"
#endif

// The flag each GYM leader's script sets when the player beats them. The regions share their
// badge flags, so these, not the badges, tell how many leaders are beaten.
static const u16 sGymLeaderFlags[] =
{
    FLAG_DEFEATED_RUSTBORO_GYM,
    FLAG_DEFEATED_DEWFORD_GYM,
    FLAG_DEFEATED_MAUVILLE_GYM,
    FLAG_DEFEATED_LAVARIDGE_GYM,
    FLAG_DEFEATED_PETALBURG_GYM,
    FLAG_DEFEATED_FORTREE_GYM,
    FLAG_DEFEATED_MOSSDEEP_GYM,
    FLAG_DEFEATED_SOOTOPOLIS_GYM,
    FLAG_DEFEATED_BROCK,
    FLAG_DEFEATED_MISTY,
    FLAG_DEFEATED_LT_SURGE,
    FLAG_DEFEATED_ERIKA,
    FLAG_DEFEATED_KOGA,
    FLAG_DEFEATED_SABRINA,
    FLAG_DEFEATED_BLAINE,
    FLAG_DEFEATED_LEADER_GIOVANNI,
    FLAG_DEFEATED_VIOLET_GYM,
    FLAG_DEFEATED_AZALEA_TOWN_GYM,
    FLAG_DEFEATED_GOLDENROD_CITY_GYM,
    FLAG_DEFEATED_ECRUTEAK_CITY_GYM,
    FLAG_DEFEATED_CIANWOOD_GYM,
    FLAG_DEFEATED_OLIVINE_CITY_GYM,
    FLAG_DEFEATED_MAHOGANY_TOWN_GYM,
    FLAG_DEFEATED_BLACKTHORN_GYM,
};

// { TP, percent off }
static const u8 sTPShopDiscounts[][2] =
{
    PLAYER_TP_SHOP_DISCOUNTS
};

// For a new game
void ResetPlayerStats(void)
{
    SetPlayerIPMax(PLAYER_IP_START);
    RefillPlayerPoints();
}

// The AP and the IP are full again whenever the player is back in the field (SetMainCallback2)
void RefillPlayerPoints(void)
{
    SetPlayerIP(GetPlayerIPMax());
    SetPlayerAP(GetPlayerAPMax());
}

static u32 CountBeatenGymLeaders(void)
{
    u32 i;
    u32 leaders = 0;

    for (i = 0; i < ARRAY_COUNT(sGymLeaderFlags); i++)
    {
        if (FlagGet(sGymLeaderFlags[i]))
            leaders++;
    }
    return leaders;
}

static u32 GetAPMaxWithGymLeaders(u32 leaders)
{
    u32 maxAp = PLAYER_AP_START + PLAYER_AP_PER_GYM_LEADER * leaders;

    if (maxAp > PLAYER_AP_MAX)
        maxAp = PLAYER_AP_MAX;
    return maxAp;
}

// Max AP isn't kept: it is counted from the GYM leaders the player has beaten
u32 GetPlayerAPMax(void)
{
    return GetAPMaxWithGymLeaders(CountBeatenGymLeaders());
}

void SetPlayerAP(u32 ap)
{
    u32 maxAp = GetPlayerAPMax();

    if (ap > maxAp)
        ap = maxAp;
    SetGameStat(GAME_STAT_PLAYER_AP, ap);
}

u32 GetPlayerAP(void)
{
    u32 ap = GetGameStat(GAME_STAT_PLAYER_AP);
    u32 maxAp = GetPlayerAPMax();

    if (ap > maxAp)
        ap = maxAp;
    return ap;
}

u32 GetPlayerIPMax(void)
{
    u32 maxIp = GetGameStat(GAME_STAT_PLAYER_IP_MAX);
    if (maxIp < 1)
        maxIp = PLAYER_IP_MAX;
    else if (maxIp > PLAYER_IP_MAX)
        maxIp = PLAYER_IP_MAX;
    return maxIp;
}

void SetPlayerIPMax(u32 maxIp)
{
    if (maxIp < 1)
        maxIp = 1;
    else if (maxIp > PLAYER_IP_MAX)
        maxIp = PLAYER_IP_MAX;
    SetGameStat(GAME_STAT_PLAYER_IP_MAX, maxIp);
}

// For Common_EventScript_GainIP: raises max IP by VAR_0x8000
void IncreasePlayerIP(void)
{
    u32 increment = VarGet(VAR_0x8000);
    u32 maxIp = GetPlayerIPMax();
    u32 newMaxIp = maxIp + increment;

    if (newMaxIp > PLAYER_IP_MAX)
        newMaxIp = PLAYER_IP_MAX;

    SetPlayerIPMax(newMaxIp);

    // Align current IP with the new max IP for this function's effect.
    SetPlayerIP(newMaxIp);

    // What was gained, for Common_EventScript_GainIP: less than asked for at the cap
    VarSet(VAR_0x8000, newMaxIp - maxIp);
}

void SetPlayerIP(u32 ip)
{
    u32 maxIp = GetPlayerIPMax();

    if (ip > maxIp)
        ip = maxIp;
    SetGameStat(GAME_STAT_PLAYER_IP, ip);
}

u32 GetPlayerIP(void)
{
    u32 ip = GetGameStat(GAME_STAT_PLAYER_IP);
    u32 maxIp = GetPlayerIPMax();

    if (ip > maxIp)
        ip = maxIp;
    return ip;
}

// Trainer points: 1 for every TRAINERS_PER_TP trainers the player beats (CB2_EndTrainerBattle),
// and some for every GYM leader (GiveGymLeaderPoints). They make shops
// cheaper (GetPlayerTPShopDiscount), and a trainer whose .tpLimit the player has more TP than
// no longer walks up to them, and may ask for a rematch (see src/trainer_see.c: CheckTrainer,
// and TryRematchTrainersPerDay).
void SetPlayerTP(u32 tp)
{
    if (tp > PLAYER_TP_MAX)
        tp = PLAYER_TP_MAX;
    SetGameStat(GAME_STAT_PLAYER_TP, tp);
}

u32 GetPlayerTP(void)
{
    u32 tp = GetGameStat(GAME_STAT_PLAYER_TP);

    if (tp > PLAYER_TP_MAX)
        tp = PLAYER_TP_MAX;
    return tp;
}

void AddPlayerTP(u32 tp)
{
    SetPlayerTP(GetPlayerTP() + tp);
}

// For the trainers of a battle the player won: every TRAINERS_PER_TP of them are worth 1 TP
void CountBeatenTrainersForTP(u32 trainers)
{
    trainers += GetGameStat(GAME_STAT_PLAYER_TP_TRAINERS);
    AddPlayerTP(trainers / TRAINERS_PER_TP);
    SetGameStat(GAME_STAT_PLAYER_TP_TRAINERS, trainers % TRAINERS_PER_TP);
}

// What the player's TP take off the prices of the Poke Marts, in percent
u32 GetPlayerTPShopDiscount(void)
{
    u32 tp = GetPlayerTP();
    u32 discount = 0;
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sTPShopDiscounts); i++)
    {
        if (tp >= sTPShopDiscounts[i][0] && discount < sTPShopDiscounts[i][1])
            discount = sTPShopDiscounts[i][1];
    }
    return discount;
}

// Knowledge points: only the GYM leaders give any yet
u32 GetPlayerKP(void)
{
    u32 kp = GetGameStat(GAME_STAT_PLAYER_KP);

    if (kp > PLAYER_KP_MAX)
        kp = PLAYER_KP_MAX;
    return kp;
}

void AddPlayerKP(u32 kp)
{
    kp += GetPlayerKP();
    if (kp > PLAYER_KP_MAX)
        kp = PLAYER_KP_MAX;
    SetGameStat(GAME_STAT_PLAYER_KP, kp);
}

static const u8 sText_YouGained[] = _("You gained ");
static const u8 sText_GainedAP[] = _(" AP");
static const u8 sText_GainedIP[] = _(" IP");
static const u8 sText_GainedTP[] = _(" TP");
static const u8 sText_GainedKP[] = _(" KP");
static const u8 sText_GainedComma[] = _(", ");
static const u8 sText_GainedCommaNewLine[] = _(",\n");
static const u8 sText_GainedAnd[] = _(" and ");
static const u8 sText_GainedNewLineAnd[] = _("\nand ");
static const u8 sText_GainedEnd[] = _("!");

static const u8 *const sGainedPointNames[] =
{
    sText_GainedAP,
    sText_GainedIP,
    sText_GainedTP,
    sText_GainedKP,
};

// For the script of a GYM leader the player has just beaten for the first time
// (Common_EventScript_GymLeaderPoints): some of each of the player's points
// (PLAYER_AP_PER_GYM_LEADER and the like), unless they are as high as they get. Max AP comes
// with the leader's flag (GetPlayerAPMax), which that script has set; the others are given
// here. Leaves what the player gained in gStringVar4 and how many of their stats went up, 0 if
// none did, in VAR_RESULT.
void GiveGymLeaderPoints(void)
{
    u32 gained[ARRAY_COUNT(sGainedPointNames)];
    u32 leaders = CountBeatenGymLeaders();
    u32 count = 0;
    u32 shown = 0;
    u32 i;
    u32 before;
    u8 *str;

    // Max AP has gone up already: by what it is higher than it was without this leader
    before = GetAPMaxWithGymLeaders(leaders != 0 ? leaders - 1 : 0);
    gained[0] = GetPlayerAPMax() - before;
    SetPlayerAP(GetPlayerAPMax());

    before = GetPlayerIPMax();
    SetPlayerIPMax(before + PLAYER_IP_PER_GYM_LEADER);
    SetPlayerIP(GetPlayerIPMax());
    gained[1] = GetPlayerIPMax() - before;

    before = GetPlayerTP();
    AddPlayerTP(PLAYER_TP_PER_GYM_LEADER);
    gained[2] = GetPlayerTP() - before;

    before = GetPlayerKP();
    AddPlayerKP(PLAYER_KP_PER_GYM_LEADER);
    gained[3] = GetPlayerKP() - before;

    for (i = 0; i < ARRAY_COUNT(gained); i++)
    {
        if (gained[i] != 0)
            count++;
    }

    // Two to a line: "You gained 1 AP, 1 IP,\n1 TP and 1 KP!"
    str = StringCopy(gStringVar4, sText_YouGained);
    for (i = 0; i < ARRAY_COUNT(gained); i++)
    {
        if (gained[i] == 0)
            continue;
        if (shown != 0)
        {
            if (shown == count - 1)
                str = StringCopy(str, shown == 2 ? sText_GainedNewLineAnd : sText_GainedAnd);
            else
                str = StringCopy(str, shown == 2 ? sText_GainedCommaNewLine : sText_GainedComma);
        }
        str = ConvertIntToDecimalStringN(str, gained[i], STR_CONV_MODE_LEFT_ALIGN, 3);
        str = StringCopy(str, sGainedPointNames[i]);
        shown++;
    }
    StringCopy(str, sText_GainedEnd);
    gSpecialVar_Result = count;
}
