#if defined _BLINK_BR_VEHICLE_CONTROL_INC
    #endinput
#endif
#define _BLINK_BR_VEHICLE_CONTROL_INC

/* Driver-only vehicle controls. The client may request these actions, but the
 * server validates player state and applies every change authoritatively. */
#define BR_VEHICLE_ACTION_ENGINE      (1)
#define BR_VEHICLE_ACTION_LIGHTS      (2)
#define BR_VEHICLE_ACTION_LOCK        (3)
#define BR_VEHICLE_ACTION_LEFT        (4)
#define BR_VEHICLE_ACTION_RIGHT       (5)
#define BR_VEHICLE_ACTION_HAZARD      (6)
#define BR_VEHICLE_ACTION_SIGNAL_OFF  (7)
#define BR_VEHICLE_ACTION_NITRO       (8)

stock bool:BR_IsDriverOfVehicle(playerid, &vehicleid)
{
    vehicleid = INVALID_VEHICLE_ID;
    if (!IsValidLoggedPlayer(playerid)) return false;
    if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return false;
    vehicleid = GetPlayerVehicleID(playerid);
    if (vehicleid <= 0 || vehicleid >= MAX_VEHICLES || !IsValidVehicle(vehicleid)) return false;
    return true;
}

stock BR_VehicleNotify(playerid, const message[], color)
{
    SendClientMessage(playerid, color, message);
    BR_UINotify(playerid, message, color);
    return 1;
}

stock BR_VehicleToggleEngine(playerid, vehicleid)
{
    new engine, lights, alarm, doors, bonnet, boot, objective;
    GetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);
    if (engine == VEHICLE_PARAMS_ON)
    {
        engine = VEHICLE_PARAMS_OFF;
        SetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);
        return BR_VehicleNotify(playerid, "Двигатель заглушён.", BR_UI_COLOR_GOLD);
    }
    if (!gVehicleFuelReady[vehicleid]) SetVehicleFuel(vehicleid, 100.0);
    if (gVehicleFuel[vehicleid] <= 0.0)
        return BR_VehicleNotify(playerid, "Нет топлива. Заправьте автомобиль.", BR_UI_COLOR_RED);
    engine = VEHICLE_PARAMS_ON;
    SetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);
    return BR_VehicleNotify(playerid, "Двигатель запущен.", BR_UI_COLOR_GREEN);
}

stock BR_VehicleToggleLights(playerid, vehicleid)
{
    new engine, lights, alarm, doors, bonnet, boot, objective;
    GetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);
    lights = (lights == VEHICLE_PARAMS_ON) ? VEHICLE_PARAMS_OFF : VEHICLE_PARAMS_ON;
    SetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);
    if (lights == VEHICLE_PARAMS_ON) return BR_VehicleNotify(playerid, "Фары включены.", BR_UI_COLOR_GREEN);
    return BR_VehicleNotify(playerid, "Фары выключены.", BR_UI_COLOR_GOLD);
}

stock BR_VehicleToggleLock(playerid, vehicleid)
{
    new engine, lights, alarm, doors, bonnet, boot, objective;
    GetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);
    doors = (doors == VEHICLE_PARAMS_ON) ? VEHICLE_PARAMS_OFF : VEHICLE_PARAMS_ON;
    SetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);
    if (doors == VEHICLE_PARAMS_ON) return BR_VehicleNotify(playerid, "Двери автомобиля заблокированы.", BR_UI_COLOR_GREEN);
    return BR_VehicleNotify(playerid, "Двери автомобиля разблокированы.", BR_UI_COLOR_GOLD);
}

stock BR_VehicleToggleNitro(playerid, vehicleid)
{
    if (gVehicleOwnerAccount[vehicleid] != gAccountID[playerid])
        return BR_VehicleNotify(playerid, "Нитро можно устанавливать только на личный транспорт.", BR_UI_COLOR_RED);
    if (!gVehicleNitro[vehicleid])
    {
        if (GetPlayerMoney(playerid) < 5000)
            return BR_VehicleNotify(playerid, "Установка нитро стоит $5 000.", BR_UI_COLOR_RED);
        if (!RemovePlayerCash(playerid, 5000)) return 0;
        AddVehicleComponent(vehicleid, 1010);
        gVehicleNitro[vehicleid] = true;
        SaveCharacter(playerid);
        new query[160];
        mysql_format(g_SQL, query, sizeof(query), "UPDATE `player_vehicles` SET `nitro`=1 WHERE `id`=%d AND `account_id`=%d",
            gVehicleOwnerDBID[vehicleid], gAccountID[playerid]);
        mysql_tquery(g_SQL, query);
        return BR_VehicleNotify(playerid, "Система нитро установлена.", BR_UI_COLOR_GREEN);
    }
    RemoveVehicleComponent(vehicleid, 1010);
    gVehicleNitro[vehicleid] = false;
    new query[160];
    mysql_format(g_SQL, query, sizeof(query), "UPDATE `player_vehicles` SET `nitro`=0 WHERE `id`=%d AND `account_id`=%d",
        gVehicleOwnerDBID[vehicleid], gAccountID[playerid]);
    mysql_tquery(g_SQL, query);
    return BR_VehicleNotify(playerid, "Система нитро отключена.", BR_UI_COLOR_GOLD);
}

