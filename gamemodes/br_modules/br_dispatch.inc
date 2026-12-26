#if defined _BLINK_BR_DISPATCH_INC
    #endinput
#endif
#define _BLINK_BR_DISPATCH_INC

/* -------------------------------------------------------------------------
 * Emergency dispatch center. 112 calls are stored in MySQL with coordinates,
 * interior and world. Police/medical staff accept a call, receive a waypoint,
 * and close it after resolving the incident. All state changes are validated
 * against the assigned staff account on the server.
 * ------------------------------------------------------------------------- */
#define BR_DISPATCH_LIST_COUNT       (8)
#define BR_DISPATCH_TD_COUNT         (22)
#define BR_DISPATCH_REFRESH_MS       (6000)
#define BR_DISPATCH_RADIUS           (6.0)
#define BR_DISPATCH_STATUS_OPEN      (0)
#define BR_DISPATCH_STATUS_ASSIGNED  (1)
#define BR_DISPATCH_STATUS_CLOSED    (2)

#define BR_DISPATCH_BG               (0xEF080D15)
#define BR_DISPATCH_PANEL            (0xF016202C)
#define BR_DISPATCH_PANEL_ALT        (0xF01B2938)
#define BR_DISPATCH_ACCENT           (0xE32645FF)
#define BR_DISPATCH_TEXT             (0xF4F6FAFF)
#define BR_DISPATCH_MUTED            (0x96A3B5FF)
#define BR_DISPATCH_GREEN            (0x4BD59AFF)
#define BR_DISPATCH_GOLD             (0xF2C66DFF)
#define BR_DISPATCH_RED              (0xE85B68FF)

new bool:gBRDispatchOpen[MAX_PLAYERS];
new bool:gBRDispatchReady[MAX_PLAYERS];
new PlayerText:gBRDispatchTD[MAX_PLAYERS][BR_DISPATCH_TD_COUNT];
new PlayerText:gBRDispatchRowTD[MAX_PLAYERS][BR_DISPATCH_LIST_COUNT];
new gBRDispatchCallID[MAX_PLAYERS][BR_DISPATCH_LIST_COUNT];
new gBRDispatchCallerID[MAX_PLAYERS][BR_DISPATCH_LIST_COUNT];
new gBRDispatchStatus[MAX_PLAYERS][BR_DISPATCH_LIST_COUNT];
new gBRDispatchSelected[MAX_PLAYERS];
new gBRDispatchRowCount[MAX_PLAYERS];
new gBRDispatchLastRefresh[MAX_PLAYERS];
new gBRDispatchPendingCall[MAX_PLAYERS];
new Float:gBRDispatchX[MAX_PLAYERS][BR_DISPATCH_LIST_COUNT];
new Float:gBRDispatchY[MAX_PLAYERS][BR_DISPATCH_LIST_COUNT];
new Float:gBRDispatchZ[MAX_PLAYERS][BR_DISPATCH_LIST_COUNT];
new gBRDispatchInterior[MAX_PLAYERS][BR_DISPATCH_LIST_COUNT];
new gBRDispatchWorld[MAX_PLAYERS][BR_DISPATCH_LIST_COUNT];
new gBRDispatchMessage[MAX_PLAYERS][BR_DISPATCH_LIST_COUNT][96];
new gBRDispatchCallerName[MAX_PLAYERS][BR_DISPATCH_LIST_COUNT][MAX_PLAYER_NAME];
new gBRDispatchLastCallTick[MAX_PLAYERS];
new gBRDispatchRouteCall[MAX_PLAYERS];

forward BR_OnDispatchListLoaded(playerid, sessionToken);
forward BR_OnDispatchCreated(playerid, sessionToken);
forward BR_OnDispatchAccepted(playerid, sessionToken, callid, Float:x, Float:y, Float:z, interior, world);
forward BR_OnDispatchClosed(playerid, sessionToken, callid);

stock bool:BR_DispatchCanRespond(playerid)
{
    return (IsValidLoggedPlayer(playerid) && (gFaction[playerid] == 1 || gFaction[playerid] == 2) && gFactionRank[playerid] >= 1);
}

