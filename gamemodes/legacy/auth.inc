#if defined LEGACY_AUTH_INCLUDED
    #endinput
#endif
#define LEGACY_AUTH_INCLUDED

forward Auth_OnAccountCheck(playerid, sessionid);
forward Auth_OnPasswordHashed(playerid, sessionid);
forward Auth_OnPasswordChecked(playerid, sessionid);
forward Auth_OnAccountCreated(playerid, sessionid);
forward Auth_OnCharacterLoaded(playerid, sessionid);
forward Auth_OnCharacterCreated(playerid, sessionid);

stock Auth_IsSessionValid(playerid, sessionid)
{
    return IsPlayerConnected(playerid) && gPlayerSession[playerid] == sessionid;
}

stock Auth_ShowCheckingMenu(playerid)
{
    ShowPlayerMenuUI(playerid, MENU_MODE_CHECKING,
        "LEGACY RP | \207\206\196\202\203\222\215\197\205\200\197",
        "\207\240\238\226\229\240\255\229\236 \224\234\234\224\243\237\242 \232 \231\224\227\240\243\230\224\229\236 \228\224\237\237\251\229.\n\221\242\238 \231\224\233\236\184\242 \237\229\241\234\238\235\252\234\238 \241\229\234\243\237\228.",
        "", "", "", "",
        "LEGACY RP | ACCOUNT SERVICE");
    return 1;
}

stock Auth_ShowDatabaseErrorMenu(playerid)
{
    ShowPlayerMenuUI(playerid, MENU_MODE_DATABASE_ERROR,
        "LEGACY RP | \193\192\199\192 \196\192\205\205\219\213",
        "\205\229 \243\228\224\235\238\241\252 \241\226\255\231\224\242\252\241\255 \241 \225\224\231\238\233 \228\224\237\237\251\245.\n\207\240\238\226\229\240\252\242\229 \239\238\228\234\235\254\247\229\237\232\229 \232 \237\224\241\242\240\238\233\234\232 \241\229\240\226\229\240\224.",
        "\207\206\194\210\206\208\200\210\220 \207\206\196\202\203\222\215\197\205\200\197", "", "", "",
        "DATABASE CONNECTION ERROR");
    return 1;
}

stock Auth_ShowRegisterMenu(playerid)
{
    ShowPlayerMenuUI(playerid, MENU_MODE_REGISTER,
        "LEGACY RP | \208\197\195\200\209\210\208\192\214\200\223",
        "\192\234\234\224\243\237\242 \241 \242\224\234\232\236 \237\232\234\238\236 \237\229 \237\224\233\228\229\237.\n\209\238\231\228\224\233\242\229 \239\224\240\238\235\252 \228\235\232\237\238\233 \238\242 6 \228\238 64 \241\232\236\226\238\235\238\226.",
        "\209\206\199\196\192\210\220 \192\202\202\192\211\205\210", "", "", "",
        "\205\224\230\236\232\242\229 \234\237\238\239\234\243, \247\242\238\225\251 \226\226\229\241\242\232 \239\224\240\238\235\252.");
    return 1;
}

stock Auth_ShowLoginMenu(playerid)
{
    ShowPlayerMenuUI(playerid, MENU_MODE_LOGIN,
        "LEGACY RP | \192\194\210\206\208\200\199\192\214\200\223",
        "\194\226\229\228\232\242\229 \239\224\240\238\235\252 \238\242 \226\224\248\229\227\238 \224\234\234\224\243\237\242\224,\n\247\242\238\225\251 \239\240\238\228\238\235\230\232\242\252 \232\227\240\243.",
        "\194\206\201\210\200 \194 \192\202\202\192\211\205\210", "", "", "",
        "\207\224\240\238\235\252 \226\226\238\228\232\242\241\255 \226 \238\242\228\229\235\252\237\238\236 \231\224\249\232\249\184\237\237\238\236 \239\238\235\229.");
    return 1;
}

