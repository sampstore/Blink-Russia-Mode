#if defined LEGACY_PLAYER_INCLUDED
    #endinput
#endif
#define LEGACY_PLAYER_INCLUDED

new gPlayerLevel[MAX_PLAYERS];
new gPlayerAdmin[MAX_PLAYERS];
new gPlayerLoggedIn[MAX_PLAYERS];

stock ResetPlayerData(playerid)
{
    gPlayerLevel[playerid] = 1;
    gPlayerAdmin[playerid] = 0;
    gPlayerLoggedIn[playerid] = 0;
    return 1;
}