stock BR_DispatchCreateBox(playerid, index, Float:x, Float:y, Float:w, Float:h, color)
{
    gBRDispatchTD[playerid][index] = CreatePlayerTextDraw(playerid, x, y, " ");
    PlayerTextDrawFont(playerid, gBRDispatchTD[playerid][index], 1);
    PlayerTextDrawLetterSize(playerid, gBRDispatchTD[playerid][index], 0.0, 1.0);
    PlayerTextDrawUseBox(playerid, gBRDispatchTD[playerid][index], 1);
    PlayerTextDrawBoxColor(playerid, gBRDispatchTD[playerid][index], color);
    PlayerTextDrawTextSize(playerid, gBRDispatchTD[playerid][index], x + w, y + h);
    PlayerTextDrawSetProportional(playerid, gBRDispatchTD[playerid][index], 1);
    return 1;
}

stock BR_DispatchCreateLabel(playerid, index, Float:x, Float:y, const text[], Float:sx, Float:sy, color)
{
    gBRDispatchTD[playerid][index] = CreatePlayerTextDraw(playerid, x, y, text);
    PlayerTextDrawFont(playerid, gBRDispatchTD[playerid][index], 1);
    PlayerTextDrawLetterSize(playerid, gBRDispatchTD[playerid][index], sx, sy);
    PlayerTextDrawColor(playerid, gBRDispatchTD[playerid][index], color);
    PlayerTextDrawSetOutline(playerid, gBRDispatchTD[playerid][index], 1);
    PlayerTextDrawSetProportional(playerid, gBRDispatchTD[playerid][index], 1);
    return 1;
}

stock BR_DispatchCreateButton(playerid, index, Float:x, Float:y, const text[], Float:right, Float:bottom, color, boxColor)
{
    gBRDispatchTD[playerid][index] = CreatePlayerTextDraw(playerid, x, y, text);
    PlayerTextDrawFont(playerid, gBRDispatchTD[playerid][index], 1);
    PlayerTextDrawLetterSize(playerid, gBRDispatchTD[playerid][index], 0.17, 0.91);
    PlayerTextDrawColor(playerid, gBRDispatchTD[playerid][index], color);
    PlayerTextDrawSetOutline(playerid, gBRDispatchTD[playerid][index], 1);
    PlayerTextDrawSetProportional(playerid, gBRDispatchTD[playerid][index], 1);
    PlayerTextDrawUseBox(playerid, gBRDispatchTD[playerid][index], 1);
    PlayerTextDrawBoxColor(playerid, gBRDispatchTD[playerid][index], boxColor);
    PlayerTextDrawTextSize(playerid, gBRDispatchTD[playerid][index], right, bottom);
    PlayerTextDrawSetSelectable(playerid, gBRDispatchTD[playerid][index], 1);
    return 1;
}

