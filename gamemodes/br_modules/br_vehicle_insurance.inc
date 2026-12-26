#if defined _BLINK_BR_VEHICLE_INSURANCE_INC
    #endinput
#endif
#define _BLINK_BR_VEHICLE_INSURANCE_INC

/* -------------------------------------------------------------------------
 * Personal vehicle insurance and recovery.
 * Policies are attached to player_vehicles rows. A valid policy covers one
 * recovery after vehicle destruction per 24 hours. Every purchase and claim
 * is checked against the database row and the vehicle owner account.
 * ------------------------------------------------------------------------- */
#define BR_INSURANCE_TD_COUNT       (19)
#define BR_INSURANCE_PRICE_WEEK     (4500)
#define BR_INSURANCE_PRICE_MONTH    (15000)
#define BR_INSURANCE_WEEK_SECONDS   (604800)
#define BR_INSURANCE_MONTH_SECONDS  (2592000)
#define BR_INSURANCE_CLAIM_COOLDOWN (86400)

#define BR_INSURANCE_BG             (0xEF080D15)
#define BR_INSURANCE_PANEL          (0xF016202C)
#define BR_INSURANCE_ACCENT         (0xE32645FF)
#define BR_INSURANCE_TEXT           (0xF4F6FAFF)
#define BR_INSURANCE_MUTED          (0x96A3B5FF)
#define BR_INSURANCE_GREEN          (0x4BD59AFF)
#define BR_INSURANCE_RED            (0xE85B68FF)
#define BR_INSURANCE_GOLD           (0xF2C66DFF)

new bool:gBRInsuranceOpen[MAX_PLAYERS];
new bool:gBRInsuranceReady[MAX_PLAYERS];
new bool:gBRInsuranceBusy[MAX_PLAYERS];
new PlayerText:gBRInsuranceTD[MAX_PLAYERS][BR_INSURANCE_TD_COUNT];
new gBRInsuranceVehicle[MAX_PLAYERS];
new gBRInsuranceVehicleDBID[MAX_PLAYERS];
new gBRInsuranceUntil[MAX_PLAYERS];
new gBRInsuranceClaims[MAX_PLAYERS];
new bool:gBRInsuranceRecovered[MAX_VEHICLES];
new gBRInsurancePendingOwner[MAX_VEHICLES];

forward BR_OnInsuranceInfoLoaded(playerid, sessionToken, vehicleid, vehicleDBID);
forward BR_OnInsurancePurchased(playerid, sessionToken, vehicleDBID, price);
forward BR_OnInsuranceDeathChecked(vehicleid, vehicleDBID);
forward BR_OnInsuranceClaimRecorded(vehicleid, vehicleDBID, accountid);

stock BR_InsuranceFindOwnedVehicle(playerid)
{
    if (!IsValidLoggedPlayer(playerid) || !IsPlayerInAnyVehicle(playerid)) return INVALID_VEHICLE_ID;
    if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return INVALID_VEHICLE_ID;
    new vehicleid = GetPlayerVehicleID(playerid);
    if (vehicleid <= 0 || vehicleid >= MAX_VEHICLES) return INVALID_VEHICLE_ID;
    if (gVehicleOwnerAccount[vehicleid] != gAccountID[playerid] || gVehicleOwnerDBID[vehicleid] <= 0)
        return INVALID_VEHICLE_ID;
    return vehicleid;
}

stock BR_InsuranceCreateBox(playerid, index, Float:x, Float:y, Float:w, Float:h, color)
{
    gBRInsuranceTD[playerid][index] = CreatePlayerTextDraw(playerid, x, y, " ");
    PlayerTextDrawFont(playerid, gBRInsuranceTD[playerid][index], 1);
    PlayerTextDrawLetterSize(playerid, gBRInsuranceTD[playerid][index], 0.0, 1.0);
    PlayerTextDrawUseBox(playerid, gBRInsuranceTD[playerid][index], 1);
    PlayerTextDrawBoxColor(playerid, gBRInsuranceTD[playerid][index], color);
    PlayerTextDrawTextSize(playerid, gBRInsuranceTD[playerid][index], x + w, y + h);
    PlayerTextDrawSetProportional(playerid, gBRInsuranceTD[playerid][index], 1);
    return 1;
}

