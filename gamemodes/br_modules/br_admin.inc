#if defined _BLINK_BR_ADMIN_INC
    #endinput
#endif
#define _BLINK_BR_ADMIN_INC

/* Administrator workflow and audit trail. The UI never grants permissions;
 * every action is authorized again by the server before execution. */
#define BR_ADMIN_DIALOG_INPUT   (5100)
#define BR_ADMIN_DIALOG_REPORTS (5110)

new gBRAdminPending[MAX_PLAYERS];

stock BR_AdminLog(playerid, targetid, const action[], const details[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new query[512];
    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO `br_admin_log` (`actor_account_id`,`target_account_id`,`action`,`details`,`created_at`) VALUES (%d,%d,'%e','%e',CURRENT_TIMESTAMP)",
        gAccountID[playerid], (targetid >= 0 && targetid < MAX_PLAYERS && IsValidLoggedPlayer(targetid)) ? gAccountID[targetid] : 0,
        action, details);
    mysql_tquery(g_SQL, query);
    return 1;
}

stock BR_AdminRequire(playerid, minlevel)
{
    if (!IsValidLoggedPlayer(playerid) || gAdmin[playerid] < minlevel)
    {
        SendClientMessage(playerid, COLOR_RED, "Недостаточно прав администратора.");
        return 0;
    }
    return 1;
}

stock BR_AdminShowReports(playerid)
{
    if (!BR_AdminRequire(playerid, 1)) return 0;
    if (gTotalReports <= 0)
        return ShowPlayerDialog(playerid, BR_ADMIN_DIALOG_REPORTS, DIALOG_STYLE_MSGBOX,
            "BLINK ADMIN  /  РЕПОРТЫ", "Очередь жалоб пуста.", "Закрыть", ""), 1;
    new body[1024], line[160], name[MAX_PLAYER_NAME];
    body[0] = EOS;
    for (new i = 0; i < gTotalReports; i++)
    {
        new targetid = gReportSender[i];
        if (targetid >= 0 && targetid < MAX_PLAYERS && IsPlayerConnected(targetid))
            GetPlayerName(targetid, name, sizeof(name));
        else format(name, sizeof(name), "OFFLINE");
        format(line, sizeof(line), "#%d  %s (%d): %s\n", i + 1, name, targetid, gReportMessage[i]);
        if (strlen(body) + strlen(line) < sizeof(body)) strcat(body, line, sizeof(body));
    }
    ShowPlayerDialog(playerid, BR_ADMIN_DIALOG_REPORTS, DIALOG_STYLE_MSGBOX,
        "BLINK ADMIN  /  ОЧЕРЕДЬ ЖАЛОБ", body, "Закрыть", "");
    return 1;
}

stock BR_AdminAskTarget(playerid, action)
{
    if (!BR_AdminRequire(playerid, 1)) return 0;
    gBRAdminPending[playerid] = action;
    new title[64], prompt[192];
    switch (action)
    {
        case 2: { format(title, sizeof(title), "TELEPORT"); format(prompt, sizeof(prompt), "Введите ID игрока, к которому нужно переместиться:"); }
        case 3: { format(title, sizeof(title), "GET PLAYER"); format(prompt, sizeof(prompt), "Введите ID игрока, которого нужно переместить к вам:"); }
        case 4: { format(title, sizeof(title), "KICK"); format(prompt, sizeof(prompt), "Введите ID игрока для кика:"); }
        case 5: { format(title, sizeof(title), "MUTE"); format(prompt, sizeof(prompt), "Введите ID игрока для мута на 10 минут:"); }
        case 6: { format(title, sizeof(title), "BAN"); format(prompt, sizeof(prompt), "Введите ID игрока для блокировки на 7 дней:"); }
        case 7: { format(title, sizeof(title), "SPAWN VEHICLE"); format(prompt, sizeof(prompt), "Введите модель транспорта GTA/CRMP (400-611):"); }
        default: return 0;
    }
    ShowPlayerDialog(playerid, BR_ADMIN_DIALOG_INPUT, DIALOG_STYLE_INPUT, title, prompt, "Выполнить", "Назад");
    return 1;
}