stock BR_DispatchCreateUI(playerid)
{
    if (gBRDispatchReady[playerid]) return 1;
    BR_DispatchCreateBox(playerid, 0, 62.0, 48.0, 516.0, 352.0, BR_DISPATCH_BG);
    BR_DispatchCreateBox(playerid, 1, 62.0, 48.0, 516.0, 4.0, BR_DISPATCH_ACCENT);
    BR_DispatchCreateBox(playerid, 2, 78.0, 91.0, 248.0, 288.0, BR_DISPATCH_PANEL);
    BR_DispatchCreateBox(playerid, 3, 338.0, 91.0, 224.0, 288.0, BR_DISPATCH_PANEL);
    BR_DispatchCreateBox(playerid, 4, 78.0, 125.0, 248.0, 1.0, 0x39495DFF);
    BR_DispatchCreateBox(playerid, 5, 338.0, 125.0, 224.0, 1.0, 0x39495DFF);
    BR_DispatchCreateLabel(playerid, 6, 82.0, 62.0, "BLINK DISPATCH  /  112", 0.28, 1.16, BR_DISPATCH_TEXT);
    BR_DispatchCreateLabel(playerid, 7, 82.0, 102.0, "ACTIVE CALLS", 0.17, 0.76, BR_DISPATCH_MUTED);
    BR_DispatchCreateLabel(playerid, 8, 350.0, 102.0, "CALL DETAILS", 0.17, 0.76, BR_DISPATCH_MUTED);
    BR_DispatchCreateLabel(playerid, 9, 350.0, 138.0, "Select a call from the list.", 0.16, 0.76, BR_DISPATCH_TEXT);
    BR_DispatchCreateLabel(playerid, 10, 350.0, 178.0, "CALLER: —", 0.15, 0.70, BR_DISPATCH_MUTED);
    BR_DispatchCreateLabel(playerid, 11, 350.0, 205.0, "STATUS: —", 0.15, 0.70, BR_DISPATCH_GOLD);
    BR_DispatchCreateLabel(playerid, 12, 350.0, 236.0, "LOCATION: not selected", 0.14, 0.65, BR_DISPATCH_MUTED);
    BR_DispatchCreateLabel(playerid, 13, 350.0, 264.0, "MESSAGE:", 0.15, 0.70, BR_DISPATCH_MUTED);
    BR_DispatchCreateLabel(playerid, 14, 350.0, 282.0, "—", 0.15, 0.72, BR_DISPATCH_TEXT);
    BR_DispatchCreateButton(playerid, 15, 350.0, 319.0, "ACCEPT CALL", 450.0, 346.0, BR_DISPATCH_TEXT, 0x8F182AFF);
    BR_DispatchCreateButton(playerid, 16, 458.0, 319.0, "RESOLVE", 558.0, 346.0, BR_DISPATCH_TEXT, 0x174C3DFF);
    BR_DispatchCreateButton(playerid, 17, 82.0, 355.0, "REFRESH", 182.0, 378.0, BR_DISPATCH_TEXT, BR_DISPATCH_PANEL_ALT);
    BR_DispatchCreateButton(playerid, 18, 194.0, 355.0, "WAYPOINT", 294.0, 378.0, BR_DISPATCH_TEXT, BR_DISPATCH_PANEL_ALT);
    BR_DispatchCreateButton(playerid, 19, 494.0, 62.0, "X", 558.0, 88.0, BR_DISPATCH_TEXT, 0x49232CFF);
    BR_DispatchCreateLabel(playerid, 20, 82.0, 389.0, "ONLY AUTHORIZED POLICE AND MEDICAL PERSONNEL CAN RESPOND.", 0.105, 0.53, BR_DISPATCH_MUTED);
    BR_DispatchCreateLabel(playerid, 21, 350.0, 366.0, "B/R EMERGENCY NETWORK", 0.12, 0.58, BR_DISPATCH_ACCENT);
    gBRDispatchReady[playerid] = true;
    gBRDispatchOpen[playerid] = false;
    gBRDispatchSelected[playerid] = -1;
    return 1;
}

stock BR_DispatchHide(playerid)
{
    if (!gBRDispatchReady[playerid] || !gBRDispatchOpen[playerid]) return 0;
    gBRDispatchOpen[playerid] = false;
    for (new i = 0; i < BR_DISPATCH_TD_COUNT; i++) PlayerTextDrawHide(playerid, gBRDispatchTD[playerid][i]);
    for (new i = 0; i < BR_DISPATCH_LIST_COUNT; i++) PlayerTextDrawHide(playerid, gBRDispatchRowTD[playerid][i]);
    CancelSelectTextDraw(playerid);
    return 1;
}

stock BR_DispatchDestroy(playerid)
{
    if (!gBRDispatchReady[playerid]) return 0;
    if (gBRDispatchOpen[playerid])
    {
        gBRDispatchOpen[playerid] = false;
        CancelSelectTextDraw(playerid);
    }
    for (new i = 0; i < BR_DISPATCH_TD_COUNT; i++) PlayerTextDrawDestroy(playerid, gBRDispatchTD[playerid][i]);
    for (new i = 0; i < BR_DISPATCH_LIST_COUNT; i++)
        if (gBRDispatchRowTD[playerid][i] != PlayerText:INVALID_TEXT_DRAW)
            PlayerTextDrawDestroy(playerid, gBRDispatchRowTD[playerid][i]);
    gBRDispatchReady[playerid] = false;
    return 1;
}

