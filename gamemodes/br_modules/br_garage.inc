#if defined _BLINK_BR_GARAGE_INC
    #endinput
#endif
#define _BLINK_BR_GARAGE_INC

/*
 * Blink Russia vehicle ownership extension.
 * Persistent mileage, parking, shared keys and secure driver access.
 * All world positions are read from the existing CRMP vehicle/map data.
 */
#define BR_GARAGE_KEY_SLOTS       (8)
#define BR_GARAGE_LIST_DIALOG     (5700)
#define BR_GARAGE_ACCESS_DIALOG   (5701)
#define BR_GARAGE_MAX_MILEAGE     (2000000000)
#define BR_GARAGE_SAVE_INTERVAL   (30000)

new gBRGarageKeys[MAX_PLAYERS][BR_GARAGE_KEY_SLOTS];
new gBRGarageKeyCount[MAX_PLAYERS];
new gBRGaragePendingVehicle[MAX_PLAYERS];
new gBRGaragePendingTarget[MAX_PLAYERS];
new bool:gBRGarageVehicleLocked[MAX_VEHICLES];
new bool:gBRGarageEngineForcedOff[MAX_VEHICLES];
new Float:gBRGarageLastX[MAX_VEHICLES];
new Float:gBRGarageLastY[MAX_VEHICLES];
new Float:gBRGarageLastZ[MAX_VEHICLES];
new Float:gBRGarageMileage[MAX_VEHICLES];
new gBRGarageLastSave[MAX_VEHICLES];
new bool:gBRGarageDistanceReady[MAX_VEHICLES];
new gBRGarageListVehicle[MAX_PLAYERS][10];
new gBRGarageListCount[MAX_PLAYERS];

forward BR_OnVehicleKeysLoaded(playerid, sessionToken);
forward BR_OnGarageListLoaded(playerid, sessionToken);
forward BR_OnGarageKeyInserted(playerid, sessionToken, targetid, vehicleDBID);

stock BR_GarageResetPlayer(playerid)
{
    gBRGarageKeyCount[playerid] = 0;
    gBRGaragePendingVehicle[playerid] = INVALID_VEHICLE_ID;
    gBRGaragePendingTarget[playerid] = INVALID_PLAYER_ID;
    gBRGarageListCount[playerid] = 0;
    for (new i = 0; i < BR_GARAGE_KEY_SLOTS; i++) gBRGarageKeys[playerid][i] = 0;
    for (new i = 0; i < 10; i++) gBRGarageListVehicle[playerid][i] = 0;
    return 1;
}

stock BR_GarageLoadKeys(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new query[192];
    mysql_format(g_SQL, query, sizeof(query),
        "SELECT `vehicle_id` FROM `br_vehicle_keys` WHERE `guest_account_id`=%d ORDER BY `created_at` DESC LIMIT %d",
        gAccountID[playerid], BR_GARAGE_KEY_SLOTS);
    mysql_tquery(g_SQL, query, "BR_OnVehicleKeysLoaded", "ii", playerid, gSessionToken[playerid]);
    return 1;
}

public BR_OnVehicleKeysLoaded(playerid, sessionToken)
{
    if (!IsValidLoggedPlayer(playerid) || gSessionToken[playerid] != sessionToken) return 1;
    gBRGarageKeyCount[playerid] = 0;
    new rows;
    cache_get_row_count(rows);
    for (new row = 0; row < rows && row < BR_GARAGE_KEY_SLOTS; row++)
    {
        cache_get_value_name_int(row, "vehicle_id", gBRGarageKeys[playerid][row]);
        if (gBRGarageKeys[playerid][row] > 0) gBRGarageKeyCount[playerid]++;
    }
    return 1;
}

stock bool:BR_GarageHasKey(playerid, vehicleid)
{
    if (!IsValidLoggedPlayer(playerid) || vehicleid <= 0 || vehicleid >= MAX_VEHICLES) return false;
    if (gVehicleOwnerAccount[vehicleid] == gAccountID[playerid]) return true;
    if (gVehicleOwnerDBID[vehicleid] <= 0) return false;
    for (new slot = 0; slot < gBRGarageKeyCount[playerid]; slot++)
        if (gBRGarageKeys[playerid][slot] == gVehicleOwnerDBID[vehicleid]) return true;
    return false;
}

stock BR_GarageFindKeySlot(playerid, vehicleDBID)
{
    for (new slot = 0; slot < gBRGarageKeyCount[playerid]; slot++)
        if (gBRGarageKeys[playerid][slot] == vehicleDBID) return slot;
    return -1;
}