stock BR_InsuranceCreateLabel(playerid, index, Float:x, Float:y, const text[], Float:sx, Float:sy, color)
{
    gBRInsuranceTD[playerid][index] = CreatePlayerTextDraw(playerid, x, y, text);
    PlayerTextDrawFont(playerid, gBRInsuranceTD[playerid][index], 1);
    PlayerTextDrawLetterSize(playerid, gBRInsuranceTD[playerid][index], sx, sy);
    PlayerTextDrawColor(playerid, gBRInsuranceTD[playerid][index], color);
    PlayerTextDrawSetOutline(playerid, gBRInsuranceTD[playerid][index], 1);
    PlayerTextDrawSetProportional(playerid, gBRInsuranceTD[playerid][index], 1);
    return 1;
}

stock BR_InsuranceCreateButton(playerid, index, Float:x, Float:y, const text[], Float:right, Float:bottom, color, boxColor)
{
    gBRInsuranceTD[playerid][index] = CreatePlayerTextDraw(playerid, x, y, text);
    PlayerTextDrawFont(playerid, gBRInsuranceTD[playerid][index], 1);
    PlayerTextDrawLetterSize(playerid, gBRInsuranceTD[playerid][index], 0.18, 0.95);
    PlayerTextDrawColor(playerid, gBRInsuranceTD[playerid][index], color);
    PlayerTextDrawSetOutline(playerid, gBRInsuranceTD[playerid][index], 1);
    PlayerTextDrawSetProportional(playerid, gBRInsuranceTD[playerid][index], 1);
    PlayerTextDrawUseBox(playerid, gBRInsuranceTD[playerid][index], 1);
    PlayerTextDrawBoxColor(playerid, gBRInsuranceTD[playerid][index], boxColor);
    PlayerTextDrawTextSize(playerid, gBRInsuranceTD[playerid][index], right, bottom);
    PlayerTextDrawSetSelectable(playerid, gBRInsuranceTD[playerid][index], 1);
    return 1;
}

