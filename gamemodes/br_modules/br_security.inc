#if defined _BLINK_BR_SECURITY_INC
    #endinput
#endif
#define _BLINK_BR_SECURITY_INC

/* Lightweight server-side sanity checks and audit trail. No automatic bans. */
#define BR_SECURITY_AUDIT_INTERVAL     (3000)
#define BR_SECURITY_MAX_CASH           (2000000000)
#define BR_SECURITY_MAX_HEALTH          (100.0)
#define BR_SECURITY_MAX_ARMOUR          (100.0)
#define BR_SECURITY_SPEED_WARNING       (320.0)
#define BR_SECURITY_REPORT_DIALOG       (6500)

new gBRSecurityViolations[MAX_PLAYERS];
new gBRSecurityLastViolation[MAX_PLAYERS];
new gBRSecurityLastCommand[MAX_PLAYERS];
new gBRSecurityLastPosition[MAX_PLAYERS];
new gBRSecurityMoneyMismatch[MAX_PLAYERS];
new gBRSecuritySpeedWarnings[MAX_PLAYERS];
new gBRSecurityLastAudit[MAX_PLAYERS];
new gBRSecurityLastHealth[MAX_PLAYERS];
new Float:gBRSecurityLastX[MAX_PLAYERS];
new Float:gBRSecurityLastY[MAX_PLAYERS];
new Float:gBRSecurityLastZ[MAX_PLAYERS];

stock BR_SecurityLog(playerid, const action[], const details[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new query[512], name[MAX_PLAYER_NAME];
    GetPlayerName(playerid, name, sizeof(name));
    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO `br_security_logs` (`account_id`,`player_name`,`action`,`details`,`created_at`) VALUES (%d,'%e','%e','%e',CURRENT_TIMESTAMP)",
        gAccountID[playerid], name, action, details);
    mysql_tquery(g_SQL, query);
    return 1;
}

stock BR_SecurityFlag(playerid, const action[], const details[], severity)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    gBRSecurityViolations[playerid] += severity;
    gBRSecurityLastViolation[playerid] = gettime();
    BR_SecurityLog(playerid, action, details);
    if (gAdmin[playerid] >= 1)
    {
        new message[192], name[MAX_PLAYER_NAME];
        GetPlayerName(playerid, name, sizeof(name));
        format(message, sizeof(message), "[SECURITY] %s (%d): %s | risk %d", name, playerid, action, gBRSecurityViolations[playerid]);
        for (new adminid = 0; adminid < MAX_PLAYERS; adminid++)
            if (IsValidLoggedPlayer(adminid) && gAdmin[adminid] >= 8) SendClientMessage(adminid, COLOR_RED, message);
    }
    return 1;
}

stock BR_SecurityCheckMoney(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new currentMoney = GetPlayerMoney(playerid);
    if (currentMoney < 0 || currentMoney > BR_SECURITY_MAX_CASH)
    {
        BR_SecurityFlag(playerid, "INVALID_CASH_VALUE", "Client cash value was outside the supported range.", 2);
        SetPlayerCash(playerid, gCash[playerid]);
        return 1;
    }
    if (currentMoney != gCash[playerid])
    {
        gBRSecurityMoneyMismatch[playerid]++;
        new details[128];
        format(details, sizeof(details), "server=%d client=%d mismatch=%d", gCash[playerid], currentMoney, gBRSecurityMoneyMismatch[playerid]);
        BR_SecurityFlag(playerid, "CASH_MISMATCH", details, 1);
        SetPlayerCash(playerid, gCash[playerid]);
    }
    return 1;
}

stock BR_SecurityCheckVitals(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new Float:health, Float:armour;
    GetPlayerHealth(playerid, health);
    GetPlayerArmour(playerid, armour);
    if (health > BR_SECURITY_MAX_HEALTH + 0.1)
    {
        BR_SecurityFlag(playerid, "HEALTH_ABOVE_LIMIT", "Health was clamped to 100.", 1);
        SetPlayerHealth(playerid, BR_SECURITY_MAX_HEALTH);
    }
    if (armour > BR_SECURITY_MAX_ARMOUR + 0.1)
    {
        BR_SecurityFlag(playerid, "ARMOUR_ABOVE_LIMIT", "Armour was clamped to 100.", 1);
        SetPlayerArmour(playerid, BR_SECURITY_MAX_ARMOUR);
    }
    return 1;
}