stock BR_GarageAddKeyMemory(playerid, vehicleDBID)
{
    if (!IsValidLoggedPlayer(playerid) || vehicleDBID <= 0) return 0;
    if (BR_GarageFindKeySlot(playerid, vehicleDBID) != -1) return 1;
    if (gBRGarageKeyCount[playerid] >= BR_GARAGE_KEY_SLOTS) return 0;
    gBRGarageKeys[playerid][gBRGarageKeyCount[playerid]++] = vehicleDBID;
    return 1;
}

stock BR_GarageRemoveKeyMemory(playerid, vehicleDBID)
{
    new slot = BR_GarageFindKeySlot(playerid, vehicleDBID);
    if (slot == -1) return 0;
    for (new i = slot; i < gBRGarageKeyCount[playerid] - 1; i++)
        gBRGarageKeys[playerid][i] = gBRGarageKeys[playerid][i + 1];
    gBRGarageKeyCount[playerid]--;
    gBRGarageKeys[playerid][gBRGarageKeyCount[playerid]] = 0;
    return 1;
}

stock BR_GarageIsCurrentVehicle(playerid, &vehicleid)
{
    if (!IsValidLoggedPlayer(playerid) || !IsPlayerInAnyVehicle(playerid)) return 0;
    vehicleid = GetPlayerVehicleID(playerid);
    if (vehicleid <= 0 || vehicleid >= MAX_VEHICLES || !IsValidVehicle(vehicleid)) return 0;
    return 1;
}

stock BR_GarageCanOperate(playerid, vehicleid)
{
    if (!BR_GarageHasKey(playerid, vehicleid))
        return BR_UINotify(playerid, "У вас нет ключей от этого автомобиля.", BR_UI_COLOR_RED), 0;
    return 1;
}

stock BR_GaragePark(playerid)
{
    new vehicleid;
    if (!BR_GarageIsCurrentVehicle(playerid, vehicleid) || GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
        return BR_UINotify(playerid, "Чтобы припарковать машину, сядьте за руль.", BR_UI_COLOR_RED);
    if (gVehicleOwnerAccount[vehicleid] != gAccountID[playerid] || gVehicleOwnerDBID[vehicleid] <= 0)
        return BR_UINotify(playerid, "Припарковать можно только собственный личный транспорт.", BR_UI_COLOR_RED);
    new Float:x, Float:y, Float:z, Float:a, query[320];
    GetVehiclePos(vehicleid, x, y, z);
    GetVehicleZAngle(vehicleid, a);
    mysql_format(g_SQL, query, sizeof(query),
        "UPDATE `player_vehicles` SET `x`=%f,`y`=%f,`z`=%f,`a`=%f,`fuel`=%d,`mileage`=%d WHERE `id`=%d AND `account_id`=%d",
        x, y, z, a, floatround(gVehicleFuel[vehicleid]), floatround(gBRGarageMileage[vehicleid]),
        gVehicleOwnerDBID[vehicleid], gAccountID[playerid]);
    mysql_tquery(g_SQL, query);
    BR_UINotify(playerid, "Место парковки сохранено. Автомобиль останется на месте.", BR_UI_COLOR_GREEN);
    return 1;
}

stock BR_GarageToggleLock(playerid)
{
    new vehicleid;
    if (!BR_GarageIsCurrentVehicle(playerid, vehicleid))
        return BR_UINotify(playerid, "Вы должны находиться в автомобиле.", BR_UI_COLOR_RED);
    if (!BR_GarageCanOperate(playerid, vehicleid)) return 0;
    new engine, lights, alarm, doors, bonnet, boot, objective;
    GetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);
    doors = (doors == VEHICLE_PARAMS_ON) ? VEHICLE_PARAMS_OFF : VEHICLE_PARAMS_ON;
    SetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);
    gBRGarageVehicleLocked[vehicleid] = (doors == VEHICLE_PARAMS_ON);
    BR_UINotify(playerid, gBRGarageVehicleLocked[vehicleid] ? "Автомобиль закрыт." : "Автомобиль открыт.",
        gBRGarageVehicleLocked[vehicleid] ? BR_UI_COLOR_GOLD : BR_UI_COLOR_GREEN);
    return 1;
}

