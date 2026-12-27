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
new gPlayerMenuMode[MAX_PLAYERS];
new gPlayerSkin[MAX_PLAYERS];
new gPlayerPasswordHash[MAX_PLAYERS][BCRYPT_HASH_LENGTH];

new Float:gPlayerSavedX[MAX_PLAYERS];
new Float:gPlayerSavedY[MAX_PLAYERS];
new Float:gPlayerSavedZ[MAX_PLAYERS];
new Float:gPlayerSavedA[MAX_PLAYERS];

stock ResetPlayerData(playerid)
{
    gPlayerAccountId[playerid] = 0;
    gPlayerCharacterId[playerid] = 0;
    gPlayerLevel[playerid] = 1;
    gPlayerAdmin[playerid] = 0;
    gPlayerDeaths[playerid] = 0;
    gPlayerLoggedIn[playerid] = 0;
    gPlayerMenuMode[playerid] = MENU_MODE_NONE;
    gPlayerSkin[playerid] = LEGACY_START_SKIN;
    gPlayerPasswordHash[playerid][0] = EOS;
    gPlayerSavedX[playerid] = LEGACY_SPAWN_X;
    gPlayerSavedY[playerid] = LEGACY_SPAWN_Y;
    gPlayerSavedZ[playerid] = LEGACY_SPAWN_Z;
    gPlayerSavedA[playerid] = LEGACY_SPAWN_A;
    return 1;
}