stock Auth_ShowSpawnMenu(playerid)
{
    if (gPlayerLoggedIn[playerid])
    {
        GetPlayerPos(playerid, gPlayerSavedX[playerid], gPlayerSavedY[playerid], gPlayerSavedZ[playerid]);
        GetPlayerFacingAngle(playerid, gPlayerSavedA[playerid]);
        TogglePlayerControllable(playerid, false);
    }

    ShowPlayerMenuUI(playerid, MENU_MODE_SPAWN,
        "LEGACY RP | \194\219\193\206\208 \204\197\209\210\192 \207\206\223\194\203\197\205\200\223",
        "\194\251\225\229\240\232\242\229, \227\228\229 \226\224\248 \239\229\240\241\238\237\224\230 \237\224\247\237\184\242 \232\227\240\243.",
        "\207\206\209\203\197\196\205\197\197 \204\197\209\210\206", "\203\206\209-\209\192\205\210\206\209", "\209\192\205-\212\200\197\208\208\206", "\203\192\209-\194\197\205\210\211\208\192\209",
        "\194\251\225\238\240 \236\229\241\242\224 \239\238\255\226\235\229\237\232\255 \228\238\241\242\243\239\229\237 \242\238\235\252\234\238 \239\238\241\235\229 \226\245\238\228\224.");
    return 1;
}

stock Auth_CheckAccount(playerid)
{
    if (g_SQL == MYSQL_INVALID_HANDLE && !Database_Connect())
    {
        Auth_ShowDatabaseErrorMenu(playerid);
        return 0;
    }

    new name[MAX_PLAYER_NAME + 1], query[160];
    GetPlayerName(playerid, name, sizeof(name));
    mysql_format(g_SQL, query, sizeof(query),
        "SELECT id, password_hash, admin_level FROM accounts WHERE username='%e' LIMIT 1", name);
    if (!mysql_tquery(g_SQL, query, "Auth_OnAccountCheck", "dd", playerid, gPlayerSession[playerid]))
    {
        Auth_ShowDatabaseErrorMenu(playerid);
        return 0;
    }
    return 1;
}

public Auth_OnAccountCheck(playerid, sessionid)
{
    if (!Auth_IsSessionValid(playerid, sessionid)) return 1;

    if (g_SQL == MYSQL_INVALID_HANDLE || mysql_errno(g_SQL) != 0)
    {
        Auth_ShowDatabaseErrorMenu(playerid);
        return 1;
    }

    if (cache_num_rows() == 0)
    {
        Auth_ShowRegisterMenu(playerid);
        return 1;
    }

    cache_get_value_name_int(0, "id", gPlayerAccountId[playerid]);
    cache_get_value_name_int(0, "admin_level", gPlayerAdmin[playerid]);
    cache_get_value_name(0, "password_hash", gPlayerPasswordHash[playerid], BCRYPT_HASH_LENGTH);
    Auth_ShowLoginMenu(playerid);
    return 1;
}

stock Auth_OnDialogResponse(playerid, dialogid, response, const inputtext[])
{
    if (dialogid != DIALOG_REGISTER && dialogid != DIALOG_LOGIN) return 0;
    if (!response)
    {
        Kick(playerid);
        return 1;
    }

    new length = strlen(inputtext);
    if (length < LEGACY_MIN_PASSWORD || length > LEGACY_MAX_PASSWORD)
    {
        SendClientMessage(playerid, COLOR_RED, "\207\224\240\238\235\252 \228\238\235\230\229\237 \241\238\228\229\240\230\224\242\252 \238\242 6 \228\238 64 \241\232\236\226\238\235\238\226.");
        if (dialogid == DIALOG_REGISTER) Auth_ShowRegisterMenu(playerid);
        else Auth_ShowLoginMenu(playerid);
        return 1;
    }

    new password[LEGACY_MAX_PASSWORD + 1];
    format(password, sizeof(password), "%s", inputtext);

    if (dialogid == DIALOG_REGISTER)
        bcrypt_hash(password, BCRYPT_COST, "Auth_OnPasswordHashed", "dd", playerid, gPlayerSession[playerid]);
    else
        bcrypt_check(password, gPlayerPasswordHash[playerid], "Auth_OnPasswordChecked", "dd", playerid, gPlayerSession[playerid]);
    return 1;
}

