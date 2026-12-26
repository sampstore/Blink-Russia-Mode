#if defined _BLINK_BR_FACTION_INC
    #endinput
#endif
#define _BLINK_BR_FACTION_INC

/* Organizations: duty state, invitations, rank management, roster and payroll. */
#define BR_FACTION_POLICE      (1)
#define BR_FACTION_MEDICAL     (2)
#define BR_FACTION_GOVERNMENT  (3)
#define BR_FACTION_ROADS       (4)
#define BR_FACTION_NEWS        (5)
#define BR_FACTION_MAX_RANK    (10)
#define BR_FACTION_PAY_PERIOD  (900)
#define BR_DLG_FACTION_INPUT   (4900)

new bool:gBRFactionDuty[MAX_PLAYERS];
new gBRFactionInvite[MAX_PLAYERS];
new gBRFactionLastPay[MAX_PLAYERS];
new gBRFactionInviteFrom[MAX_PLAYERS];

stock BR_FactionGetSalary(factionid, rank)
{
    if (rank < 1) return 0;
    switch (factionid)
    {
        case BR_FACTION_POLICE: return 350 + rank * 125;
        case BR_FACTION_MEDICAL: return 300 + rank * 115;
        case BR_FACTION_GOVERNMENT: return 400 + rank * 150;
        case BR_FACTION_ROADS: return 275 + rank * 110;
        case BR_FACTION_NEWS: return 250 + rank * 100;
    }
    return 0;
}

stock BR_FactionSave(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new query[192];
    mysql_format(g_SQL, query, sizeof(query),
        "UPDATE `accounts` SET `faction_id`=%d,`faction_rank`=%d WHERE `id`=%d",
        gFaction[playerid], gFactionRank[playerid], gAccountID[playerid]);
    mysql_tquery(g_SQL, query);
    SaveCharacter(playerid);
    BR_UIRefreshHUD(playerid);
    BR_UIRefreshIdentity(playerid);
    return 1;
}

stock BR_FactionSet(playerid, targetid, factionid, rank)
{
    if (!IsValidLoggedPlayer(playerid) || gAdmin[playerid] < 10)
        return SendClientMessage(playerid, COLOR_RED, "Требуется 10-й уровень администратора."), 0;
    if (!IsValidLoggedPlayer(targetid) || factionid < 0 || factionid > 5 || rank < 0 || rank > BR_FACTION_MAX_RANK)
        return SendClientMessage(playerid, COLOR_RED, "Некорректные параметры фракции."), 0;
    gFaction[targetid] = factionid;
    gFactionRank[targetid] = rank;
    gBRFactionDuty[targetid] = false;
    BR_FactionSave(targetid);
    new factionName[32], message[128];
    BR_GetFactionName(factionid, factionName, sizeof(factionName));
    format(message, sizeof(message), "Ваш статус организации изменён: %s, ранг %d.", factionName, rank);
    BR_UINotify(targetid, message, BR_UI_COLOR_GOLD);
    format(message, sizeof(message), "Игрок %d: фракция %d, ранг %d.", targetid, factionid, rank);
    SendClientMessage(playerid, COLOR_GREEN, message);
    return 1;
}

stock BR_FactionToggleDuty(playerid)
{
    if (!IsValidLoggedPlayer(playerid) || gFaction[playerid] <= 0)
        return BR_UINotify(playerid, "Вы не состоите в организации.", BR_UI_COLOR_RED);
    gBRFactionDuty[playerid] = !gBRFactionDuty[playerid];
    if (gBRFactionDuty[playerid])
    {
        SetPlayerColor(playerid, (gFaction[playerid] == BR_FACTION_POLICE) ? 0x6699FFFF : COLOR_WHITE);
        BR_UINotify(playerid, "Вы заступили на службу.", BR_UI_COLOR_GREEN);
    }
    else
    {
        SetPlayerColor(playerid, COLOR_WHITE);
        BR_UINotify(playerid, "Вы закончили смену.", BR_UI_COLOR_GOLD);
    }
    return 1;
}

stock BR_FactionChat(playerid, const messageText[])
{
    if (!IsValidLoggedPlayer(playerid) || gFaction[playerid] <= 0)
        return BR_UINotify(playerid, "Фракционный чат недоступен.", BR_UI_COLOR_RED);
    if (!strlen(messageText)) return 0;
    new name[MAX_PLAYER_NAME], factionName[32], message[192];
    GetPlayerName(playerid, name, sizeof(name));
    BR_GetFactionName(gFaction[playerid], factionName, sizeof(factionName));
    format(message, sizeof(message), "{66CCFF}[F] %s | %s (%d): %s", factionName, name, gFactionRank[playerid], messageText);
    for (new targetid = 0; targetid < MAX_PLAYERS; targetid++)
    {
        if (!IsValidLoggedPlayer(targetid) || gFaction[targetid] != gFaction[playerid]) continue;
        SendClientMessage(targetid, COLOR_WHITE, message);
    }
    return 1;
}