stock BR_DispatchUpdateDetails(playerid, slot)
{
    if (slot < 0 || slot >= gBRDispatchRowCount[playerid]) return 0;
    new line[112], status[32];
    gBRDispatchSelected[playerid] = slot;
    if (gBRDispatchStatus[playerid][slot] == BR_DISPATCH_STATUS_OPEN) format(status, sizeof(status), "OPEN / NOT ASSIGNED");
    else format(status, sizeof(status), "ASSIGNED TO A RESPONDER");
    format(line, sizeof(line), "CALLER: %s (%d)", gBRDispatchCallerName[playerid][slot], gBRDispatchCallerID[playerid][slot]);
    PlayerTextDrawSetString(playerid, gBRDispatchTD[playerid][10], line);
    format(line, sizeof(line), "STATUS: %s", status);
    PlayerTextDrawSetString(playerid, gBRDispatchTD[playerid][11], line);
    format(line, sizeof(line), "X %.1f  Y %.1f  Z %.1f", gBRDispatchX[playerid][slot], gBRDispatchY[playerid][slot], gBRDispatchZ[playerid][slot]);
    PlayerTextDrawSetString(playerid, gBRDispatchTD[playerid][12], line);
    PlayerTextDrawSetString(playerid, gBRDispatchTD[playerid][14], gBRDispatchMessage[playerid][slot]);
    PlayerTextDrawColor(playerid, gBRDispatchTD[playerid][11], gBRDispatchStatus[playerid][slot] == BR_DISPATCH_STATUS_OPEN ? BR_DISPATCH_GOLD : BR_DISPATCH_GREEN);
    return 1;
}

stock BR_DispatchRefresh(playerid)
{
    if (!BR_DispatchCanRespond(playerid)) return 0;
    new query[512];
    mysql_format(g_SQL, query, sizeof(query),
        "SELECT `id`,`account_id`,`player_name`,`message`,`x`,`y`,`z`,`interior`,`virtual_world`,`status`,`assigned_account_id` FROM `br_emergency_calls` WHERE `status` IN (0,1) ORDER BY `id` DESC LIMIT %d",
        BR_DISPATCH_LIST_COUNT);
    mysql_tquery(g_SQL, query, "BR_OnDispatchListLoaded", "ii", playerid, gSessionToken[playerid]);
    gBRDispatchLastRefresh[playerid] = GetTickCount();
    return 1;
}

public BR_OnDispatchListLoaded(playerid, sessionToken)
{
    if (!IsValidLoggedPlayer(playerid) || gSessionToken[playerid] != sessionToken || !gBRDispatchOpen[playerid]) return 1;
    new rows;
    cache_get_row_count(rows);
    gBRDispatchRowCount[playerid] = 0;
    gBRDispatchSelected[playerid] = -1;
    new rowText[48], line[96], id, callerid, status, assigned, interior, world;
    new name[MAX_PLAYER_NAME], body[96];
    for (new row = 0; row < rows && row < BR_DISPATCH_LIST_COUNT; row++)
    {
        new slot = gBRDispatchRowCount[playerid]++;
        cache_get_value_name_int(row, "id", id);
        cache_get_value_name_int(row, "account_id", callerid);
        cache_get_value_name_int(row, "status", status);
        cache_get_value_name_int(row, "assigned_account_id", assigned);
        cache_get_value_name_int(row, "interior", interior);
        cache_get_value_name_int(row, "virtual_world", world);
        cache_get_value_name(row, "player_name", name, sizeof(name));
        cache_get_value_name(row, "message", body, sizeof(body));
        cache_get_value_name_float(row, "x", gBRDispatchX[playerid][slot]);
        cache_get_value_name_float(row, "y", gBRDispatchY[playerid][slot]);
        cache_get_value_name_float(row, "z", gBRDispatchZ[playerid][slot]);
        gBRDispatchCallID[playerid][slot] = id;
        gBRDispatchCallerID[playerid][slot] = callerid;
        gBRDispatchStatus[playerid][slot] = status;
        gBRDispatchInterior[playerid][slot] = interior;
        gBRDispatchWorld[playerid][slot] = world;
        format(gBRDispatchCallerName[playerid][slot], MAX_PLAYER_NAME, "%s", name);
        format(gBRDispatchMessage[playerid][slot], 96, "%s", body);
        if (status == BR_DISPATCH_STATUS_OPEN) format(rowText, sizeof(rowText), "#%d  NEW CALL", id);
        else format(rowText, sizeof(rowText), "#%d  ASSIGNED", id);
        format(line, sizeof(line), "%s", rowText);
        BR_DispatchSetListText(playerid, slot, line, status == BR_DISPATCH_STATUS_OPEN ? BR_DISPATCH_GOLD : BR_DISPATCH_GREEN);
        if (assigned == gAccountID[playerid] && status == BR_DISPATCH_STATUS_ASSIGNED)
            gBRDispatchSelected[playerid] = slot;
    }
    for (new slot = gBRDispatchRowCount[playerid]; slot < BR_DISPATCH_LIST_COUNT; slot++)
        BR_DispatchSetListText(playerid, slot, "— no active call —", BR_DISPATCH_MUTED);
    format(line, sizeof(line), "ACTIVE CALLS: %d", rows);
    PlayerTextDrawSetString(playerid, gBRDispatchTD[playerid][7], line);
    if (gBRDispatchSelected[playerid] >= 0) BR_DispatchUpdateDetails(playerid, gBRDispatchSelected[playerid]);
    else
    {
        PlayerTextDrawSetString(playerid, gBRDispatchTD[playerid][10], "CALLER: —");
        PlayerTextDrawSetString(playerid, gBRDispatchTD[playerid][11], "STATUS: —");
        PlayerTextDrawSetString(playerid, gBRDispatchTD[playerid][12], "LOCATION: not selected");
        PlayerTextDrawSetString(playerid, gBRDispatchTD[playerid][14], "—");
    }
    return 1;
}