stock Auth_OnPlayerClickMenu(playerid, PlayerText:playertextid)
{
    if (gPlayerMenuMode[playerid] == MENU_MODE_NONE) return 0;

    if (gPlayerMenuMode[playerid] == MENU_MODE_DATABASE_ERROR
        && playertextid == gPlayerMenuTD[playerid][MENU_BUTTON_1])
    {
        Auth_ShowCheckingMenu(playerid);
        if (!Database_Connect())
        {
            Auth_ShowDatabaseErrorMenu(playerid);
            return 1;
        }
        Auth_CheckAccount(playerid);
        return 1;
    }

    if (playertextid == gPlayerMenuTD[playerid][MENU_BUTTON_1])
    {
        if (gPlayerMenuMode[playerid] == MENU_MODE_REGISTER)
        {
            gPlayerMenuMode[playerid] = MENU_MODE_NONE;
            CancelSelectTextDraw(playerid);
            gPlayerMenuMode[playerid] = MENU_MODE_REGISTER;
            ShowPlayerDialog(playerid, DIALOG_REGISTER, DIALOG_STYLE_PASSWORD,
                "Legacy RP | \209\238\231\228\224\237\232\229 \224\234\234\224\243\237\242\224", "\207\240\232\228\243\236\224\233\242\229 \239\224\240\238\235\252 (6-64 \241\232\236\226\238\235\224):",
                "\209\238\231\228\224\242\252", "\194\251\245\238\228");
            return 1;
        }
        if (gPlayerMenuMode[playerid] == MENU_MODE_LOGIN)
        {
            gPlayerMenuMode[playerid] = MENU_MODE_NONE;
            CancelSelectTextDraw(playerid);
            gPlayerMenuMode[playerid] = MENU_MODE_LOGIN;
            ShowPlayerDialog(playerid, DIALOG_LOGIN, DIALOG_STYLE_PASSWORD,
                "Legacy RP | \194\245\238\228 \226 \224\234\234\224\243\237\242", "\194\226\229\228\232\242\229 \239\224\240\238\235\252 \238\242 \226\224\248\229\227\238 \224\234\234\224\243\237\242\224:",
                "\194\238\233\242\232", "\194\251\245\238\228");
            return 1;
        }
        if (gPlayerMenuMode[playerid] == MENU_MODE_SPAWN)
        {
            Auth_SpawnPlayerAt(playerid, 0);
            return 1;
        }
    }

    if (gPlayerMenuMode[playerid] == MENU_MODE_SPAWN)
    {
        if (playertextid == gPlayerMenuTD[playerid][MENU_BUTTON_2])
        {
            Auth_SpawnPlayerAt(playerid, 1);
            return 1;
        }
        if (playertextid == gPlayerMenuTD[playerid][MENU_BUTTON_3])
        {
            Auth_SpawnPlayerAt(playerid, 2);
            return 1;
        }
        if (playertextid == gPlayerMenuTD[playerid][MENU_BUTTON_4])
        {
            Auth_SpawnPlayerAt(playerid, 3);
            return 1;
        }
    }
    return 0;
}

stock Auth_SpawnPlayerAt(playerid, location)
{
    new Float:x, Float:y, Float:z, Float:a;
    switch (location)
    {
        case 0:
        {
            x = gPlayerSavedX[playerid];
            y = gPlayerSavedY[playerid];
            z = gPlayerSavedZ[playerid];
            a = gPlayerSavedA[playerid];
        }
        case 1:
        {
            x = LEGACY_SPAWN_X;
            y = LEGACY_SPAWN_Y;
            z = LEGACY_SPAWN_Z;
            a = LEGACY_SPAWN_A;
        }
        case 2:
        {
            x = LEGACY_SPAWN_SF_X;
            y = LEGACY_SPAWN_SF_Y;
            z = LEGACY_SPAWN_SF_Z;
            a = LEGACY_SPAWN_SF_A;
        }
        case 3:
        {
            x = LEGACY_SPAWN_LV_X;
            y = LEGACY_SPAWN_LV_Y;
            z = LEGACY_SPAWN_LV_Z;
            a = LEGACY_SPAWN_LV_A;
        }
    }

    HidePlayerMenuUI(playerid);
    SetSpawnInfo(playerid, NO_TEAM, gPlayerSkin[playerid], x, y, z, a, 0, 0, 0, 0, 0, 0);
    gPlayerLoggedIn[playerid] = 1;
    TogglePlayerSpectating(playerid, false);
    SpawnPlayer(playerid);
    TogglePlayerControllable(playerid, true);
    UpdatePlayerHud(playerid);
    SendClientMessage(playerid, COLOR_GREEN, "\194\251 \243\241\239\229\248\237\238 \226\238\248\235\232. \196\238\225\240\238 \239\238\230\224\235\238\226\224\242\252 \237\224 Legacy RP!");
    return 1;
}