stock BR_InsuranceCreateUI(playerid)
{
    if (gBRInsuranceReady[playerid]) return 1;
    BR_InsuranceCreateBox(playerid, 0, 108.0, 78.0, 424.0, 292.0, BR_INSURANCE_BG);
    BR_InsuranceCreateBox(playerid, 1, 108.0, 78.0, 424.0, 4.0, BR_INSURANCE_ACCENT);
    BR_InsuranceCreateBox(playerid, 2, 124.0, 129.0, 392.0, 1.0, 0x39495DFF);
    BR_InsuranceCreateBox(playerid, 3, 124.0, 146.0, 392.0, 88.0, BR_INSURANCE_PANEL);
    BR_InsuranceCreateBox(playerid, 4, 124.0, 247.0, 392.0, 1.0, 0x39495DFF);
    BR_InsuranceCreateLabel(playerid, 5, 128.0, 94.0, "BLINK AUTO  /  INSURANCE", 0.28, 1.10, BR_INSURANCE_TEXT);
    BR_InsuranceCreateLabel(playerid, 6, 128.0, 112.0, "PERSONAL VEHICLE POLICY", 0.14, 0.65, BR_INSURANCE_MUTED);
    BR_InsuranceCreateLabel(playerid, 7, 140.0, 159.0, "VEHICLE: NOT SELECTED", 0.18, 0.82, BR_INSURANCE_TEXT);
    BR_InsuranceCreateLabel(playerid, 8, 140.0, 185.0, "POLICY: LOADING...", 0.18, 0.82, BR_INSURANCE_GOLD);
    BR_InsuranceCreateLabel(playerid, 9, 140.0, 211.0, "CLAIMS USED: 0", 0.15, 0.70, BR_INSURANCE_MUTED);
    BR_InsuranceCreateLabel(playerid, 10, 128.0, 261.0, "RECOVERY: ONE CLAIM PER 24 HOURS WHILE POLICY IS ACTIVE.", 0.12, 0.58, BR_INSURANCE_MUTED);
    BR_InsuranceCreateLabel(playerid, 11, 128.0, 278.0, "A wrecked insured vehicle is restored on its next respawn.", 0.12, 0.58, BR_INSURANCE_MUTED);
    BR_InsuranceCreateButton(playerid, 12, 128.0, 316.0, "7 DAYS  /  $4,500", 252.0, 350.0, BR_INSURANCE_TEXT, 0x8F182AFF);
    BR_InsuranceCreateButton(playerid, 13, 260.0, 316.0, "30 DAYS  /  $15,000", 394.0, 350.0, BR_INSURANCE_TEXT, 0x8F182AFF);
    BR_InsuranceCreateButton(playerid, 14, 402.0, 316.0, "REFRESH", 516.0, 350.0, BR_INSURANCE_TEXT, BR_INSURANCE_PANEL);
    BR_InsuranceCreateButton(playerid, 15, 464.0, 94.0, "X", 516.0, 120.0, BR_INSURANCE_TEXT, 0x49232CFF);
    BR_InsuranceCreateLabel(playerid, 16, 128.0, 367.0, "B/R PROTECTION  /  VEHICLE RECOVERY SERVICE", 0.12, 0.60, BR_INSURANCE_ACCENT);
    BR_InsuranceCreateLabel(playerid, 17, 128.0, 385.0, "The policy is linked to your personal vehicle database record.", 0.11, 0.52, BR_INSURANCE_MUTED);
    BR_InsuranceCreateLabel(playerid, 18, 474.0, 385.0, "V.1", 0.11, 0.52, BR_INSURANCE_MUTED);
    gBRInsuranceReady[playerid] = true;
    gBRInsuranceOpen[playerid] = false;
    return 1;
}

stock BR_InsuranceShow(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new vehicleid = BR_InsuranceFindOwnedVehicle(playerid);
    if (vehicleid == INVALID_VEHICLE_ID)
        return BR_UINotify(playerid, "Сядьте за руль собственного автомобиля.", BR_UI_COLOR_RED), 0;
    if (!gBRInsuranceReady[playerid]) BR_InsuranceCreateUI(playerid);
    if (!gBRInsuranceOpen[playerid])
    {
        gBRInsuranceOpen[playerid] = true;
        SelectTextDraw(playerid, BR_INSURANCE_ACCENT);
        for (new i = 0; i < BR_INSURANCE_TD_COUNT; i++) PlayerTextDrawShow(playerid, gBRInsuranceTD[playerid][i]);
    }
    gBRInsuranceVehicle[playerid] = vehicleid;
    gBRInsuranceVehicleDBID[playerid] = gVehicleOwnerDBID[vehicleid];
    BR_InsuranceRefresh(playerid);
    return 1;
}

stock BR_InsuranceRefresh(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new vehicleid = BR_InsuranceFindOwnedVehicle(playerid);
    if (vehicleid == INVALID_VEHICLE_ID || vehicleid != gBRInsuranceVehicle[playerid])
        return BR_UINotify(playerid, "Вернитесь в свой автомобиль, чтобы обновить страховку.", BR_UI_COLOR_RED), 0;
    new query[256];
    mysql_format(g_SQL, query, sizeof(query),
        "SELECT `insured_until`,`insurance_claims` FROM `player_vehicles` WHERE `id`=%d AND `account_id`=%d LIMIT 1",
        gVehicleOwnerDBID[vehicleid], gAccountID[playerid]);
    mysql_tquery(g_SQL, query, "BR_OnInsuranceInfoLoaded", "iiii", playerid, gSessionToken[playerid], vehicleid, gVehicleOwnerDBID[vehicleid]);
    return 1;
}