stock BR_VehicleAction(playerid, action)
{
    new vehicleid;
    if (!BR_IsDriverOfVehicle(playerid, vehicleid))
        return BR_UINotify(playerid, "Действие доступно только водителю.", BR_UI_COLOR_RED);

    switch (action)
    {
        case BR_VEHICLE_ACTION_ENGINE: return BR_VehicleToggleEngine(playerid, vehicleid);
        case BR_VEHICLE_ACTION_LIGHTS: return BR_VehicleToggleLights(playerid, vehicleid);
        case BR_VEHICLE_ACTION_LOCK: return BR_VehicleToggleLock(playerid, vehicleid);
        case BR_VEHICLE_ACTION_LEFT: return SetPlayerVehicleTurnSignal(playerid, TURN_SIGNAL_LEFT);
        case BR_VEHICLE_ACTION_RIGHT: return SetPlayerVehicleTurnSignal(playerid, TURN_SIGNAL_RIGHT);
        case BR_VEHICLE_ACTION_HAZARD: return SetPlayerVehicleTurnSignal(playerid, TURN_SIGNAL_HAZARD);
        case BR_VEHICLE_ACTION_SIGNAL_OFF: return SetPlayerVehicleTurnSignal(playerid, TURN_SIGNAL_NONE);
        case BR_VEHICLE_ACTION_NITRO: return BR_VehicleToggleNitro(playerid, vehicleid);
    }
    return 0;
}

stock BR_VehicleClearState(vehicleid)
{
    if (vehicleid <= 0 || vehicleid >= MAX_VEHICLES) return 0;
    gVehicleNitro[vehicleid] = false;
    gVehicleFuelSeconds[vehicleid] = 0;
    return 1;
}

stock BR_VehicleOnPlayerStateChange(playerid, newstate, oldstate)
{
    if (newstate == PLAYER_STATE_DRIVER && IsValidLoggedPlayer(playerid))
    {
        new vehicleid = GetPlayerVehicleID(playerid);
        if (vehicleid > 0 && vehicleid < MAX_VEHICLES)
        {
            BR_UIRefreshVehicle(playerid);
            new message[96];
            format(message, sizeof(message), "Автомобиль готов к управлению. Откройте панель: /carui");
            BR_UINotify(playerid, message, BR_UI_COLOR_TEXT);
        }
    }
    if (oldstate == PLAYER_STATE_DRIVER && newstate != PLAYER_STATE_DRIVER)
    {
        if (gBRUIScreen[playerid] == BR_SCREEN_VEHICLE) BR_UIHidePanel(playerid);
    }
    return 1;
}

stock BR_VehicleCommand(playerid, const cmd[], const args[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (!strcmp(cmd, "/carengine", true)) return BR_VehicleAction(playerid, BR_VEHICLE_ACTION_ENGINE);
    if (!strcmp(cmd, "/carlights", true)) return BR_VehicleAction(playerid, BR_VEHICLE_ACTION_LIGHTS);
    if (!strcmp(cmd, "/carlock", true)) return BR_VehicleAction(playerid, BR_VEHICLE_ACTION_LOCK);
    if (!strcmp(cmd, "/nitro", true)) return BR_VehicleAction(playerid, BR_VEHICLE_ACTION_NITRO);
    if (!strcmp(cmd, "/turn", true))
    {
        if (!strlen(args))
            return SendClientMessage(playerid, COLOR_ORANGE, "Использование: /turn [left/right/hazard/off]"), 1;
        if (!strcmp(args, "left", true)) return BR_VehicleAction(playerid, BR_VEHICLE_ACTION_LEFT);
        if (!strcmp(args, "right", true)) return BR_VehicleAction(playerid, BR_VEHICLE_ACTION_RIGHT);
        if (!strcmp(args, "hazard", true)) return BR_VehicleAction(playerid, BR_VEHICLE_ACTION_HAZARD);
        if (!strcmp(args, "off", true)) return BR_VehicleAction(playerid, BR_VEHICLE_ACTION_SIGNAL_OFF);
        return SendClientMessage(playerid, COLOR_RED, "Неизвестный режим поворотников."), 1;
    }
    return 0;
}