public Auth_OnPasswordHashed(playerid, sessionid)
{
    if (!Auth_IsSessionValid(playerid, sessionid)) return 1;

    new hash[BCRYPT_HASH_LENGTH], name[MAX_PLAYER_NAME + 1], query[512];
    if (g_SQL == MYSQL_INVALID_HANDLE)
    {
        Auth_ShowDatabaseErrorMenu(playerid);
        return 1;
    }
    bcrypt_get_hash(hash);
    if (hash[0] == EOS)
    {
        SendClientMessage(playerid, COLOR_RED, "Password hash generation failed. Please try again.");
        Auth_ShowRegisterMenu(playerid);
        return 1;
    }
    GetPlayerName(playerid, name, sizeof(name));

    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO accounts (username, password_hash) VALUES ('%e', '%e')", name, hash);
    if (!mysql_tquery(g_SQL, query, "Auth_OnAccountCreated", "dd", playerid, sessionid))
    {
        Auth_ShowDatabaseErrorMenu(playerid);
        return 1;
    }
    return 1;
}

public Auth_OnAccountCreated(playerid, sessionid)
{
    if (!Auth_IsSessionValid(playerid, sessionid)) return 1;
    if (cache_insert_id() <= 0)
    {
        Auth_ShowDatabaseErrorMenu(playerid);
        return 1;
    }
    gPlayerAccountId[playerid] = cache_insert_id();
    SendClientMessage(playerid, COLOR_GREEN, "\192\234\234\224\243\237\242 \241\238\231\228\224\237. \209\238\231\228\224\184\236 \239\229\240\241\238\237\224\230\224...");
    Auth_LoadCharacter(playerid);
    return 1;
}

public Auth_OnPasswordChecked(playerid, sessionid)
{
    if (!Auth_IsSessionValid(playerid, sessionid)) return 1;
    if (!bcrypt_is_equal())
    {
        SendClientMessage(playerid, COLOR_RED, "\205\229\226\229\240\237\251\233 \239\224\240\238\235\252.");
        Auth_ShowLoginMenu(playerid);
        return 1;
    }

    new query[128];
    mysql_format(g_SQL, query, sizeof(query),
        "UPDATE accounts SET last_login=NOW() WHERE id=%d", gPlayerAccountId[playerid]);
    mysql_tquery(g_SQL, query);
    Auth_LoadCharacter(playerid);
    return 1;
}

stock Auth_LoadCharacter(playerid)
{
    new query[192];
    mysql_format(g_SQL, query, sizeof(query),
        "SELECT id, level, money, bank_money, skin, deaths, job, job_rank, job_xp, x, y, z, angle FROM characters WHERE account_id=%d LIMIT 1",
        gPlayerAccountId[playerid]);
    if (!mysql_tquery(g_SQL, query, "Auth_OnCharacterLoaded", "dd", playerid, gPlayerSession[playerid]))
    {
        Auth_ShowDatabaseErrorMenu(playerid);
        return 0;
    }
    return 1;
}