stock BR_GarageEngine(playerid)
{
    new vehicleid;
    if (!BR_GarageIsCurrentVehicle(playerid, vehicleid) || GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
        return BR_UINotify(playerid, "Управлять двигателем может только водитель.", BR_UI_COLOR_RED);
    if (!BR_GarageCanOperate(playerid, vehicleid)) return 0;
    new engine, lights, alarm, doors, bonnet, boot, objective;
    GetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);
    if (engine == VEHICLE_PARAMS_ON)
    {
        engine = VEHICLE_PARAMS_OFF;
        gBRGarageEngineForcedOff[vehicleid] = true;
    }
    else
    {
        if (!gVehicleFuelReady[vehicleid]) SetVehicleFuel(vehicleid, 100.0);
        if (gVehicleFuel[vehicleid] <= 0.0)
            return BR_UINotify(playerid, "В баке нет топлива.", BR_UI_COLOR_RED);
        engine = VEHICLE_PARAMS_ON;
        gBRGarageEngineForcedOff[vehicleid] = false;
    }
    SetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);
    BR_UINotify(playerid, engine == VEHICLE_PARAMS_ON ? "Двигатель запущен." : "Двигатель заглушён.", BR_UI_COLOR_GREEN);
    return 1;
}

stock BR_GarageShowOwned(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new query[256];
    mysql_format(g_SQL, query, sizeof(query),
        "SELECT `id`,`model`,`fuel`,`plate`,`mileage` FROM `player_vehicles` WHERE `account_id`=%d ORDER BY `id` ASC LIMIT 10",
        gAccountID[playerid]);
    mysql_tquery(g_SQL, query, "BR_OnGarageListLoaded", "ii", playerid, gSessionToken[playerid]);
    return 1;
}

public BR_OnGarageListLoaded(playerid, sessionToken)
{
    if (!IsValidLoggedPlayer(playerid) || gSessionToken[playerid] != sessionToken) return 1;
    new rows, body[1024], line[128], dbid, model, fuel, mileage, plate[16];
    cache_get_row_count(rows);
    gBRGarageListCount[playerid] = 0;
    body[0] = EOS;
    for (new row = 0; row < rows && row < 10; row++)
    {
        cache_get_value_name_int(row, "id", dbid);
        cache_get_value_name_int(row, "model", model);
        cache_get_value_name_int(row, "fuel", fuel);
        cache_get_value_name_int(row, "mileage", mileage);
        cache_get_value_name(row, "plate", plate, sizeof(plate));
        gBRGarageListVehicle[playerid][gBRGarageListCount[playerid]++] = dbid;
        if (!strlen(plate)) format(plate, sizeof(plate), "NO PLATE");
        format(line, sizeof(line), "ID %d  |  MODEL %d  |  FUEL %d%%  |  %d KM  |  %s\n", dbid, model, fuel, mileage, plate);
        if (strlen(body) + strlen(line) < sizeof(body)) strcat(body, line, sizeof(body));
    }
    if (!gBRGarageListCount[playerid]) format(body, sizeof(body), "У вас пока нет личного транспорта.");
    ShowPlayerDialog(playerid, BR_GARAGE_LIST_DIALOG, DIALOG_STYLE_LIST, "BLINK GARAGE  /  МОЙ ТРАНСПОРТ", body, "Обновить", "Закрыть");
    return 1;
}

