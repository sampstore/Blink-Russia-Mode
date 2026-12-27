#if defined LEGACY_DATABASE_INCLUDED
    #endinput
#endif
#define LEGACY_DATABASE_INCLUDED

new MySQL:g_SQL = MYSQL_INVALID_HANDLE;

stock Database_Connect()
{
    g_SQL = mysql_connect(MYSQL_HOST, MYSQL_USER, MYSQL_PASSWORD, MYSQL_DATABASE);
    if (g_SQL == MYSQL_INVALID_HANDLE || mysql_errno(g_SQL) != 0)
    {
        print("[LegacyRP] ERROR: MySQL connection failed. Check database settings.");
        return 0;
    }
    print("[LegacyRP] MySQL connection established.");
    mysql_set_charset("utf8mb4", g_SQL);
    return 1;
}

stock SavePlayerCharacter(playerid)
{
    if (g_SQL == MYSQL_INVALID_HANDLE || !gPlayerLoggedIn[playerid] || gPlayerAccountId[playerid] <= 0)
        return 0;

    new query[512];
    new Float:x, Float:y, Float:z, Float:a;
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, a);

    mysql_format(g_SQL, query, sizeof(query),
        "UPDATE characters SET level=%d, money=%d, skin=%d, deaths=%d, x=%f, y=%f, z=%f, angle=%f WHERE account_id=%d",
        gPlayerLevel[playerid], GetPlayerMoney(playerid), GetPlayerSkin(playerid),
        gPlayerDeaths[playerid], x, y, z, a, gPlayerAccountId[playerid]);
    mysql_tquery(g_SQL, query);
    return 1;
}
