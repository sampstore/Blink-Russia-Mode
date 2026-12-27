#if defined LEGACY_PLAYER_INCLUDED
    #endinput
#endif
#define LEGACY_PLAYER_INCLUDED

new gPlayerSession[MAX_PLAYERS];
new gPlayerAccountId[MAX_PLAYERS];
new gPlayerCharacterId[MAX_PLAYERS];
new gPlayerLevel[MAX_PLAYERS];
new gPlayerAdmin[MAX_PLAYERS];
new gPlayerDeaths[MAX_PLAYERS];
new gPlayerLoggedIn[MAX_PLAYERS];
new gPlayerPasswordHash[MAX_PLAYERS][BCRYPT_HASH_LENGTH];

stock ResetPlayerData(playerid)
{
    gPlayerAccountId[playerid] = 0;
    gPlayerCharacterId[playerid] = 0;
    gPlayerLevel[playerid] = 1;
    gPlayerAdmin[playerid] = 0;
    gPlayerDeaths[playerid] = 0;
    gPlayerLoggedIn[playerid] = 0;
    gPlayerPasswordHash[playerid][0] = EOS;
    return 1;
}
