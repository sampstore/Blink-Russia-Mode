#if defined LEGACY_DATABASE_INCLUDED
    #endinput
#endif
#define LEGACY_DATABASE_INCLUDED

new MySQL:g_SQL = MYSQL_INVALID_HANDLE;
new gDatabaseAutosaveTimer = -1;

new gMySQLHost[128];
new gMySQLUser[128];
new gMySQLPassword[256];
new gMySQLDatabase[128];
new gMySQLPort = 3306;

forward Database_AutosaveTick();

stock Database_TrimConfigString(string[])
{
    new length = strlen(string);
    while (length > 0)
    {
        new character = string[length - 1];
        if (character != '\r' && character != '\n'
            && character != ' ' && character != '\t')
            break;

        string[length - 1] = '\0';
        length--;
    }

    new start = 0;
    while (string[start] == ' ' || string[start] == '\t') start++;

    if (start > 0)
    {
        new index = 0;
        while (string[start] != '\0')
        {
            string[index++] = string[start++];
        }
        string[index] = '\0';
    }
    return 1;
}

stock Database_ParseConfigLine(line[])
{
    Database_TrimConfigString(line);

    if (line[0] == '\0' || line[0] == ';' || line[0] == '#'
        || line[0] == '[')
        return 1;

    new separator = strfind(line, "=");
    if (separator <= 0) return 1;

    new key[64];
    new value[384];
    strmid(key, line, 0, separator, sizeof(key));
    strmid(value, line, separator + 1, strlen(line), sizeof(value));
    Database_TrimConfigString(key);
    Database_TrimConfigString(value);

    if (!strcmp(key, "host", true) || !strcmp(key, "hostname", true))
    {
        format(gMySQLHost, sizeof(gMySQLHost), "%s", value);
    }
    else if (!strcmp(key, "user", true) || !strcmp(key, "username", true))
    {
        format(gMySQLUser, sizeof(gMySQLUser), "%s", value);
    }
    else if (!strcmp(key, "password", true) || !strcmp(key, "pass", true))
    {
        format(gMySQLPassword, sizeof(gMySQLPassword), "%s", value);
    }
    else if (!strcmp(key, "database", true) || !strcmp(key, "dbname", true)
        || !strcmp(key, "db", true))
    {
        format(gMySQLDatabase, sizeof(gMySQLDatabase), "%s", value);
    }
    else if (!strcmp(key, "port", true))
    {
        gMySQLPort = strval(value);
    }
    return 1;
}

stock Database_LoadConfig()
{
    gMySQLHost[0] = '\0';
    gMySQLUser[0] = '\0';
    gMySQLPassword[0] = '\0';
    gMySQLDatabase[0] = '\0';
    gMySQLPort = 3306;

    // A bare filename is resolved inside the server's scriptfiles directory.
    new File:configFile = fopen("mysql.ini", io_read);
    if (!configFile)
    {
        print("[LegacyRP][MySQL] Cannot open scriptfiles/mysql.ini.");
        print("[LegacyRP][MySQL] Upload mysql.ini to the server's scriptfiles directory.");
        return 0;
    }

    new line[512];
    new lineLength = 0;
    new character;

    // Read character-by-character so blank lines do not terminate the parser.
    while (true)
    {
        character = fgetchar(configFile, false);
        if (character == EOF)
        {
            if (lineLength > 0)
            {
                line[lineLength] = '\0';
                Database_ParseConfigLine(line);
            }
            break;
        }

        if (character == '\n')
        {
            line[lineLength] = '\0';
            Database_ParseConfigLine(line);
            lineLength = 0;
            continue;
        }

        if (lineLength < sizeof(line) - 1)
        {
            line[lineLength++] = character;
        }
    }

    fclose(configFile);

    if (!gMySQLHost[0] || !gMySQLUser[0] || !gMySQLPassword[0]
        || !gMySQLDatabase[0])
    {
        print("[LegacyRP][MySQL] mysql.ini requires host, user, password and database.");
        return 0;
    }

    if (gMySQLPort < 1 || gMySQLPort > 65535)
    {
        print("[LegacyRP][MySQL] Invalid port in scriptfiles/mysql.ini (valid range: 1-65535).");
        return 0;
    }

    printf("[LegacyRP][MySQL] Configuration loaded from scriptfiles/mysql.ini (port %d).",
        gMySQLPort);
    return 1;
}

stock Database_Connect()
{
    if (g_SQL != MYSQL_INVALID_HANDLE)
    {
        mysql_close(g_SQL);
        g_SQL = MYSQL_INVALID_HANDLE;
    }

    if (!Database_LoadConfig()) return 0;

    // BlueG MySQL R41-4 configures the TCP port through MySQLOpt.
    mysql_log(ERROR | WARNING);

    new MySQLOpt:option_id = mysql_init_options();
    mysql_set_option(option_id, SERVER_PORT, gMySQLPort);
    mysql_set_option(option_id, AUTO_RECONNECT, true);

    g_SQL = mysql_connect(
        gMySQLHost,
        gMySQLUser,
        gMySQLPassword,
        gMySQLDatabase,
        option_id
    );

    if (g_SQL == MYSQL_INVALID_HANDLE)
    {
        printf("[LegacyRP][MySQL] Connection failed. Host='%s', User='%s', Database='%s', Port=%d.",
            gMySQLHost, gMySQLUser, gMySQLDatabase, gMySQLPort);
        print("[LegacyRP][MySQL] Check the MySQL plugin log for the exact server error.");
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
        gMySQLHost, gMySQLDatabase, gMySQLPort);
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
