#if defined _BLINK_BR_CHARACTER_INC
    #endinput
#endif
#define _BLINK_BR_CHARACTER_INC

/* Character profile and document registry. */
#define BR_CHARACTER_DIALOG_AGE       (5900)
#define BR_CHARACTER_DIALOG_GENDER    (5901)
#define BR_CHARACTER_DIALOG_HOME      (5902)
#define BR_CHARACTER_MIN_AGE          (16)
#define BR_CHARACTER_MAX_AGE          (90)
#define BR_CHARACTER_EDIT_COST        (2500)

new gBRCharacterAge[MAX_PLAYERS];
new gBRCharacterGender[MAX_PLAYERS];
new gBRCharacterProfileReady[MAX_PLAYERS];
new gBRCharacterHome[MAX_PLAYERS][48];
new gBRCharacterPendingEdit[MAX_PLAYERS];
new gBRCharacterIssuedDay[MAX_PLAYERS];

forward BR_OnCharacterLoaded(playerid, sessionToken);

stock BR_CharacterReset(playerid)
{
    gBRCharacterAge[playerid] = 18;
    gBRCharacterGender[playerid] = 0;
    gBRCharacterProfileReady[playerid] = false;
    gBRCharacterHome[playerid][0] = EOS;
    gBRCharacterPendingEdit[playerid] = 0;
    gBRCharacterIssuedDay[playerid] = gettime() / 86400;
    return 1;
}

stock BR_CharacterLoad(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new query[192];
    mysql_format(g_SQL, query, sizeof(query),
        "SELECT `age`,`gender`,`hometown` FROM `accounts` WHERE `id`=%d LIMIT 1", gAccountID[playerid]);
    mysql_tquery(g_SQL, query, "BR_OnCharacterLoaded", "ii", playerid, gSessionToken[playerid]);
    return 1;
}

public BR_OnCharacterLoaded(playerid, sessionToken)
{
    if (!IsValidLoggedPlayer(playerid) || gSessionToken[playerid] != sessionToken) return 1;
    new rows;
    cache_get_row_count(rows);
    if (rows > 0)
    {
        cache_get_value_name_int(0, "age", gBRCharacterAge[playerid]);
        cache_get_value_name_int(0, "gender", gBRCharacterGender[playerid]);
        cache_get_value_name(0, "hometown", gBRCharacterHome[playerid], sizeof(gBRCharacterHome[]));
    }
    if (gBRCharacterAge[playerid] < BR_CHARACTER_MIN_AGE || gBRCharacterAge[playerid] > BR_CHARACTER_MAX_AGE)
        gBRCharacterAge[playerid] = 18;
    if (gBRCharacterGender[playerid] < 0 || gBRCharacterGender[playerid] > 2) gBRCharacterGender[playerid] = 0;
    if (!strlen(gBRCharacterHome[playerid])) format(gBRCharacterHome[playerid], sizeof(gBRCharacterHome[]), "Не указано");
    gBRCharacterProfileReady[playerid] = true;
    BR_UIRefreshIdentity(playerid);
    return 1;
}

stock BR_CharacterPersist(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new query[320];
    mysql_format(g_SQL, query, sizeof(query),
        "UPDATE `accounts` SET `age`=%d,`gender`=%d,`hometown`='%e' WHERE `id`=%d",
        gBRCharacterAge[playerid], gBRCharacterGender[playerid], gBRCharacterHome[playerid], gAccountID[playerid]);
    mysql_tquery(g_SQL, query);
    return 1;
}

stock BR_CharacterGenderName(gender, output[], outputSize)
{
    switch (gender)
    {
        case 1: format(output, outputSize, "Мужской");
        case 2: format(output, outputSize, "Женский");
        default: format(output, outputSize, "Не указан");
    }
    return 1;
}