stock BR_FactionInvite(playerid, targetid)
{
    if (!IsValidLoggedPlayer(playerid) || !IsValidLoggedPlayer(targetid) || playerid == targetid)
        return 0;
    if (gFaction[playerid] <= 0 || gFactionRank[playerid] < 4)
        return BR_UINotify(playerid, "Приглашать игроков может сотрудник 4-го ранга и выше.", BR_UI_COLOR_RED);
    if (gFaction[targetid] != 0)
        return BR_UINotify(playerid, "Игрок уже состоит в организации.", BR_UI_COLOR_RED);
    if (GetPlayerVirtualWorld(playerid) != GetPlayerVirtualWorld(targetid) ||
        GetPlayerInterior(playerid) != GetPlayerInterior(targetid))
        return BR_UINotify(playerid, "Игрок находится в другом мире или интерьере.", BR_UI_COLOR_RED);
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    if (GetPlayerDistanceFromPoint(targetid, x, y, z) > 5.0)
        return BR_UINotify(playerid, "Игрок слишком далеко.", BR_UI_COLOR_RED);
    gBRFactionInvite[targetid] = gFaction[playerid];
    gBRFactionInviteFrom[targetid] = playerid;
    new factionName[32], message[128];
    BR_GetFactionName(gFaction[playerid], factionName, sizeof(factionName));
    format(message, sizeof(message), "Вас приглашают в %s. Используйте /facaccept.", factionName);
    BR_UINotify(targetid, message, BR_UI_COLOR_GOLD);
    BR_UINotify(playerid, "Приглашение отправлено.", BR_UI_COLOR_GREEN);
    return 1;
}

stock BR_FactionAccept(playerid)
{
    if (!IsValidLoggedPlayer(playerid) || gBRFactionInvite[playerid] <= 0)
        return BR_UINotify(playerid, "У вас нет действующего приглашения.", BR_UI_COLOR_RED);
    if (gFaction[playerid] != 0)
        return BR_UINotify(playerid, "Вы уже состоите в организации.", BR_UI_COLOR_RED);
    gFaction[playerid] = gBRFactionInvite[playerid];
    gFactionRank[playerid] = 1;
    gBRFactionDuty[playerid] = false;
    new inviter = gBRFactionInviteFrom[playerid];
    gBRFactionInvite[playerid] = 0;
    gBRFactionInviteFrom[playerid] = INVALID_PLAYER_ID;
    BR_FactionSave(playerid);
    BR_UINotify(playerid, "Вы вступили в организацию.", BR_UI_COLOR_GREEN);
    if (IsValidLoggedPlayer(inviter)) BR_UINotify(inviter, "Игрок принял приглашение.", BR_UI_COLOR_GREEN);
    return 1;
}

stock BR_FactionLeave(playerid)
{
    if (!IsValidLoggedPlayer(playerid) || gFaction[playerid] <= 0)
        return BR_UINotify(playerid, "Вы не состоите в организации.", BR_UI_COLOR_RED);
    if (gBRFactionDuty[playerid]) BR_FactionToggleDuty(playerid);
    gFaction[playerid] = 0;
    gFactionRank[playerid] = 0;
    BR_FactionSave(playerid);
    return BR_UINotify(playerid, "Вы покинули организацию.", BR_UI_COLOR_GOLD);
}

stock BR_FactionShowMembers(playerid)
{
    if (!IsValidLoggedPlayer(playerid) || gFaction[playerid] <= 0) return 0;
    new factionName[32], body[1024], line[96], name[MAX_PLAYER_NAME];
    BR_GetFactionName(gFaction[playerid], factionName, sizeof(factionName));
    body[0] = EOS;
    for (new targetid = 0; targetid < MAX_PLAYERS; targetid++)
    {
        if (!IsValidLoggedPlayer(targetid) || gFaction[targetid] != gFaction[playerid]) continue;
        GetPlayerName(targetid, name, sizeof(name));
        format(line, sizeof(line), "%s (%d)  /  RANK %d%s\n", name, targetid, gFactionRank[targetid], gBRFactionDuty[targetid] ? "  [DUTY]" : "");
        if (strlen(body) + strlen(line) < sizeof(body)) strcat(body, line, sizeof(body));
    }
    ShowPlayerDialog(playerid, BR_DLG_FACTION_INPUT + 20, DIALOG_STYLE_MSGBOX, factionName, body, "Закрыть", "");
    return 1;
}

stock BR_FactionUIAction(playerid, action)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    switch (action)
    {
        case 1: ShowPlayerDialog(playerid, BR_DLG_FACTION_INPUT, DIALOG_STYLE_INPUT,
            "ФРАКЦИОННЫЙ ЧАТ", "Введите сообщение:", "Отправить", "Назад");
        case 2: ShowPlayerDialog(playerid, BR_DLG_FACTION_INPUT + 1, DIALOG_STYLE_INPUT,
            "ПРИГЛАШЕНИЕ", "Введите ID игрока рядом с вами:", "Пригласить", "Назад");
        case 3: return BR_FactionShowMembers(playerid);
        case 4: return BR_FactionLeave(playerid);
        case 5: return BR_FactionToggleDuty(playerid);
    }
    return 1;
}