stock BR_DispatchSetListText(playerid, slot, const text[], color)
{
    if (slot < 0 || slot >= BR_DISPATCH_LIST_COUNT) return 0;
    // Eight rows share a fixed set of PlayerTextDraw indexes.
    if (gBRDispatchTD[playerid][0] == PlayerText:INVALID_TEXT_DRAW) return 0;
    // List rows are created lazily and stored in the dedicated row bank.
    if (gBRDispatchRowTD[playerid][slot] != PlayerText:INVALID_TEXT_DRAW)
    {
        PlayerTextDrawSetString(playerid, gBRDispatchRowTD[playerid][slot], text);
        PlayerTextDrawColor(playerid, gBRDispatchRowTD[playerid][slot], color);
    }
    return 1;
}

stock BR_DispatchBuildRows(playerid)
{
    // The row bank is appended to the UI at runtime because it has a fixed count.
    for (new slot = 0; slot < BR_DISPATCH_LIST_COUNT; slot++)
    {
        new Float:y = 136.0 + float(slot * 26);
        new rowText[32];
        format(rowText, sizeof(rowText), "CALL SLOT %d", slot + 1);
        // Rows are kept separate from buttons to preserve simple click routing.
        new PlayerText:row = CreatePlayerTextDraw(playerid, 90.0, y, rowText);
        PlayerTextDrawFont(playerid, row, 1);
        PlayerTextDrawLetterSize(playerid, row, 0.16, 0.72);
        PlayerTextDrawColor(playerid, row, BR_DISPATCH_MUTED);
        PlayerTextDrawSetOutline(playerid, row, 1);
        PlayerTextDrawSetProportional(playerid, row, 1);
        PlayerTextDrawUseBox(playerid, row, 1);
        PlayerTextDrawBoxColor(playerid, row, BR_DISPATCH_PANEL_ALT);
        PlayerTextDrawTextSize(playerid, row, 314.0, y + 22.0);
        PlayerTextDrawSetSelectable(playerid, row, 1);
        gBRDispatchRowTD[playerid][slot] = row;
    }
    return 1;
}

stock BR_DispatchShow(playerid)
{
    if (!BR_DispatchCanRespond(playerid)) return BR_UINotify(playerid, "Доступ к диспетчерской есть только у полиции и медиков.", BR_UI_COLOR_RED);
    if (!gBRDispatchReady[playerid])
    {
        BR_DispatchCreateUI(playerid);
        BR_DispatchBuildRows(playerid);
    }
    if (gBRDispatchOpen[playerid]) return BR_DispatchHide(playerid);
    gBRDispatchOpen[playerid] = true;
    BR_DispatchShowAll(playerid);
    SelectTextDraw(playerid, BR_DISPATCH_ACCENT);
    BR_DispatchRefresh(playerid);
    return 1;
}