public BR_OnInsuranceInfoLoaded(playerid, sessionToken, vehicleid, vehicleDBID)
{
    if (!IsValidLoggedPlayer(playerid) || gSessionToken[playerid] != sessionToken || !gBRInsuranceOpen[playerid]) return 1;
    if (gVehicleOwnerDBID[vehicleid] != vehicleDBID || gVehicleOwnerAccount[vehicleid] != gAccountID[playerid]) return 1;
    new rows, line[96], modelName[32];
    cache_get_row_count(rows);
    if (rows <= 0) return BR_UINotify(playerid, "Запись автомобиля не найдена в базе.", BR_UI_COLOR_RED), 1;
    cache_get_value_name_int(0, "insured_until", gBRInsuranceUntil[playerid]);
    cache_get_value_name_int(0, "insurance_claims", gBRInsuranceClaims[playerid]);
    format(line, sizeof(line), "VEHICLE: MODEL %d  /  DB #%d", GetVehicleModel(vehicleid), vehicleDBID);
    PlayerTextDrawSetString(playerid, gBRInsuranceTD[playerid][7], line);
    if (gBRInsuranceUntil[playerid] > gettime())
    {
        new remaining = gBRInsuranceUntil[playerid] - gettime();
        format(line, sizeof(line), "POLICY ACTIVE  /  %d DAYS %02d H", remaining / 86400, (remaining % 86400) / 3600);
        PlayerTextDrawSetString(playerid, gBRInsuranceTD[playerid][8], line);
        PlayerTextDrawColor(playerid, gBRInsuranceTD[playerid][8], BR_INSURANCE_GREEN);
    }
    else
    {
        PlayerTextDrawSetString(playerid, gBRInsuranceTD[playerid][8], "POLICY EXPIRED  /  NO RECOVERY COVER");
        PlayerTextDrawColor(playerid, gBRInsuranceTD[playerid][8], BR_INSURANCE_RED);
    }
    format(line, sizeof(line), "CLAIMS USED: %d  /  NEXT CLAIM COOLDOWN: 24 HOURS", gBRInsuranceClaims[playerid]);
    PlayerTextDrawSetString(playerid, gBRInsuranceTD[playerid][9], line);
    #pragma unused modelName
    return 1;
}

stock BR_InsuranceBuy(playerid, days)
{
    if (!IsValidLoggedPlayer(playerid) || gBRInsuranceBusy[playerid]) return 0;
    new vehicleid = BR_InsuranceFindOwnedVehicle(playerid);
    if (vehicleid == INVALID_VEHICLE_ID || gVehicleOwnerDBID[vehicleid] != gBRInsuranceVehicleDBID[playerid])
        return BR_UINotify(playerid, "Вы должны находиться за рулём выбранного личного автомобиля.", BR_UI_COLOR_RED), 0;
    new price, duration;
    if (days == 7) { price = BR_INSURANCE_PRICE_WEEK; duration = BR_INSURANCE_WEEK_SECONDS; }
    else if (days == 30) { price = BR_INSURANCE_PRICE_MONTH; duration = BR_INSURANCE_MONTH_SECONDS; }
    else return 0;
    if (GetPlayerMoney(playerid) < price) return BR_UINotify(playerid, "Недостаточно наличных для покупки полиса.", BR_UI_COLOR_RED), 0;
    if (!RemovePlayerCash(playerid, price)) return 0;
    gBRInsuranceBusy[playerid] = true;
    new query[384];
    mysql_format(g_SQL, query, sizeof(query),
        "UPDATE `player_vehicles` SET `insured_until`=GREATEST(`insured_until`,UNIX_TIMESTAMP())+%d WHERE `id`=%d AND `account_id`=%d",
        duration, gVehicleOwnerDBID[vehicleid], gAccountID[playerid]);
    mysql_tquery(g_SQL, query, "BR_OnInsurancePurchased", "iiii", playerid, gSessionToken[playerid], gVehicleOwnerDBID[vehicleid], price);
    SaveCharacter(playerid);
    return 1;
}