stock BR_AdminPerform(playerid, action, value)
{
    if (!BR_AdminRequire(playerid, 1)) return 0;
    if (action == 7)
    {
        if (value < 400 || value > 611) return BR_UINotify(playerid, "Модель должна быть в диапазоне 400-611.", BR_UI_COLOR_RED);
        new Float:x, Float:y, Float:z, Float:a;
        GetPlayerPos(playerid, x, y, z);
        GetPlayerFacingAngle(playerid, a);
        new vehicleid = CreateVehicle(value, x + 2.0 * floatsin(-a, degrees), y + 2.0 * floatcos(-a, degrees), z + 0.5, a, 1, 1, -1);
        if (vehicleid == INVALID_VEHICLE_ID) return BR_UINotify(playerid, "Не удалось создать транспорт.", BR_UI_COLOR_RED);
        LinkVehicleToInterior(vehicleid, GetPlayerInterior(playerid));
        SetVehicleVirtualWorld(vehicleid, GetPlayerVirtualWorld(playerid));
        GenerateAdminVehiclePlate(vehicleid);
        gLastAdminVehicle[playerid] = vehicleid;
        new details[64]; format(details, sizeof(details), "Spawned model %d, vehicle %d", value, vehicleid);
        BR_AdminLog(playerid, INVALID_PLAYER_ID, "vehicle_spawn", details);
        return BR_UINotify(playerid, "Административный транспорт создан.", BR_UI_COLOR_GREEN);
    }

    new targetid = value;
    if (targetid < 0 || targetid >= MAX_PLAYERS || !IsValidLoggedPlayer(targetid))
        return BR_UINotify(playerid, "Игрок не найден.", BR_UI_COLOR_RED);
    if (targetid == playerid)
        return BR_UINotify(playerid, "Нельзя применить это действие к себе.", BR_UI_COLOR_RED);
    new actorName[MAX_PLAYER_NAME], targetName[MAX_PLAYER_NAME], message[160], details[96];
    GetPlayerName(playerid, actorName, sizeof(actorName));
    GetPlayerName(targetid, targetName, sizeof(targetName));

    switch (action)
    {
        case 2:
        {
            new Float:x, Float:y, Float:z;
            GetPlayerPos(targetid, x, y, z);
            SetPlayerInterior(playerid, GetPlayerInterior(targetid));
            SetPlayerVirtualWorld(playerid, GetPlayerVirtualWorld(targetid));
            SetPlayerPos(playerid, x + 1.0, y, z);
            format(details, sizeof(details), "goto playerid=%d", targetid);
            BR_AdminLog(playerid, targetid, "goto", details);
            return BR_UINotify(playerid, "Вы переместились к игроку.", BR_UI_COLOR_GREEN);
        }
        case 3:
        {
            new Float:x, Float:y, Float:z;
            GetPlayerPos(playerid, x, y, z);
            SetPlayerInterior(targetid, GetPlayerInterior(playerid));
            SetPlayerVirtualWorld(targetid, GetPlayerVirtualWorld(playerid));
            SetPlayerPos(targetid, x + 1.0, y, z);
            format(details, sizeof(details), "gethere playerid=%d", targetid);
            BR_AdminLog(playerid, targetid, "gethere", details);
            return BR_UINotify(playerid, "Игрок перемещён к вам.", BR_UI_COLOR_GREEN);
        }
        case 4:
        {
            format(details, sizeof(details), "kick by %s", actorName);
            BR_AdminLog(playerid, targetid, "kick", details);
            format(message, sizeof(message), "Администратор %s исключил вас с сервера.", actorName);
            SendClientMessage(targetid, COLOR_RED, message);
            SetTimerEx("DelayedKick", 500, false, "i", targetid);
            return BR_UINotify(playerid, "Игрок будет отключён.", BR_UI_COLOR_GREEN);
        }
        case 5:
        {
            gMutedUntil[targetid] = gettime() + 600;
            new query[160];
            mysql_format(g_SQL, query, sizeof(query), "UPDATE `accounts` SET `muted_until`=%d WHERE `id`=%d", gMutedUntil[targetid], gAccountID[targetid]);
            mysql_tquery(g_SQL, query);
            format(details, sizeof(details), "mute 600 seconds by %s", actorName);
            BR_AdminLog(playerid, targetid, "mute", details);
            return BR_UINotify(targetid, "Администратор выдал вам мут на 10 минут.", BR_UI_COLOR_RED), BR_UINotify(playerid, "Мут выдан на 10 минут.", BR_UI_COLOR_GREEN), 1;
        }
        case 6:
        {
            gBannedUntil[targetid] = gettime() + 604800;
            new query[256];
            mysql_format(g_SQL, query, sizeof(query), "UPDATE `accounts` SET `banned_until`=%d,`ban_reason`='Admin panel ban' WHERE `id`=%d", gBannedUntil[targetid], gAccountID[targetid]);
            mysql_tquery(g_SQL, query);
            format(details, sizeof(details), "ban 7 days by %s", actorName);
            BR_AdminLog(playerid, targetid, "ban", details);
            SendClientMessage(targetid, COLOR_RED, "Вы заблокированы на 7 дней.");
            SetTimerEx("DelayedKick", 500, false, "i", targetid);
            return BR_UINotify(playerid, "Игрок заблокирован на 7 дней.", BR_UI_COLOR_GREEN);
        }
    }
    return 0;
}