stock BR_DispatchShowAll(playerid)
{
    for (new i = 0; i < BR_DISPATCH_TD_COUNT; i++) PlayerTextDrawShow(playerid, gBRDispatchTD[playerid][i]);
    for (new i = 0; i < BR_DISPATCH_LIST_COUNT; i++) PlayerTextDrawShow(playerid, gBRDispatchRowTD[playerid][i]);
    return 1;
}

stock BR_DispatchHideAll(playerid)
{
    for (new i = 0; i < BR_DISPATCH_TD_COUNT; i++) PlayerTextDrawHide(playerid, gBRDispatchTD[playerid][i]);
    for (new i = 0; i < BR_DISPATCH_LIST_COUNT; i++) PlayerTextDrawHide(playerid, gBRDispatchRowTD[playerid][i]);
    return 1;
}

stock BR_DispatchAccept(playerid)
{
    if (!BR_DispatchCanRespond(playerid)) return 0;
    new slot = gBRDispatchSelected[playerid];
    if (slot < 0 || slot >= gBRDispatchRowCount[playerid]) return BR_UINotify(playerid, "Сначала выберите вызов.", BR_UI_COLOR_GOLD);
    if (gBRDispatchStatus[playerid][slot] == BR_DISPATCH_STATUS_ASSIGNED)
        return BR_UINotify(playerid, "Вызов уже назначен сотруднику. Обновите список.", BR_UI_COLOR_GOLD);
    new query[384], name[MAX_PLAYER_NAME];
    GetPlayerName(playerid, name, sizeof(name));
    mysql_format(g_SQL, query, sizeof(query),
        "UPDATE `br_emergency_calls` SET `status`=1,`assigned_account_id`=%d,`assigned_name`='%e',`accepted_at`=CURRENT_TIMESTAMP WHERE `id`=%d AND `status`=0",
        gAccountID[playerid], name, gBRDispatchCallID[playerid][slot]);
    mysql_tquery(g_SQL, query, "BR_OnDispatchAccepted", "iiifffii", playerid, gSessionToken[playerid], gBRDispatchCallID[playerid][slot], gBRDispatchX[playerid][slot], gBRDispatchY[playerid][slot], gBRDispatchZ[playerid][slot], gBRDispatchInterior[playerid][slot], gBRDispatchWorld[playerid][slot]);
    return 1;
}

public BR_OnDispatchAccepted(playerid, sessionToken, callid, Float:x, Float:y, Float:z, interior, world)
{
    if (!IsValidLoggedPlayer(playerid) || gSessionToken[playerid] != sessionToken) return 1;
    if (cache_affected_rows() > 0)
    {
        gBRDispatchRouteCall[playerid] = callid;
        if (GetPlayerInterior(playerid) == interior && GetPlayerVirtualWorld(playerid) == world)
        {
            SetPlayerCheckpoint(playerid, x, y, z, 5.0);
            BR_UINotify(playerid, "Вызов принят. На карте отмечено место происшествия.", BR_UI_COLOR_GREEN);
        }
        else BR_UINotify(playerid, "Вызов принят. Точка находится в другом интерьере или мире; используйте карточку вызова.", BR_UI_COLOR_GOLD);
    }
    else BR_UINotify(playerid, "Вызов уже забрал другой сотрудник.", BR_UI_COLOR_RED);
    BR_DispatchRefresh(playerid);
    return 1;
}

stock BR_DispatchResolve(playerid)
{
    if (!BR_DispatchCanRespond(playerid)) return 0;
    new callid = gBRDispatchRouteCall[playerid];
    if (callid <= 0) return BR_UINotify(playerid, "У вас нет принятого вызова.", BR_UI_COLOR_GOLD);
    new query[256];
    mysql_format(g_SQL, query, sizeof(query),
        "UPDATE `br_emergency_calls` SET `status`=2,`closed_by`=%d,`closed_at`=CURRENT_TIMESTAMP WHERE `id`=%d AND `status`=1 AND `assigned_account_id`=%d",
        gAccountID[playerid], callid, gAccountID[playerid]);
    mysql_tquery(g_SQL, query, "BR_OnDispatchClosed", "iii", playerid, gSessionToken[playerid], callid);
    return 1;
}

