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

stock Auth_CheckAccount(playerid)
{
    if (g_SQL == MYSQL_INVALID_HANDLE)
    {
        SendClientMessage(playerid, COLOR_RED, "Ошибка подключения к базе данных. Попробуйте позже.");
        Kick(playerid);
        return 0;
    }

    new name[MAX_PLAYER_NAME + 1], query[160];
    GetPlayerName(playerid, name, sizeof(name));
    mysql_format(g_SQL, query, sizeof(query),
        "SELECT id, password_hash FROM accounts WHERE username='%e' LIMIT 1", name);
    mysql_tquery(g_SQL, query, "Auth_OnAccountCheck", "dd", playerid, gPlayerSession[playerid]);
    return 1;
}

public Auth_OnAccountCheck(playerid, sessionid)
{
    if (!Auth_IsSessionValid(playerid, sessionid)) return 1;

    if (cache_num_rows() == 0)
    {
        ShowPlayerDialog(playerid, DIALOG_REGISTER, DIALOG_STYLE_PASSWORD,
            "{D71920}Legacy RP | Регистрация",
            "Аккаунт не найден. Придумайте пароль (6-64 символа):",
            "Создать", "Выход");
        return 1;
    }

    cache_get_value_name_int(0, "id", gPlayerAccountId[playerid]);
    cache_get_value_name(0, "password_hash", gPlayerPasswordHash[playerid], BCRYPT_HASH_LENGTH);
    ShowPlayerDialog(playerid, DIALOG_LOGIN, DIALOG_STYLE_PASSWORD,
        "{D71920}Legacy RP | Авторизация",
        "Введите пароль от вашего аккаунта:",
        "Войти", "Выход");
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
        SendClientMessage(playerid, COLOR_RED, "Пароль должен содержать от 6 до 64 символов.");
        if (dialogid == DIALOG_REGISTER)
            ShowPlayerDialog(playerid, DIALOG_REGISTER, DIALOG_STYLE_PASSWORD, "Legacy RP | Регистрация", "Введите пароль (6-64 символа):", "Создать", "Выход");
        else
            ShowPlayerDialog(playerid, DIALOG_LOGIN, DIALOG_STYLE_PASSWORD, "Legacy RP | Авторизация", "Введите пароль:", "Войти", "Выход");
        return 1;
    }

    // Copy dialog input into a local Pawn string buffer before passing it to bcrypt natives.
    new password[LEGACY_MAX_PASSWORD + 1];
    format(password, sizeof(password), "%s", inputtext);

    if (dialogid == DIALOG_REGISTER)
        bcrypt_hash(password, BCRYPT_COST, "Auth_OnPasswordHashed", "dd", playerid, gPlayerSession[playerid]);
    else
        bcrypt_check(password, gPlayerPasswordHash[playerid], "Auth_OnPasswordChecked", "dd", playerid, gPlayerSession[playerid]);
    return 1;
}

public Auth_OnPasswordHashed(playerid, sessionid)
{
    if (!Auth_IsSessionValid(playerid, sessionid)) return 1;

    new hash[BCRYPT_HASH_LENGTH], name[MAX_PLAYER_NAME + 1], query[512];
    bcrypt_get_hash(hash);
    GetPlayerName(playerid, name, sizeof(name));

    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO accounts (username, password_hash) VALUES ('%e', '%e')", name, hash);
    mysql_tquery(g_SQL, query, "Auth_OnAccountCreated", "dd", playerid, sessionid);
    return 1;
}

public Auth_OnAccountCreated(playerid, sessionid)
{
    if (!Auth_IsSessionValid(playerid, sessionid)) return 1;
    if (cache_insert_id() <= 0)
    {
        SendClientMessage(playerid, COLOR_RED, "Не удалось создать аккаунт. Возможно, такой ник уже зарегистрирован.");
        Kick(playerid);
        return 1;
    }
    gPlayerAccountId[playerid] = cache_insert_id();
    SendClientMessage(playerid, COLOR_GREEN, "Аккаунт создан. Загружаем персонажа...");
    Auth_LoadCharacter(playerid);
    return 1;
}

public Auth_OnPasswordChecked(playerid, sessionid)
{
    if (!Auth_IsSessionValid(playerid, sessionid)) return 1;
    if (!bcrypt_is_equal())
    {
        SendClientMessage(playerid, COLOR_RED, "Неверный пароль.");
        ShowPlayerDialog(playerid, DIALOG_LOGIN, DIALOG_STYLE_PASSWORD,
            "{D71920}Legacy RP | Авторизация", "Неверный пароль. Попробуйте ещё раз:",
            "Войти", "Выход");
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
        "SELECT id, level, money, skin, deaths, x, y, z, angle FROM characters WHERE account_id=%d LIMIT 1",
        gPlayerAccountId[playerid]);
    mysql_tquery(g_SQL, query, "Auth_OnCharacterLoaded", "dd", playerid, gPlayerSession[playerid]);
    return 1;
}

public Auth_OnCharacterLoaded(playerid, sessionid)
{
    if (!Auth_IsSessionValid(playerid, sessionid)) return 1;

    if (cache_num_rows() == 0)
    {
        new query[256];
        mysql_format(g_SQL, query, sizeof(query),
            "INSERT INTO characters (account_id, level, money, skin, x, y, z, angle) VALUES (%d, 1, %d, %d, %f, %f, %f, %f)",
            gPlayerAccountId[playerid], LEGACY_START_MONEY, LEGACY_START_SKIN,
            LEGACY_SPAWN_X, LEGACY_SPAWN_Y, LEGACY_SPAWN_Z, LEGACY_SPAWN_A);
        mysql_tquery(g_SQL, query, "Auth_OnCharacterCreated", "dd", playerid, sessionid);
        return 1;
    }

    cache_get_value_name_int(0, "id", gPlayerCharacterId[playerid]);
    cache_get_value_name_int(0, "level", gPlayerLevel[playerid]);
    new money, skin, deaths;
    cache_get_value_name_int(0, "money", money);
    cache_get_value_name_int(0, "skin", skin);
    cache_get_value_name_int(0, "deaths", deaths);
    gPlayerDeaths[playerid] = deaths;

    new Float:x, Float:y, Float:z, Float:a;
    cache_get_value_name_float(0, "x", x);
    cache_get_value_name_float(0, "y", y);
    cache_get_value_name_float(0, "z", z);
    cache_get_value_name_float(0, "angle", a);
    Auth_FinishLogin(playerid, money, skin, x, y, z, a);
    return 1;
}

public Auth_OnCharacterCreated(playerid, sessionid)
{
    if (!Auth_IsSessionValid(playerid, sessionid)) return 1;
    gPlayerCharacterId[playerid] = cache_insert_id();
    Auth_FinishLogin(playerid, LEGACY_START_MONEY, LEGACY_START_SKIN,
        LEGACY_SPAWN_X, LEGACY_SPAWN_Y, LEGACY_SPAWN_Z, LEGACY_SPAWN_A);
    return 1;
}

stock Auth_FinishLogin(playerid, money, skin, Float:x, Float:y, Float:z, Float:a)
{
    gPlayerLoggedIn[playerid] = 1;
    ResetPlayerMoney(playerid);
    GivePlayerMoney(playerid, money);
    SetSpawnInfo(playerid, NO_TEAM, skin, x, y, z, a, 0, 0, 0, 0, 0, 0);
    TogglePlayerSpectating(playerid, false);
    SpawnPlayer(playerid);
    UpdatePlayerHud(playerid);
    SendClientMessage(playerid, COLOR_GREEN, "Авторизация успешна. Приятной игры на Legacy RP!");
    return 1;
}