stock BR_GarageGiveKey(playerid, targetid)
{
    new vehicleid;
    if (!BR_GarageIsCurrentVehicle(playerid, vehicleid) || GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
        return BR_UINotify(playerid, "Сядьте за руль автомобиля, для которого хотите выдать ключ.", BR_UI_COLOR_RED);
    if (gVehicleOwnerAccount[vehicleid] != gAccountID[playerid] || gVehicleOwnerDBID[vehicleid] <= 0)
        return BR_UINotify(playerid, "Вы не владелец этого автомобиля.", BR_UI_COLOR_RED);
    if (!IsValidLoggedPlayer(targetid) || targetid == playerid)
        return BR_UINotify(playerid, "Игрок не найден.", BR_UI_COLOR_RED);
    if (GetPlayerVirtualWorld(playerid) != GetPlayerVirtualWorld(targetid) ||
        GetPlayerInterior(playerid) != GetPlayerInterior(targetid))
        return BR_UINotify(playerid, "Игрок должен находиться рядом.", BR_UI_COLOR_RED);
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    if (GetPlayerDistanceFromPoint(targetid, x, y, z) > 5.0)
        return BR_UINotify(playerid, "Игрок находится слишком далеко.", BR_UI_COLOR_RED);
    if (BR_GarageFindKeySlot(targetid, gVehicleOwnerDBID[vehicleid]) != -1)
        return BR_UINotify(playerid, "У этого игрока уже есть ключи.", BR_UI_COLOR_GOLD);
    if (gBRGarageKeyCount[targetid] >= BR_GARAGE_KEY_SLOTS)
        return BR_UINotify(playerid, "У игрока максимальное количество комплектов ключей.", BR_UI_COLOR_RED);
    new query[256];
    mysql_format(g_SQL, query, sizeof(query),
        "INSERT IGNORE INTO `br_vehicle_keys` (`vehicle_id`,`owner_account_id`,`guest_account_id`) VALUES (%d,%d,%d)",
        gVehicleOwnerDBID[vehicleid], gAccountID[playerid], gAccountID[targetid]);
    mysql_tquery(g_SQL, query, "BR_OnGarageKeyInserted", "iiii", playerid, gSessionToken[playerid], targetid, gVehicleOwnerDBID[vehicleid]);
    return 1;
}

public BR_OnGarageKeyInserted(playerid, sessionToken, targetid, vehicleDBID)
{
    if (!IsValidLoggedPlayer(playerid) || gSessionToken[playerid] != sessionToken) return 1;
    if (IsValidLoggedPlayer(targetid) && BR_GarageAddKeyMemory(targetid, vehicleDBID))
    {
        BR_UINotify(playerid, "Ключи выданы игроку.", BR_UI_COLOR_GREEN);
        BR_UINotify(targetid, "Вам выдали ключ от личного автомобиля.", BR_UI_COLOR_GREEN);
    }
    return 1;
}

stock BR_GarageRemoveKey(playerid, targetid)
{
    new vehicleid;
    if (!BR_GarageIsCurrentVehicle(playerid, vehicleid) || GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
        return BR_UINotify(playerid, "Сядьте за руль нужного автомобиля.", BR_UI_COLOR_RED);
    if (gVehicleOwnerAccount[vehicleid] != gAccountID[playerid] || gVehicleOwnerDBID[vehicleid] <= 0)
        return BR_UINotify(playerid, "Вы не владелец этого автомобиля.", BR_UI_COLOR_RED);
    if (!IsValidLoggedPlayer(targetid)) return BR_UINotify(playerid, "Игрок не найден.", BR_UI_COLOR_RED);
    new query[192];
    mysql_format(g_SQL, query, sizeof(query),
        "DELETE FROM `br_vehicle_keys` WHERE `vehicle_id`=%d AND `owner_account_id`=%d AND `guest_account_id`=%d",
        gVehicleOwnerDBID[vehicleid], gAccountID[playerid], gAccountID[targetid]);
    mysql_tquery(g_SQL, query);
    BR_GarageRemoveKeyMemory(targetid, gVehicleOwnerDBID[vehicleid]);
    BR_UINotify(playerid, "Доступ к автомобилю отозван.", BR_UI_COLOR_GREEN);
    BR_UINotify(targetid, "Владелец отозвал ваши ключи от автомобиля.", BR_UI_COLOR_RED);
    return 1;
}

stock BR_GarageRecordMileage()
{
    new now = GetTickCount();
    for (new vehicleid = 1; vehicleid < MAX_VEHICLES; vehicleid++)
    {
        if (gVehicleOwnerDBID[vehicleid] <= 0 || !IsValidVehicle(vehicleid)) continue;
        new Float:x, Float:y, Float:z;
        GetVehiclePos(vehicleid, x, y, z);
        if (gBRGarageDistanceReady[vehicleid])
        {
            new Float:dx = x - gBRGarageLastX[vehicleid];
            new Float:dy = y - gBRGarageLastY[vehicleid];
            new Float:dz = z - gBRGarageLastZ[vehicleid];
            new Float:distance = floatsqroot(dx * dx + dy * dy + dz * dz);
            if (distance > 0.2 && distance < 250.0)
                gBRGarageMileage[vehicleid] += distance / 1000.0;
        }
        gBRGarageLastX[vehicleid] = x;
        gBRGarageLastY[vehicleid] = y;
        gBRGarageLastZ[vehicleid] = z;
        gBRGarageDistanceReady[vehicleid] = true;
        if (now - gBRGarageLastSave[vehicleid] >= BR_GARAGE_SAVE_INTERVAL)
        {
            gBRGarageLastSave[vehicleid] = now;
            new query[160];
            mysql_format(g_SQL, query, sizeof(query), "UPDATE `player_vehicles` SET `mileage`=%d WHERE `id`=%d",
                floatround(gBRGarageMileage[vehicleid]), gVehicleOwnerDBID[vehicleid]);
            mysql_tquery(g_SQL, query);
        }
    }
    return 1;
}

stock BR_GarageOnVehicleSpawn(vehicleid)
{
    if (vehicleid <= 0 || vehicleid >= MAX_VEHICLES) return 0;
    gBRGarageVehicleLocked[vehicleid] = false;
    gBRGarageEngineForcedOff[vehicleid] = false;
    gBRGarageDistanceReady[vehicleid] = false;
    gBRGarageLastSave[vehicleid] = GetTickCount();
    gBRGarageMileage[vehicleid] = 0.0;
    return 1;
}

stock BR_GarageOnEnter(playerid, vehicleid)
{
    if (!IsValidLoggedPlayer(playerid) || vehicleid <= 0 || vehicleid >= MAX_VEHICLES) return 0;
    if (gVehicleOwnerDBID[vehicleid] <= 0) return 1;
    if (!BR_GarageHasKey(playerid, vehicleid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
    {
        RemovePlayerFromVehicle(playerid);
        BR_UINotify(playerid, "Это личный транспорт. Вам нужны ключи владельца.", BR_UI_COLOR_RED);
        return 0;
    }
    if (GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
    {
        new query[160];
        mysql_format(g_SQL, query, sizeof(query), "SELECT `mileage` FROM `player_vehicles` WHERE `id`=%d LIMIT 1", gVehicleOwnerDBID[vehicleid]);
        mysql_tquery(g_SQL, query);
    }
    return 1;
}

stock BR_GarageCommand(playerid, const cmd[], const args[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (!strcmp(cmd, "/mycars", true) || !strcmp(cmd, "/garage", true)) return BR_GarageShowOwned(playerid);
    if (!strcmp(cmd, "/vpark", true)) return BR_GaragePark(playerid);
    if (!strcmp(cmd, "/vlock", true)) return BR_GarageToggleLock(playerid);
    if (!strcmp(cmd, "/vengine", true)) return BR_GarageEngine(playerid);
    if (!strcmp(cmd, "/keygive", true) || !strcmp(cmd, "/keyremove", true))
    {
        new index, targetToken[16]; index = 0;
        GetToken(args, index, targetToken, sizeof(targetToken));
        if (!strlen(targetToken))
            return SendClientMessage(playerid, COLOR_ORANGE, "Использование: /keygive [id] или /keyremove [id]."), 1;
        if (!strcmp(cmd, "/keygive", true)) return BR_GarageGiveKey(playerid, strval(targetToken));
        return BR_GarageRemoveKey(playerid, strval(targetToken));
    }
    if (!strcmp(cmd, "/vinfo", true))
    {
        new vehicleid;
        if (!BR_GarageIsCurrentVehicle(playerid, vehicleid)) return BR_UINotify(playerid, "Вы не в автомобиле.", BR_UI_COLOR_RED);
        new model = GetVehicleModel(vehicleid), Float:health, line[144];
        GetVehicleHealth(vehicleid, health);
        format(line, sizeof(line), "Модель %d | Топливо %.0f%% | Пробег %.1f км | Состояние %.0f%%",
            model, gVehicleFuel[vehicleid], gBRGarageMileage[vehicleid], health / 10.0);
        return BR_UINotify(playerid, line, BR_UI_COLOR_TEXT), 1;
    }
    if (!strcmp(cmd, "/keylist", true))
    {
        new body[512], line[64]; body[0] = EOS;
        for (new i = 0; i < gBRGarageKeyCount[playerid]; i++)
        {
            format(line, sizeof(line), "Комплект ключей: ID транспорта %d\n", gBRGarageKeys[playerid][i]);
            if (strlen(body) + strlen(line) < sizeof(body)) strcat(body, line, sizeof(body));
        }
        if (!strlen(body)) format(body, sizeof(body), "У вас нет чужих комплектов ключей.");
        ShowPlayerDialog(playerid, BR_GARAGE_ACCESS_DIALOG, DIALOG_STYLE_MSGBOX, "BLINK GARAGE  /  КЛЮЧИ", body, "Закрыть", "");
        return 1;
    }
    return 0;
}

stock BR_GarageOnConnect(playerid) { return BR_GarageResetPlayer(playerid); }
stock BR_GarageOnLogin(playerid) { return BR_GarageLoadKeys(playerid); }
stock BR_GarageOnDisconnect(playerid)
{
    for (new targetid = 0; targetid < MAX_PLAYERS; targetid++)
        if (gBRGaragePendingTarget[targetid] == playerid) gBRGaragePendingTarget[targetid] = INVALID_PLAYER_ID;
    return BR_GarageResetPlayer(playerid);
}