stock BR_FactionSalaryTick()
{
    new now = gettime();
    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
    {
        if (!IsValidLoggedPlayer(playerid) || !gBRFactionDuty[playerid] || gFaction[playerid] <= 0) continue;
        if (gBRFactionLastPay[playerid] == 0) gBRFactionLastPay[playerid] = now;
        if (now - gBRFactionLastPay[playerid] < BR_FACTION_PAY_PERIOD) continue;
        new salary = BR_FactionGetSalary(gFaction[playerid], gFactionRank[playerid]);
        if (salary > 0 && AddPlayerCash(playerid, salary))
        {
            gBRFactionLastPay[playerid] = now;
            SaveCharacter(playerid);
            new message[96];
            format(message, sizeof(message), "Вам начислена зарплата за службу: $%d.", salary);
            BR_UINotify(playerid, message, BR_UI_COLOR_GREEN);
        }
    }
    return 1;
}

stock BR_FactionCommand(playerid, const cmd[], const args[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (!strcmp(cmd, "/onduty", true)) return BR_FactionToggleDuty(playerid);
    if (!strcmp(cmd, "/facaccept", true)) return BR_FactionAccept(playerid);
    if (!strcmp(cmd, "/facleave", true)) return BR_FactionLeave(playerid);
    if (!strcmp(cmd, "/fchat", true)) return BR_FactionChat(playerid, args);
    if (!strcmp(cmd, "/facinvite", true))
    {
        new index, token[16]; index = 0; GetToken(args, index, token, sizeof(token));
        if (!strlen(token)) return SendClientMessage(playerid, COLOR_ORANGE, "Использование: /facinvite [id]"), 1;
        return BR_FactionInvite(playerid, strval(token));
    }
    if (!strcmp(cmd, "/facrank", true))
    {
        new index, targetToken[16], rankToken[16]; index = 0;
        GetToken(args, index, targetToken, sizeof(targetToken));
        GetToken(args, index, rankToken, sizeof(rankToken));
        if (!strlen(targetToken) || !strlen(rankToken))
            return SendClientMessage(playerid, COLOR_ORANGE, "Использование: /facrank [id] [rank 1-10]"), 1;
        new targetid = strval(targetToken), rank = strval(rankToken);
        if (gFaction[playerid] <= 0 || gFactionRank[playerid] < 8 || !IsValidLoggedPlayer(targetid) || gFaction[targetid] != gFaction[playerid] || rank < 1 || rank > BR_FACTION_MAX_RANK)
            return SendClientMessage(playerid, COLOR_RED, "Недостаточно прав или неверные параметры."), 1;
        if (targetid == playerid || rank >= gFactionRank[playerid])
            return SendClientMessage(playerid, COLOR_RED, "Нельзя менять свой ранг или назначать ранг не ниже своего."), 1;
        gFactionRank[targetid] = rank;
        BR_FactionSave(targetid);
        return BR_UINotify(targetid, "Ваш ранг в организации изменён.", BR_UI_COLOR_GOLD), 1;
    }
    if (!strcmp(cmd, "/setfaction", true))
    {
        new index, t[16], f[16], r[16]; index = 0;
        GetToken(args, index, t, sizeof(t)); GetToken(args, index, f, sizeof(f)); GetToken(args, index, r, sizeof(r));
        if (!strlen(t) || !strlen(f) || !strlen(r))
            return SendClientMessage(playerid, COLOR_ORANGE, "Использование: /setfaction [id] [faction 0-5] [rank 0-10]"), 1;
        return BR_FactionSet(playerid, strval(t), strval(f), strval(r));
    }
    return 0;
}

stock BR_FactionDialogResponse(playerid, dialogid, response, inputtext[])
{
    if (dialogid == BR_DLG_FACTION_INPUT + 20) return 1;
    if (dialogid != BR_DLG_FACTION_INPUT && dialogid != BR_DLG_FACTION_INPUT + 1) return 0;
    if (!IsValidLoggedPlayer(playerid) || !response) return 1;
    if (dialogid == BR_DLG_FACTION_INPUT) BR_FactionChat(playerid, inputtext);
    else BR_FactionInvite(playerid, strval(inputtext));
    return 1;
}

stock BR_FactionInitPlayer(playerid)
{
    gBRFactionDuty[playerid] = false;
    gBRFactionInvite[playerid] = 0;
    gBRFactionInviteFrom[playerid] = INVALID_PLAYER_ID;
    gBRFactionLastPay[playerid] = gettime();
    return 1;
}

stock BR_FactionDisconnect(playerid)
{
    gBRFactionDuty[playerid] = false;
    for (new targetid = 0; targetid < MAX_PLAYERS; targetid++)
    {
        if (gBRFactionInviteFrom[targetid] == playerid)
        {
            gBRFactionInviteFrom[targetid] = INVALID_PLAYER_ID;
            gBRFactionInvite[targetid] = 0;
        }
    }
    return 1;
}