public Auth_OnCharacterLoaded(playerid, sessionid)
{
    if (!Auth_IsSessionValid(playerid, sessionid)) return 1;

    if (g_SQL == MYSQL_INVALID_HANDLE || mysql_errno(g_SQL) != 0)
    {
        Auth_ShowDatabaseErrorMenu(playerid);
        return 1;
    }

    if (cache_num_rows() == 0)
    {
        new query[256];
        mysql_format(g_SQL, query, sizeof(query),
            "INSERT INTO characters (account_id, level, money, bank_money, skin, job, job_rank, job_xp, x, y, z, angle) VALUES (%d, 1, %d, %d, %d, 0, 1, 0, %f, %f, %f, %f)",
            gPlayerAccountId[playerid], LEGACY_START_MONEY, LEGACY_START_BANK_MONEY, LEGACY_START_SKIN,
            LEGACY_SPAWN_X, LEGACY_SPAWN_Y, LEGACY_SPAWN_Z, LEGACY_SPAWN_A);
        if (!mysql_tquery(g_SQL, query, "Auth_OnCharacterCreated", "dd", playerid, sessionid))
        {
            Auth_ShowDatabaseErrorMenu(playerid);
            return 1;
        }
        return 1;
    }

    cache_get_value_name_int(0, "id", gPlayerCharacterId[playerid]);
    cache_get_value_name_int(0, "level", gPlayerLevel[playerid]);
    new money, skin, deaths;
    cache_get_value_name_int(0, "money", money);
    cache_get_value_name_int(0, "bank_money", gPlayerBankMoney[playerid]);
    cache_get_value_name_int(0, "skin", skin);
    cache_get_value_name_int(0, "deaths", deaths);
    cache_get_value_name_int(0, "job", gPlayerJob[playerid]);
    cache_get_value_name_int(0, "job_rank", gPlayerJobRank[playerid]);
    cache_get_value_name_int(0, "job_xp", gPlayerJobXP[playerid]);
    gPlayerDeaths[playerid] = deaths;

    cache_get_value_name_float(0, "x", gPlayerSavedX[playerid]);
    cache_get_value_name_float(0, "y", gPlayerSavedY[playerid]);
    cache_get_value_name_float(0, "z", gPlayerSavedZ[playerid]);
    cache_get_value_name_float(0, "angle", gPlayerSavedA[playerid]);
    Auth_FinishLogin(playerid, money, skin);
    return 1;
}

public Auth_OnCharacterCreated(playerid, sessionid)
{
    if (!Auth_IsSessionValid(playerid, sessionid)) return 1;
    gPlayerCharacterId[playerid] = cache_insert_id();
    if (gPlayerCharacterId[playerid] <= 0)
    {
        Auth_ShowDatabaseErrorMenu(playerid);
        return 1;
    }
    gPlayerBankMoney[playerid] = LEGACY_START_BANK_MONEY;
    gPlayerJob[playerid] = JOB_NONE;
    gPlayerJobRank[playerid] = 1;
    gPlayerJobXP[playerid] = 0;
    gPlayerSavedX[playerid] = LEGACY_SPAWN_X;
    gPlayerSavedY[playerid] = LEGACY_SPAWN_Y;
    gPlayerSavedZ[playerid] = LEGACY_SPAWN_Z;
    gPlayerSavedA[playerid] = LEGACY_SPAWN_A;
    Auth_FinishLogin(playerid, LEGACY_START_MONEY, LEGACY_START_SKIN);
    return 1;
}

stock Auth_FinishLogin(playerid, money, skin)
{
    // Gameplay is unlocked only after the player selects a spawn location.
    gPlayerSkin[playerid] = skin;
    ResetPlayerMoney(playerid);
    GivePlayerMoney(playerid, money);
    SetPlayerSkin(playerid, skin);
    Auth_ShowSpawnMenu(playerid);
    return 1;
}


stock Auth_IsQueryForPlayer(playerid, const callback[], const query[])
{
    new filter[64];

    if (!strcmp(callback, "Auth_OnAccountCheck", true)
        || !strcmp(callback, "Auth_OnAccountCreated", true))
    {
        new name[MAX_PLAYER_NAME + 1];
        GetPlayerName(playerid, name, sizeof(name));
        format(filter, sizeof(filter), "%s", name);
    }
    else if (!strcmp(callback, "Auth_OnCharacterLoaded", true))
    {
        format(filter, sizeof(filter), "account_id=%d ", gPlayerAccountId[playerid]);
    }
    else if (!strcmp(callback, "Auth_OnCharacterCreated", true))
    {
        format(filter, sizeof(filter), "VALUES (%d,", gPlayerAccountId[playerid]);
    }
    else return 0;

    return strfind(query, filter, true) != -1;
}

public OnQueryError(errorid, const error[], const callback[], const query[], MySQL:handle)
{
    #pragma unused handle
    printf("[LegacyRP] MySQL query error %d: %s | callback: %s", errorid, error, callback);

    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
    {
        if (!IsPlayerConnected(playerid) || gPlayerLoggedIn[playerid]) continue;
        if (gPlayerMenuMode[playerid] != MENU_MODE_CHECKING
            && gPlayerMenuMode[playerid] != MENU_MODE_REGISTER
            && gPlayerMenuMode[playerid] != MENU_MODE_LOGIN)
            continue;

        if (Auth_IsQueryForPlayer(playerid, callback, query))
            Auth_ShowDatabaseErrorMenu(playerid);
    }
    return 1;
}