public BR_OnDispatchClosed(playerid, sessionToken, callid)
{
    if (!IsValidLoggedPlayer(playerid) || gSessionToken[playerid] != sessionToken) return 1;
    if (cache_affected_rows() > 0)
    {
        gBRDispatchRouteCall[playerid] = 0;
        DisablePlayerCheckpoint(playerid);
        BR_UINotify(playerid, "Вызов закрыт. Спасибо за службу.", BR_UI_COLOR_GREEN);
    }
    else BR_UINotify(playerid, "Не удалось закрыть вызов: проверьте назначение.", BR_UI_COLOR_RED);
    BR_DispatchRefresh(playerid);
    return 1;
}

stock BR_DispatchCreate(playerid, const body[])
{
    if (!IsValidLoggedPlayer(playerid) || strlen(body) < 3 || strlen(body) > 120) return 0;
    if (GetTickCount() - gBRDispatchLastCallTick[playerid] < 30000 && gBRDispatchLastCallTick[playerid] != 0)
        return BR_UINotify(playerid, "Подождите 30 секунд перед повторным вызовом 112.", BR_UI_COLOR_GOLD), 0;
    new Float:x, Float:y, Float:z, name[MAX_PLAYER_NAME], query[512];
    GetPlayerPos(playerid, x, y, z);
    GetPlayerName(playerid, name, sizeof(name));
    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO `br_emergency_calls` (`account_id`,`player_name`,`message`,`x`,`y`,`z`,`interior`,`virtual_world`,`status`,`assigned_account_id`,`created_at`) VALUES (%d,'%e','%e',%f,%f,%f,%d,%d,0,0,CURRENT_TIMESTAMP)",
        gAccountID[playerid], name, body, x, y, z, GetPlayerInterior(playerid), GetPlayerVirtualWorld(playerid));
    mysql_tquery(g_SQL, query, "BR_OnDispatchCreated", "ii", playerid, gSessionToken[playerid]);
    gBRDispatchLastCallTick[playerid] = GetTickCount();
    return 1;
}

public BR_OnDispatchCreated(playerid, sessionToken)
{
    if (!IsValidLoggedPlayer(playerid) || gSessionToken[playerid] != sessionToken) return 1;
    new callid = cache_insert_id();
    if (callid <= 0) return BR_UINotify(playerid, "Не удалось зарегистрировать вызов. Попробуйте позже.", BR_UI_COLOR_RED), 1;
    BR_UINotify(playerid, "Ваш вызов 112 зарегистрирован. Ожидайте сотрудников.", BR_UI_COLOR_GREEN);
    new message[128], caller[MAX_PLAYER_NAME];
    GetPlayerName(playerid, caller, sizeof(caller));
    format(message, sizeof(message), "[112] Новый вызов #%d от %s (%d). Откройте /dispatch.", callid, caller, playerid);
    for (new targetid = 0; targetid < MAX_PLAYERS; targetid++)
    {
        if (!BR_DispatchCanRespond(targetid)) continue;
        SendClientMessage(targetid, COLOR_RED, message);
    }
    return 1;
}

stock BR_DispatchOnSecond()
{
    new now = GetTickCount();
    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
    {
        if (!gBRDispatchOpen[playerid] || !IsValidLoggedPlayer(playerid)) continue;
        if (now - gBRDispatchLastRefresh[playerid] >= BR_DISPATCH_REFRESH_MS) BR_DispatchRefresh(playerid);
    }
    return 1;
}