stock BR_CharacterShowDocument(playerid, targetid)
{
    if (!IsValidLoggedPlayer(playerid) || !IsValidLoggedPlayer(targetid) || playerid == targetid) return 0;
    if (GetPlayerInterior(playerid) != GetPlayerInterior(targetid) ||
        GetPlayerVirtualWorld(playerid) != GetPlayerVirtualWorld(targetid))
        return BR_UINotify(playerid, "Игрок находится в другом мире или интерьере.", BR_UI_COLOR_RED);
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    if (GetPlayerDistanceFromPoint(targetid, x, y, z) > 4.0)
        return BR_UINotify(playerid, "Игрок слишком далеко.", BR_UI_COLOR_RED);
    new owner[MAX_PLAYER_NAME], genderName[24], body[512], title[96];
    GetPlayerName(playerid, owner, sizeof(owner));
    BR_CharacterGenderName(gBRCharacterGender[playerid], genderName, sizeof(genderName));
    format(title, sizeof(title), "ГОСУДАРСТВЕННЫЙ ДОКУМЕНТ  /  ID %d", gAccountID[playerid]);
    format(body, sizeof(body),
        "ФИО: %s\nВозраст: %d\nПол: %s\nМесто регистрации: %s\nУровень: %d\nФракция: %d / ранг %d\nВодительское удостоверение: %s\nЛицензия на оружие: %s\n\nДокумент выдан системой Blink Russia.",
        owner, gBRCharacterAge[playerid], genderName, gBRCharacterHome[playerid], gLevel[playerid],
        gFaction[playerid], gFactionRank[playerid], gCarLicense[playerid] ? "Есть" : "Нет",
        gWeaponLicense[playerid] ? "Есть" : "Нет");
    ShowPlayerDialog(targetid, 5903, DIALOG_STYLE_MSGBOX, title, body, "Закрыть", "");
    BR_UINotify(playerid, "Вы предъявили документ.", BR_UI_COLOR_GREEN);
    return 1;
}

stock BR_CharacterShowSelf(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new genderName[24], title[96], body[512];
    BR_CharacterGenderName(gBRCharacterGender[playerid], genderName, sizeof(genderName));
    format(title, sizeof(title), "BLINK ID  /  ЛИЧНЫЙ ДОКУМЕНТ #%d", gAccountID[playerid]);
    format(body, sizeof(body),
        "Возраст: %d\nПол: %s\nРегистрация: %s\nУровень: %d\nОпыт: %d / 100\nНаличные: $%d\nБанк: $%d\nДонат: %d\nФракция: %d / ранг %d\nПрофессия: %d\n\nКоманды: /showid [id], /license, /character",
        gBRCharacterAge[playerid], genderName, gBRCharacterHome[playerid], gLevel[playerid], gExperience[playerid],
        GetPlayerMoney(playerid), gBank[playerid], gDonate[playerid], gFaction[playerid], gFactionRank[playerid], gJob[playerid]);
    ShowPlayerDialog(playerid, 5903, DIALOG_STYLE_MSGBOX, title, body, "Закрыть", "");
    BR_UIRefreshIdentity(playerid);
    return 1;
}

stock BR_CharacterEditAge(playerid, age)
{
    if (!IsValidLoggedPlayer(playerid) || age < BR_CHARACTER_MIN_AGE || age > BR_CHARACTER_MAX_AGE)
        return BR_UINotify(playerid, "Возраст должен быть от 16 до 90 лет.", BR_UI_COLOR_RED);
    if (gBRCharacterAge[playerid] != 18 && GetPlayerMoney(playerid) < BR_CHARACTER_EDIT_COST)
        return BR_UINotify(playerid, "Изменение данных стоит $2 500.", BR_UI_COLOR_RED);
    if (gBRCharacterAge[playerid] != 18) RemovePlayerCash(playerid, BR_CHARACTER_EDIT_COST);
    gBRCharacterAge[playerid] = age;
    BR_CharacterPersist(playerid);
    BR_UIRefreshIdentity(playerid);
    return BR_UINotify(playerid, "Возраст персонажа обновлён.", BR_UI_COLOR_GREEN);
}

