#if defined LEGACY_DATABASE_INCLUDED
    #endinput
#endif
#define LEGACY_DATABASE_INCLUDED

new MySQL:g_SQL = MYSQL_INVALID_HANDLE;
new gDatabaseAutosaveTimer = -1;

forward Database_AutosaveTick();

stock Database_Connect()
{
    if (g_SQL != MYSQL_INVALID_HANDLE)
    {
        mysql_close(g_SQL);
        g_SQL = MYSQL_INVALID_HANDLE;
    }

    g_SQL = mysql_connect(MYSQL_HOST, MYSQL_USER, MYSQL_PASSWORD, MYSQL_DATABASE);
    if (g_SQL == MYSQL_INVALID_HANDLE)
    {
        print("[LegacyRP] ERROR: MySQL connection failed. Check config.inc and database privileges.");
        return 0;
    }

    new error = mysql_errno(g_SQL);
    if (error != 0)
    {
        printf("[LegacyRP] ERROR: MySQL connection returned error %d.", error);
        mysql_close(g_SQL);
        g_SQL = MYSQL_INVALID_HANDLE;
        return 0;
    }

    mysql_set_charset("utf8mb4", g_SQL);
    print("[LegacyRP] MySQL connection established.");
    return 1;
}

stock SavePlayerCharacter(playerid)
{
    if (g_SQL == MYSQL_INVALID_HANDLE || !IsPlayerConnected(playerid)
        || !gPlayerLoggedIn[playerid] || gPlayerAccountId[playerid] <= 0)
        return 0;

    new query[768];
    new Float:x, Float:y, Float:z, Float:a;
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, a);
    mysql_format(g_SQL, query, sizeof(query),
        "UPDATE characters SET level=%d, money=%d, bank_money=%d, skin=%d, deaths=%d, job=%d, job_rank=%d, job_xp=%d, x=%f, y=%f, z=%f, angle=%f WHERE account_id=%d",
        gPlayerLevel[playerid], GetPlayerMoney(playerid), gPlayerBankMoney[playerid],
        GetPlayerSkin(playerid), gPlayerDeaths[playerid], gPlayerJob[playerid],
        gPlayerJobRank[playerid], gPlayerJobXP[playerid],
        x, y, z, a, gPlayerAccountId[playerid]);
    mysql_tquery(g_SQL, query);
    return 1;
}


public Database_AutosaveTick()
{
    if (g_SQL == MYSQL_INVALID_HANDLE) return 0;

    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
    {
        if (!IsPlayerConnected(playerid) || !gPlayerLoggedIn[playerid]) continue;
        SavePlayerCharacter(playerid);
    }
    return 1;
}