public BR_OnInsurancePurchased(playerid, sessionToken, vehicleDBID, price)
{
    if (playerid < 0 || playerid >= MAX_PLAYERS) return 1;
    if (!IsPlayerConnected(playerid) || gSessionToken[playerid] != sessionToken) return 1;
    gBRInsuranceBusy[playerid] = false;
    if (cache_affected_rows() <= 0)
    {
        AddPlayerCash(playerid, price);
        SaveCharacter(playerid);
        return BR_UINotify(playerid, "Не удалось оформить полис. Деньги возвращены.", BR_UI_COLOR_RED), 1;
    }
    BR_UINotify(playerid, "Страховой полис оформлен. Срок действия добавлен к текущему.", BR_UI_COLOR_GREEN);
    BR_InsuranceRefresh(playerid);
    return 1;
}

stock BR_InsuranceOnVehicleDeath(vehicleid)
{
    if (vehicleid <= 0 || vehicleid >= MAX_VEHICLES || gVehicleOwnerDBID[vehicleid] <= 0) return 0;
    new query[256];
    mysql_format(g_SQL, query, sizeof(query),
        "SELECT `account_id`,`insured_until`,`last_claim` FROM `player_vehicles` WHERE `id`=%d LIMIT 1",
        gVehicleOwnerDBID[vehicleid]);
    mysql_tquery(g_SQL, query, "BR_OnInsuranceDeathChecked", "ii", vehicleid, gVehicleOwnerDBID[vehicleid]);
    return 1;
}

public BR_OnInsuranceDeathChecked(vehicleid, vehicleDBID)
{
    if (vehicleid <= 0 || vehicleid >= MAX_VEHICLES || gVehicleOwnerDBID[vehicleid] != vehicleDBID) return 1;
    new rows, accountid, until, lastClaim;
    cache_get_row_count(rows);
    if (rows <= 0) return 1;
    cache_get_value_name_int(0, "account_id", accountid);
    cache_get_value_name_int(0, "insured_until", until);
    cache_get_value_name_int(0, "last_claim", lastClaim);
    if (until <= gettime()) return 1;
    if (lastClaim > 0 && gettime() - lastClaim < BR_INSURANCE_CLAIM_COOLDOWN) return 1;
    new query[256];
    mysql_format(g_SQL, query, sizeof(query),
        "UPDATE `player_vehicles` SET `last_claim`=UNIX_TIMESTAMP(),`insurance_claims`=`insurance_claims`+1 WHERE `id`=%d AND `account_id`=%d AND `insured_until`>UNIX_TIMESTAMP() AND (`last_claim`=0 OR `last_claim`<=UNIX_TIMESTAMP()-%d)",
        vehicleDBID, accountid, BR_INSURANCE_CLAIM_COOLDOWN);
    mysql_tquery(g_SQL, query, "BR_OnInsuranceClaimRecorded", "iii", vehicleid, vehicleDBID, accountid);
    return 1;
}

public BR_OnInsuranceClaimRecorded(vehicleid, vehicleDBID, accountid)
{
    if (vehicleid <= 0 || vehicleid >= MAX_VEHICLES || gVehicleOwnerDBID[vehicleid] != vehicleDBID) return 1;
    if (cache_affected_rows() <= 0) return 1;
    gBRInsuranceRecovered[vehicleid] = true;
    gBRInsurancePendingOwner[vehicleid] = accountid;
    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
    {
        if (IsValidLoggedPlayer(playerid) && gAccountID[playerid] == accountid)
            BR_UINotify(playerid, "Страховая зарегистрировала случай. Автомобиль будет восстановлен при появлении.", BR_UI_COLOR_GREEN);
    }
    return 1;
}

