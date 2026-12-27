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

    // R41-4 configures the TCP port and reconnect behaviour through options.
    mysql_log(ERROR | WARNING);

    new MySQLOpt:option_id = mysql_init_options();
    mysql_set_option(option_id, SERVER_PORT, MYSQL_PORT);
    mysql_set_option(option_id, AUTO_RECONNECT, true);

    g_SQL = mysql_connect(
        MYSQL_HOST,
        MYSQL_USER,
        MYSQL_PASSWORD,
        MYSQL_DATABASE,
        option_id
    );

    if (g_SQL == MYSQL_INVALID_HANDLE)
    {
        printf("[LegacyRP][MySQL] Connection failed. Host='%s', User='%s', Database='%s', Port=%d.",
            MYSQL_HOST, MYSQL_USER, MYSQL_DATABASE, MYSQL_PORT);
        print("[LegacyRP][MySQL] Read the mysql plugin log for the exact MySQL error code and message.");
        return 0;
    }

    new error = mysql_errno(g_SQL);
    if (error != 0)
    {
        new errorText[256];
        mysql_error(errorText, sizeof(errorText), g_SQL);
        printf("[LegacyRP][MySQL] Connection error #%d: %s", error, errorText);
        mysql_close(g_SQL);
        g_SQL = MYSQL_INVALID_HANDLE;
        return 0;
    }

    mysql_set_charset("utf8mb4", g_SQL);
    printf("[LegacyRP][MySQL] Connected: host='%s', database='%s', port=%d.",
        MYSQL_HOST, MYSQL_DATABASE, MYSQL_PORT);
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