stock BR_AdminUIAction(playerid, action)
{
    if (!BR_AdminRequire(playerid, 1)) return 0;
    switch (action)
    {
        case 1: return BR_AdminShowReports(playerid);
        case 2, 3, 4, 5, 6, 7: return BR_AdminAskTarget(playerid, action);
    }
    return 0;
}

stock BR_AdminDialogResponse(playerid, dialogid, response, inputtext[])
{
    if (dialogid == BR_ADMIN_DIALOG_REPORTS) return 1;
    if (dialogid != BR_ADMIN_DIALOG_INPUT) return 0;
    if (!IsValidLoggedPlayer(playerid)) return 1;
    if (!response)
    {
        gBRAdminPending[playerid] = 0;
        BR_UIOpenAdmin(playerid);
        return 1;
    }
    new value = strval(inputtext);
    if (strlen(inputtext) < 1)
    {
        BR_UINotify(playerid, "Введите числовое значение.", BR_UI_COLOR_RED);
        return BR_AdminAskTarget(playerid, gBRAdminPending[playerid]), 1;
    }
    new action = gBRAdminPending[playerid];
    gBRAdminPending[playerid] = 0;
    BR_AdminPerform(playerid, action, value);
    return 1;
}

stock BR_AdminCommand(playerid, const cmd[], const args[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (!strcmp(cmd, "/adminduty", true))
    {
        if (gAdmin[playerid] < 1) return SendClientMessage(playerid, COLOR_RED, "Вы не администратор."), 1;
        new message[96], name[MAX_PLAYER_NAME];
        GetPlayerName(playerid, name, sizeof(name));
        if (gBRAdminPending[playerid] == -1)
        {
            gBRAdminPending[playerid] = 0;
            format(message, sizeof(message), "Администратор %s покинул режим дежурства.", name);
        }
        else
        {
            gBRAdminPending[playerid] = -1;
            format(message, sizeof(message), "Администратор %s заступил на дежурство.", name);
        }
        SendClientMessageToAll(COLOR_ORANGE, message);
        return 1;
    }
    if (!strcmp(cmd, "/ann", true) || !strcmp(cmd, "/announce", true))
    {
        if (gAdmin[playerid] < 5) return SendClientMessage(playerid, COLOR_RED, "Требуется 5-й уровень администратора."), 1;
        if (!strlen(args)) return SendClientMessage(playerid, COLOR_ORANGE, "Использование: /ann [текст]"), 1;
        new name[MAX_PLAYER_NAME], message[192];
        GetPlayerName(playerid, name, sizeof(name));
        format(message, sizeof(message), "{E32645}[BLINK NEWS] {FFFFFF}%s: %s", name, args);
        SendClientMessageToAll(COLOR_WHITE, message);
        BR_AdminLog(playerid, INVALID_PLAYER_ID, "announce", args);
        return 1;
    }
    if (!strcmp(cmd, "/adminlog", true))
    {
        if (gAdmin[playerid] < 10) return SendClientMessage(playerid, COLOR_RED, "Требуется 10-й уровень администратора."), 1;
        new query[256];
        mysql_format(g_SQL, query, sizeof(query), "SELECT `action`,`details`,DATE_FORMAT(`created_at`,'%%d.%%m %%H:%%i') AS `stamp` FROM `br_admin_log` ORDER BY `id` DESC LIMIT 10");
        mysql_tquery(g_SQL, query, "BR_OnAdminLogLoaded", "ii", playerid, gSessionToken[playerid]);
        return 1;
    }
    return 0;
}

forward BR_OnAdminLogLoaded(playerid, sessionToken);
public BR_OnAdminLogLoaded(playerid, sessionToken)
{
    if (!IsValidLoggedPlayer(playerid) || gSessionToken[playerid] != sessionToken) return 1;
    new rows, body[1024], action[32], details[96], stamp[32], line[160];
    cache_get_row_count(rows);
    body[0] = EOS;
    for (new row = 0; row < rows; row++)
    {
        cache_get_value_name(row, "action", action, sizeof(action));
        cache_get_value_name(row, "details", details, sizeof(details));
        cache_get_value_name(row, "stamp", stamp, sizeof(stamp));
        format(line, sizeof(line), "[%s] %s: %s\n", stamp, action, details);
        if (strlen(body) + strlen(line) < sizeof(body)) strcat(body, line, sizeof(body));
    }
    ShowPlayerDialog(playerid, BR_ADMIN_DIALOG_REPORTS + 1, DIALOG_STYLE_MSGBOX, "ADMIN AUDIT LOG", body, "Закрыть", "");
    return 1;
}

stock BR_AdminInitPlayer(playerid)
{
    gBRAdminPending[playerid] = 0;
    return 1;
}