stock BR_InsuranceOnVehicleSpawn(vehicleid)
{
    if (vehicleid <= 0 || vehicleid >= MAX_VEHICLES) return 0;
    if (!gBRInsuranceRecovered[vehicleid]) return 0;
    gBRInsuranceRecovered[vehicleid] = false;
    SetVehicleHealth(vehicleid, 1000.0);
    SetVehicleFuel(vehicleid, 50.0);
    new engine, lights, alarm, doors, bonnet, boot, objective;
    GetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);
    SetVehicleParamsEx(vehicleid, VEHICLE_PARAMS_OFF, VEHICLE_PARAMS_OFF, VEHICLE_PARAMS_OFF, VEHICLE_PARAMS_OFF, bonnet, boot, objective);
    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
    {
        if (IsValidLoggedPlayer(playerid) && gAccountID[playerid] == gBRInsurancePendingOwner[vehicleid])
            BR_UINotify(playerid, "Страховая восстановила ваш автомобиль. Топливо: 50%.", BR_UI_COLOR_GREEN);
    }
    gBRInsurancePendingOwner[vehicleid] = 0;
    return 1;
}

stock BR_InsuranceOnClick(playerid, PlayerText:clicked)
{
    if (!gBRInsuranceOpen[playerid] || !gBRInsuranceReady[playerid]) return 0;
    if (clicked == gBRInsuranceTD[playerid][12]) return BR_InsuranceBuy(playerid, 7), 1;
    if (clicked == gBRInsuranceTD[playerid][13]) return BR_InsuranceBuy(playerid, 30), 1;
    if (clicked == gBRInsuranceTD[playerid][14]) return BR_InsuranceRefresh(playerid), 1;
    if (clicked == gBRInsuranceTD[playerid][15])
    {
        gBRInsuranceOpen[playerid] = false;
        for (new i = 0; i < BR_INSURANCE_TD_COUNT; i++) PlayerTextDrawHide(playerid, gBRInsuranceTD[playerid][i]);
        CancelSelectTextDraw(playerid);
        return 1;
    }
    return 0;
}

stock BR_InsuranceOnEscape(playerid, Text:clickedid)
{
    if (clickedid == Text:INVALID_TEXT_DRAW && gBRInsuranceOpen[playerid])
    {
        gBRInsuranceOpen[playerid] = false;
        for (new i = 0; i < BR_INSURANCE_TD_COUNT; i++) PlayerTextDrawHide(playerid, gBRInsuranceTD[playerid][i]);
        return 1;
    }
    return 0;
}

stock BR_InsuranceOnConnect(playerid)
{
    gBRInsuranceOpen[playerid] = false;
    gBRInsuranceReady[playerid] = false;
    gBRInsuranceBusy[playerid] = false;
    gBRInsuranceVehicle[playerid] = INVALID_VEHICLE_ID;
    gBRInsuranceVehicleDBID[playerid] = 0;
    gBRInsuranceUntil[playerid] = 0;
    gBRInsuranceClaims[playerid] = 0;
    return 1;
}

stock BR_InsuranceOnDisconnect(playerid)
{
    if (gBRInsuranceOpen[playerid])
    {
        gBRInsuranceOpen[playerid] = false;
        CancelSelectTextDraw(playerid);
    }
    if (gBRInsuranceReady[playerid])
    {
        for (new i = 0; i < BR_INSURANCE_TD_COUNT; i++) PlayerTextDrawDestroy(playerid, gBRInsuranceTD[playerid][i]);
    }
    gBRInsuranceReady[playerid] = false;
    gBRInsuranceBusy[playerid] = false;
    return 1;
}

stock BR_InsuranceCommand(playerid, const cmd[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (!strcmp(cmd, "/insurance", true) || !strcmp(cmd, "/insure", true)) return BR_InsuranceShow(playerid), 1;
    return 0;
}