stock BR_CharacterEditGender(playerid, gender)
{
    if (!IsValidLoggedPlayer(playerid) || gender < 1 || gender > 2) return 0;
    if (gBRCharacterGender[playerid] != 0 && GetPlayerMoney(playerid) < BR_CHARACTER_EDIT_COST)
        return BR_UINotify(playerid, "Изменение данных стоит $2 500.", BR_UI_COLOR_RED);
    if (gBRCharacterGender[playerid] != 0) RemovePlayerCash(playerid, BR_CHARACTER_EDIT_COST);
    gBRCharacterGender[playerid] = gender;
    BR_CharacterPersist(playerid);
    BR_UIRefreshIdentity(playerid);
    return BR_UINotify(playerid, "Пол персонажа обновлён.", BR_UI_COLOR_GREEN);
}

stock BR_CharacterSetHome(playerid, const home[])
{
    if (!IsValidLoggedPlayer(playerid) || !strlen(home) || strlen(home) >= sizeof(gBRCharacterHome[])) return 0;
    if (strfind(home, "'", true) != -1) return BR_UINotify(playerid, "Недопустимый символ в названии.", BR_UI_COLOR_RED);
    format(gBRCharacterHome[playerid], sizeof(gBRCharacterHome[]), "%s", home);
    BR_CharacterPersist(playerid);
    BR_UIRefreshIdentity(playerid);
    return BR_UINotify(playerid, "Место регистрации обновлено.", BR_UI_COLOR_GREEN);
}

stock BR_CharacterCommand(playerid, const cmd[], const args[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (!strcmp(cmd, "/character", true) || !strcmp(cmd, "/myid", true) || !strcmp(cmd, "/passport", true))
        return BR_CharacterShowSelf(playerid);
    if (!strcmp(cmd, "/showid", true))
    {
        new index, idToken[16]; index = 0; GetToken(args, index, idToken, sizeof(idToken));
        if (!strlen(idToken)) return SendClientMessage(playerid, COLOR_ORANGE, "Использование: /showid [id игрока рядом]."), 1;
        new targetid = strval(idToken);
        if (targetid < 0 || targetid >= MAX_PLAYERS) return 1;
        return BR_CharacterShowDocument(playerid, targetid);
    }
    if (!strcmp(cmd, "/license", true) || !strcmp(cmd, "/licenses", true))
    {
        new message[128];
        format(message, sizeof(message), "Водительские права: %s | Лицензия на оружие: %s",
            gCarLicense[playerid] ? "есть" : "нет", gWeaponLicense[playerid] ? "есть" : "нет");
        return BR_UINotify(playerid, message, BR_UI_COLOR_TEXT), 1;
    }
    if (!strcmp(cmd, "/setage", true))
    {
        new index, value[16]; index = 0; GetToken(args, index, value, sizeof(value));
        if (!strlen(value)) return SendClientMessage(playerid, COLOR_ORANGE, "Использование: /setage [16-90]."), 1;
        return BR_CharacterEditAge(playerid, strval(value));
    }
    if (!strcmp(cmd, "/setgender", true))
    {
        new index, value[16]; index = 0; GetToken(args, index, value, sizeof(value));
        if (!strlen(value)) return SendClientMessage(playerid, COLOR_ORANGE, "Использование: /setgender [1 - мужской, 2 - женский]."), 1;
        return BR_CharacterEditGender(playerid, strval(value));
    }
    if (!strcmp(cmd, "/hometown", true))
    {
        new home[48]; GetRemaining(args, 0, home, sizeof(home));
        if (!strlen(home)) return SendClientMessage(playerid, COLOR_ORANGE, "Использование: /hometown [город регистрации]."), 1;
        return BR_CharacterSetHome(playerid, home);
    }
    return 0;
}

stock BR_CharacterOnConnect(playerid) { return BR_CharacterReset(playerid); }
stock BR_CharacterOnLogin(playerid) { return BR_CharacterLoad(playerid); }