stock BR_DispatchCommand(playerid, const cmd[], const args[])
{
    #pragma unused args
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (!strcmp(cmd, "/dispatch", true) || !strcmp(cmd, "/112panel", true)) return BR_DispatchShow(playerid), 1;
    if (!strcmp(cmd, "/dispatchrefresh", true)) return BR_DispatchRefresh(playerid), 1;
    if (!strcmp(cmd, "/dispatchdone", true)) return BR_DispatchResolve(playerid), 1;
    if (!strcmp(cmd, "/dispatchgoto", true))
    {
        new slot = gBRDispatchSelected[playerid];
        if (slot < 0 || slot >= gBRDispatchRowCount[playerid]) return BR_UINotify(playerid, "Сначала выберите вызов.", BR_UI_COLOR_GOLD), 1;
        SetPlayerCheckpoint(playerid, gBRDispatchX[playerid][slot], gBRDispatchY[playerid][slot], gBRDispatchZ[playerid][slot], 5.0);
        return BR_UINotify(playerid, "Маршрут к выбранному вызову установлен.", BR_UI_COLOR_GREEN), 1;
    }
    return 0;
}

stock BR_DispatchOnClick(playerid, PlayerText:clicked)
{
    if (!gBRDispatchOpen[playerid] || !gBRDispatchReady[playerid]) return 0;
    for (new slot = 0; slot < BR_DISPATCH_LIST_COUNT; slot++)
    {
        if (clicked == gBRDispatchRowTD[playerid][slot])
        {
            if (slot < gBRDispatchRowCount[playerid]) BR_DispatchUpdateDetails(playerid, slot);
            return 1;
        }
    }
    if (clicked == gBRDispatchTD[playerid][15]) return BR_DispatchAccept(playerid), 1;
    if (clicked == gBRDispatchTD[playerid][16]) return BR_DispatchResolve(playerid), 1;
    if (clicked == gBRDispatchTD[playerid][17]) return BR_DispatchRefresh(playerid), 1;
    if (clicked == gBRDispatchTD[playerid][18])
    {
        new slot = gBRDispatchSelected[playerid];
        if (slot < 0 || slot >= gBRDispatchRowCount[playerid]) return BR_UINotify(playerid, "Сначала выберите вызов.", BR_UI_COLOR_GOLD), 1;
        SetPlayerCheckpoint(playerid, gBRDispatchX[playerid][slot], gBRDispatchY[playerid][slot], gBRDispatchZ[playerid][slot], 5.0);
        BR_UINotify(playerid, "Контрольная точка вызова установлена.", BR_UI_COLOR_GREEN);
        return 1;
    }
    if (clicked == gBRDispatchTD[playerid][19]) return BR_DispatchHide(playerid), 1;
    return 0;
}

stock BR_DispatchOnEscape(playerid, Text:clickedid)
{
    if (clickedid == Text:INVALID_TEXT_DRAW && gBRDispatchOpen[playerid]) return BR_DispatchHide(playerid), 1;
    return 0;
}

stock BR_DispatchOnConnect(playerid)
{
    gBRDispatchOpen[playerid] = false;
    gBRDispatchReady[playerid] = false;
    gBRDispatchSelected[playerid] = -1;
    gBRDispatchRowCount[playerid] = 0;
    gBRDispatchLastRefresh[playerid] = 0;
    gBRDispatchPendingCall[playerid] = 0;
    gBRDispatchLastCallTick[playerid] = 0;
    gBRDispatchRouteCall[playerid] = 0;
    for (new i = 0; i < BR_DISPATCH_LIST_COUNT; i++)
    {
        gBRDispatchCallID[playerid][i] = 0;
        gBRDispatchCallerID[playerid][i] = 0;
        gBRDispatchStatus[playerid][i] = 0;
        gBRDispatchMessage[playerid][i][0] = EOS;
        gBRDispatchCallerName[playerid][i][0] = EOS;
        gBRDispatchRowTD[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
    }
    return 1;
}

stock BR_DispatchOnDisconnect(playerid)
{
    if (gBRDispatchRouteCall[playerid] > 0)
    {
        new query[192];
        mysql_format(g_SQL, query, sizeof(query),
            "UPDATE `br_emergency_calls` SET `status`=0,`assigned_account_id`=0,`assigned_name`='',`accepted_at`=NULL WHERE `id`=%d AND `assigned_account_id`=%d AND `status`=1",
            gBRDispatchRouteCall[playerid], gAccountID[playerid]);
        mysql_tquery(g_SQL, query);
    }
    BR_DispatchDestroy(playerid);
    gBRDispatchRouteCall[playerid] = 0;
    return 1;
}