stock BR_SecurityCheckVehicle(playerid)
{
    if (!IsValidLoggedPlayer(playerid) || GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return 0;
    new vehicleid = GetPlayerVehicleID(playerid);
    if (vehicleid <= 0 || vehicleid >= MAX_VEHICLES || !IsValidVehicle(vehicleid)) return 0;
    new Float:vx, Float:vy, Float:vz;
    GetVehicleVelocity(vehicleid, vx, vy, vz);
    new Float:speed = floatsqroot(vx * vx + vy * vy + vz * vz) * 180.0;
    if (speed > BR_SECURITY_SPEED_WARNING)
    {
        gBRSecuritySpeedWarnings[playerid]++;
        if (gBRSecuritySpeedWarnings[playerid] == 1 || gettime() - gBRSecurityLastViolation[playerid] > 30)
        {
            new details[128];
            format(details, sizeof(details), "vehicle=%d model=%d estimated_speed=%.1f kmh", vehicleid, GetVehicleModel(vehicleid), speed);
            BR_SecurityFlag(playerid, "VEHICLE_SPEED_ANOMALY", details, 1);
        }
    }
    return 1;
}

stock BR_SecurityCheckInventory(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    for (new slot = 0; slot < MAX_INVENTORY_ITEMS; slot++)
    {
        if (gItemID[playerid][slot] < 0 || gItemID[playerid][slot] > 100 ||
            gItemAmount[playerid][slot] < 0 || gItemAmount[playerid][slot] > 999)
        {
            new details[96];
            format(details, sizeof(details), "slot=%d item=%d amount=%d", slot, gItemID[playerid][slot], gItemAmount[playerid][slot]);
            BR_SecurityFlag(playerid, "INVALID_INVENTORY_STATE", details, 2);
            if (gItemAmount[playerid][slot] < 0 || gItemAmount[playerid][slot] > 999)
                gItemAmount[playerid][slot] = 0;
            if (gItemID[playerid][slot] < 0 || gItemID[playerid][slot] > 100)
                gItemID[playerid][slot] = 0;
            RefreshInventoryTextDraw(playerid);
        }
        if (gItemAmount[playerid][slot] == 0) gItemID[playerid][slot] = 0;
    }
    return 1;
}

stock BR_SecurityAuditPlayer(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    BR_SecurityCheckMoney(playerid);
    BR_SecurityCheckVitals(playerid);
    BR_SecurityCheckVehicle(playerid);
    BR_SecurityCheckInventory(playerid);
    gBRSecurityLastAudit[playerid] = gettime();
    return 1;
}

stock BR_SecurityAuditAll()
{
    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
        if (IsValidLoggedPlayer(playerid)) BR_SecurityAuditPlayer(playerid);
    return 1;
}

stock BR_SecurityShow(playerid, targetid)
{
    if (!IsValidLoggedPlayer(playerid) || gAdmin[playerid] < 8) return 0;
    if (targetid < 0 || targetid >= MAX_PLAYERS || !IsValidLoggedPlayer(targetid))
        return BR_UINotify(playerid, "Игрок не найден.", BR_UI_COLOR_RED);
    new name[MAX_PLAYER_NAME], body[512];
    GetPlayerName(targetid, name, sizeof(name));
    format(body, sizeof(body),
        "Игрок: %s (%d)\nАккаунт: %d\nНаблюдений: %d\nНесовпадений денег: %d\nАномалий скорости: %d\nПоследняя проверка: %d\nПоследнее нарушение: %d\n\nАвтоматические блокировки не применяются: решения принимает администрация.",
        name, targetid, gAccountID[targetid], gBRSecurityViolations[targetid],
        gBRSecurityMoneyMismatch[targetid], gBRSecuritySpeedWarnings[targetid],
        gBRSecurityLastAudit[targetid], gBRSecurityLastViolation[targetid]);
    ShowPlayerDialog(playerid, BR_SECURITY_REPORT_DIALOG, DIALOG_STYLE_MSGBOX, "BLINK SECURITY  /  ПРОФИЛЬ", body, "Закрыть", "");
    return 1;
}

stock BR_SecurityCommand(playerid, const cmd[], const args[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (!strcmp(cmd, "/security", true) || !strcmp(cmd, "/accheck", true))
    {
        new index, targetToken[16]; index = 0; GetToken(args, index, targetToken, sizeof(targetToken));
        if (!strlen(targetToken)) return SendClientMessage(playerid, COLOR_ORANGE, "Использование: /security [id]."), 1;
        return BR_SecurityShow(playerid, strval(targetToken));
    }
    if (!strcmp(cmd, "/mysecurity", true))
    {
        new message[128];
        format(message, sizeof(message), "Ваш профиль: %d наблюдений, %d несовпадений наличных.",
            gBRSecurityViolations[playerid], gBRSecurityMoneyMismatch[playerid]);
        return BR_UINotify(playerid, message, BR_UI_COLOR_TEXT), 1;
    }
    return 0;
}

stock BR_SecurityOnConnect(playerid)
{
    gBRSecurityViolations[playerid] = 0;
    gBRSecurityLastViolation[playerid] = 0;
    gBRSecurityLastCommand[playerid] = 0;
    gBRSecurityLastPosition[playerid] = 0;
    gBRSecurityMoneyMismatch[playerid] = 0;
    gBRSecuritySpeedWarnings[playerid] = 0;
    gBRSecurityLastAudit[playerid] = 0;
    gBRSecurityLastHealth[playerid] = 0;
    gBRSecurityLastX[playerid] = 0.0;
    gBRSecurityLastY[playerid] = 0.0;
    gBRSecurityLastZ[playerid] = 0.0;
    return 1;
}

stock BR_SecurityOnDisconnect(playerid)
{
    gBRSecurityLastCommand[playerid] = 0;
    return 1;
}
