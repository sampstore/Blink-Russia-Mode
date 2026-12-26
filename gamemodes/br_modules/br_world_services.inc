#if defined _BLINK_BR_WORLD_SERVICES_INC
    #endinput
#endif
#define _BLINK_BR_WORLD_SERVICES_INC

/*
 * CRMP map service registry. No Los Santos coordinates are hard-coded.
 * Administrators place services in-game; records persist in MySQL.
 */
#define BR_WORLD_MAX_POINTS      (120)
#define BR_WORLD_NAME_LENGTH     (40)
#define BR_WORLD_TYPE_ATM        (1)
#define BR_WORLD_TYPE_GAS        (2)
#define BR_WORLD_TYPE_REPAIR     (3)
#define BR_WORLD_TYPE_HOSPITAL   (4)
#define BR_WORLD_TYPE_DMV        (5)
#define BR_WORLD_TYPE_SHOP       (6)
#define BR_WORLD_TYPE_POLICE     (7)
#define BR_WORLD_TYPE_WORKBENCH  (8)
#define BR_WORLD_TYPE_FISHING    (9)
#define BR_WORLD_TYPE_FISH_MARKET (10)
#define BR_WORLD_ATM_RANGE       (4.0)
#define BR_WORLD_SERVICE_RANGE   (5.0)
#define BR_WORLD_FUEL_PRICE      (18)
#define BR_WORLD_REPAIR_PRICE    (650)
#define BR_WORLD_HEAL_PRICE      (350)
#define BR_WORLD_CAR_LICENSE     (12000)
#define BR_WORLD_WEAPON_LICENSE  (18000)

new gBRWorldCount;
new gBRWorldDBID[BR_WORLD_MAX_POINTS];
new gBRWorldType[BR_WORLD_MAX_POINTS];
new gBRWorldName[BR_WORLD_MAX_POINTS][BR_WORLD_NAME_LENGTH];
new Float:gBRWorldX[BR_WORLD_MAX_POINTS];
new Float:gBRWorldY[BR_WORLD_MAX_POINTS];
new Float:gBRWorldZ[BR_WORLD_MAX_POINTS];
new gBRWorldInterior[BR_WORLD_MAX_POINTS];
new gBRWorldVW[BR_WORLD_MAX_POINTS];
new bool:gBRWorldActive[BR_WORLD_MAX_POINTS];
new Text3D:gBRWorldLabel[BR_WORLD_MAX_POINTS];
new bool:gBRWorldLabelReady[BR_WORLD_MAX_POINTS];
new gBRWorldPendingService[MAX_PLAYERS];
new gBRWorldLastService[MAX_PLAYERS];

forward BR_OnWorldPointsLoaded();

stock BR_WorldTypeName(typeid, output[], outputSize)
{
    switch (typeid)
    {
        case BR_WORLD_TYPE_ATM: format(output, outputSize, "БАНКОМАТ");
        case BR_WORLD_TYPE_GAS: format(output, outputSize, "АЗС");
        case BR_WORLD_TYPE_REPAIR: format(output, outputSize, "СТО");
        case BR_WORLD_TYPE_HOSPITAL: format(output, outputSize, "БОЛЬНИЦА");
        case BR_WORLD_TYPE_DMV: format(output, outputSize, "АВТОШКОЛА");
        case BR_WORLD_TYPE_SHOP: format(output, outputSize, "МАГАЗИН");
        case BR_WORLD_TYPE_POLICE: format(output, outputSize, "ПОЛИЦИЯ");
        case BR_WORLD_TYPE_WORKBENCH: format(output, outputSize, "МАСТЕРСКАЯ");
        case BR_WORLD_TYPE_FISHING: format(output, outputSize, "РЫБАЛКА");
        case BR_WORLD_TYPE_FISH_MARKET: format(output, outputSize, "РЫБНЫЙ РЫНОК");
        default: format(output, outputSize, "НЕИЗВЕСТНО");
    }
    return 1;
}

stock BR_WorldClearLabels()
{
    for (new i = 0; i < BR_WORLD_MAX_POINTS; i++)
    {
        if (gBRWorldLabelReady[i])
        {
            Delete3DTextLabel(gBRWorldLabel[i]);
            gBRWorldLabelReady[i] = false;
        }
    }
    return 1;
}

stock BR_WorldCreateLabel(index)
{
    if (index < 0 || index >= gBRWorldCount || !gBRWorldActive[index]) return 0;
    if (gBRWorldLabelReady[index]) Delete3DTextLabel(gBRWorldLabel[index]);
    new typeName[24], label[96];
    BR_WorldTypeName(gBRWorldType[index], typeName, sizeof(typeName));
    format(label, sizeof(label), "{E32645}%s\n{FFFFFF}%s\n{AAB5C4}/usepoint", typeName, gBRWorldName[index]);
    gBRWorldLabel[index] = Create3DTextLabel(label, COLOR_WHITE,
        gBRWorldX[index], gBRWorldY[index], gBRWorldZ[index] + 0.6, 12.0,
        gBRWorldVW[index], 1);
    gBRWorldLabelReady[index] = true;
    return 1;
}

stock BR_WorldInit()
{
    gBRWorldCount = 0;
    BR_WorldClearLabels();
    mysql_tquery(g_SQL,
        "SELECT `id`,`kind`,`name`,`x`,`y`,`z`,`interior`,`virtual_world`,`active` FROM `br_world_points` WHERE `active`=1 AND `kind`>0 ORDER BY `id` ASC LIMIT 120",
        "BR_OnWorldPointsLoaded");
    return 1;
}

public BR_OnWorldPointsLoaded()
{
    new rows;
    cache_get_row_count(rows);
    gBRWorldCount = 0;
    for (new row = 0; row < rows && row < BR_WORLD_MAX_POINTS; row++)
    {
        new index = gBRWorldCount++;
        cache_get_value_name_int(row, "id", gBRWorldDBID[index]);
        cache_get_value_name_int(row, "kind", gBRWorldType[index]);
        cache_get_value_name(row, "name", gBRWorldName[index], BR_WORLD_NAME_LENGTH);
        cache_get_value_name_float(row, "x", gBRWorldX[index]);
        cache_get_value_name_float(row, "y", gBRWorldY[index]);
        cache_get_value_name_float(row, "z", gBRWorldZ[index]);
        cache_get_value_name_int(row, "interior", gBRWorldInterior[index]);
        cache_get_value_name_int(row, "virtual_world", gBRWorldVW[index]);
        cache_get_value_name_int(row, "active", gBRWorldActive[index]);
        BR_WorldCreateLabel(index);
    }
    printf("[Blink Russia] Loaded %d CRMP map service points.", gBRWorldCount);
    return 1;
}

stock BR_WorldFindNearest(playerid, typeid, Float:range)
{
    if (!IsValidLoggedPlayer(playerid)) return -1;
    new best = -1;
    new Float:bestDistance = range;
    for (new i = 0; i < gBRWorldCount; i++)
    {
        if (!gBRWorldActive[i] || (typeid != 0 && gBRWorldType[i] != typeid)) continue;
        if (GetPlayerInterior(playerid) != gBRWorldInterior[i] ||
            GetPlayerVirtualWorld(playerid) != gBRWorldVW[i]) continue;
        new Float:distance = GetPlayerDistanceFromPoint(playerid, gBRWorldX[i], gBRWorldY[i], gBRWorldZ[i]);
        if (distance <= bestDistance)
        {
            bestDistance = distance;
            best = i;
        }
    }
    return best;
}

stock BR_WorldSetPoint(playerid, typeid, const name[])
{
    if (!IsValidLoggedPlayer(playerid) || gAdmin[playerid] < 1)
        return BR_UINotify(playerid, "Требуется администратор 1-го уровня.", BR_UI_COLOR_RED);
    if (typeid < BR_WORLD_TYPE_ATM || typeid > BR_WORLD_TYPE_FISH_MARKET || !strlen(name))
        return BR_UINotify(playerid, "Тип точки 1-10 и непустое название обязательны.", BR_UI_COLOR_RED);
    if (strlen(name) >= BR_WORLD_NAME_LENGTH)
        return BR_UINotify(playerid, "Слишком длинное название точки.", BR_UI_COLOR_RED);
    new Float:x, Float:y, Float:z, query[384];
    GetPlayerPos(playerid, x, y, z);
    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO `br_world_points` (`kind`,`name`,`x`,`y`,`z`,`interior`,`virtual_world`,`active`) VALUES (%d,'%e',%f,%f,%f,%d,%d,1)",
        typeid, name, x, y, z, GetPlayerInterior(playerid), GetPlayerVirtualWorld(playerid));
    mysql_tquery(g_SQL, query);
    BR_UINotify(playerid, "Точка отправлена в MySQL. Выполните /worldreload после обновления.", BR_UI_COLOR_GREEN);
    return 1;
}

stock BR_WorldDeletePoint(playerid, pointDBID)
{
    if (!IsValidLoggedPlayer(playerid) || gAdmin[playerid] < 1) return 0;
    if (pointDBID <= 0) return 0;
    new query[160];
    mysql_format(g_SQL, query, sizeof(query), "UPDATE `br_world_points` SET `active`=0 WHERE `id`=%d", pointDBID);
    mysql_tquery(g_SQL, query);
    BR_UINotify(playerid, "Точка отключена в базе. Обновите список через /worldreload.", BR_UI_COLOR_GREEN);
    return 1;
}

stock BR_WorldList(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new body[1800], line[128], typeName[24];
    body[0] = EOS;
    for (new i = 0; i < gBRWorldCount; i++)
    {
        BR_WorldTypeName(gBRWorldType[i], typeName, sizeof(typeName));
        format(line, sizeof(line), "#%d | %s | %s | INT %d | VW %d\n",
            gBRWorldDBID[i], typeName, gBRWorldName[i], gBRWorldInterior[i], gBRWorldVW[i]);
        if (strlen(body) + strlen(line) < sizeof(body)) strcat(body, line, sizeof(body));
    }
    if (!strlen(body)) format(body, sizeof(body), "На карте пока не настроено ни одной сервисной точки.");
    ShowPlayerDialog(playerid, 5800, DIALOG_STYLE_MSGBOX, "BLINK MAP  /  ТОЧКИ СЕРВИСА", body, "Закрыть", "");
    return 1;
}

stock BR_WorldUseATM(playerid)
{
    new point = BR_WorldFindNearest(playerid, BR_WORLD_TYPE_ATM, BR_WORLD_ATM_RANGE);
    if (point == -1) return BR_UINotify(playerid, "Рядом нет банкомата.", BR_UI_COLOR_RED);
    return BR_BankRequest(playerid, 1);
}

stock BR_WorldRefuel(playerid, amount)
{
    new point = BR_WorldFindNearest(playerid, BR_WORLD_TYPE_GAS, BR_WORLD_SERVICE_RANGE);
    if (point == -1) return BR_UINotify(playerid, "Подъедьте ближе к колонке АЗС.", BR_UI_COLOR_RED);
    if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER || !IsPlayerInAnyVehicle(playerid))
        return BR_UINotify(playerid, "Заправка доступна водителю автомобиля.", BR_UI_COLOR_RED);
    new vehicleid = GetPlayerVehicleID(playerid);
    if (vehicleid <= 0 || vehicleid >= MAX_VEHICLES) return 0;
    if (amount < 1 || amount > 100) return BR_UINotify(playerid, "Укажите от 1 до 100 литров.", BR_UI_COLOR_RED);
    if (!gVehicleFuelReady[vehicleid]) SetVehicleFuel(vehicleid, 100.0);
    new Float:missing = 100.0 - gVehicleFuel[vehicleid];
    if (missing < 0.5) return BR_UINotify(playerid, "Бак уже заполнен.", BR_UI_COLOR_GOLD);
    new litres = amount;
    if (float(litres) > missing) litres = floatround(missing, floatround_floor);
    if (litres < 1) litres = 1;
    new cost = litres * BR_WORLD_FUEL_PRICE;
    if (GetPlayerMoney(playerid) < cost)
        return BR_UINotify(playerid, "Недостаточно наличных для заправки.", BR_UI_COLOR_RED);
    if (!RemovePlayerCash(playerid, cost)) return 0;
    gVehicleFuel[vehicleid] += float(litres);
    if (gVehicleFuel[vehicleid] > 100.0) gVehicleFuel[vehicleid] = 100.0;
    SaveCharacter(playerid);
    new message[96];
    format(message, sizeof(message), "Заправлено %d л. Стоимость: $%d. Топливо: %.0f%%.", litres, cost, gVehicleFuel[vehicleid]);
    BR_UINotify(playerid, message, BR_UI_COLOR_GREEN);
    BR_QuestProgress(playerid, BR_QUEST_EVENT_DRIVE, 1);
    return 1;
}

stock BR_WorldRepair(playerid)
{
    new point = BR_WorldFindNearest(playerid, BR_WORLD_TYPE_REPAIR, BR_WORLD_SERVICE_RANGE);
    if (point == -1) return BR_UINotify(playerid, "Подъедьте к СТО.", BR_UI_COLOR_RED);
    if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER || !IsPlayerInAnyVehicle(playerid))
        return BR_UINotify(playerid, "На ремонт нужно поставить автомобиль.", BR_UI_COLOR_RED);
    new vehicleid = GetPlayerVehicleID(playerid), Float:health;
    GetVehicleHealth(vehicleid, health);
    if (health >= 995.0) return BR_UINotify(playerid, "Автомобиль не нуждается в ремонте.", BR_UI_COLOR_GOLD);
    if (!BR_GarageHasKey(playerid, vehicleid)) return BR_UINotify(playerid, "У вас нет ключей от автомобиля.", BR_UI_COLOR_RED);
    if (!RemovePlayerCash(playerid, BR_WORLD_REPAIR_PRICE))
        return BR_UINotify(playerid, "Ремонт стоит $650. Недостаточно денег.", BR_UI_COLOR_RED);
    RepairVehicle(vehicleid);
    SetVehicleHealth(vehicleid, 1000.0);
    SaveCharacter(playerid);
    BR_UINotify(playerid, "Автомобиль отремонтирован. Списано $650.", BR_UI_COLOR_GREEN);
    return 1;
}

stock BR_WorldHeal(playerid)
{
    new point = BR_WorldFindNearest(playerid, BR_WORLD_TYPE_HOSPITAL, BR_WORLD_SERVICE_RANGE);
    if (point == -1) return BR_UINotify(playerid, "Обратитесь в медицинское учреждение.", BR_UI_COLOR_RED);
    new Float:health;
    GetPlayerHealth(playerid, health);
    if (health >= 99.0) return BR_UINotify(playerid, "Медицинская помощь не требуется.", BR_UI_COLOR_GOLD);
    if (!RemovePlayerCash(playerid, BR_WORLD_HEAL_PRICE))
        return BR_UINotify(playerid, "Осмотр и лечение стоят $350.", BR_UI_COLOR_RED);
    SetPlayerHealth(playerid, 100.0);
    SetPlayerArmour(playerid, 0.0);
    SaveCharacter(playerid);
    BR_UINotify(playerid, "Вы прошли лечение. Списано $350.", BR_UI_COLOR_GREEN);
    return 1;
}

stock BR_WorldBuyLicense(playerid, bool:weapon)
{
    new point = BR_WorldFindNearest(playerid, BR_WORLD_TYPE_DMV, BR_WORLD_SERVICE_RANGE);
    if (point == -1) return BR_UINotify(playerid, "Для получения лицензии посетите автошколу.", BR_UI_COLOR_RED);
    if (weapon)
    {
        if (gWeaponLicense[playerid]) return BR_UINotify(playerid, "Лицензия на оружие уже есть.", BR_UI_COLOR_GOLD);
        if (!RemovePlayerCash(playerid, BR_WORLD_WEAPON_LICENSE)) return BR_UINotify(playerid, "Лицензия стоит $18 000.", BR_UI_COLOR_RED);
        gWeaponLicense[playerid] = 1;
    }
    else
    {
        if (gCarLicense[playerid]) return BR_UINotify(playerid, "Водительское удостоверение уже есть.", BR_UI_COLOR_GOLD);
        if (!RemovePlayerCash(playerid, BR_WORLD_CAR_LICENSE)) return BR_UINotify(playerid, "Обучение и экзамен стоят $12 000.", BR_UI_COLOR_RED);
        gCarLicense[playerid] = 1;
    }
    SaveCharacter(playerid);
    BR_UIRefreshIdentity(playerid);
    return BR_UINotify(playerid, weapon ? "Лицензия на оружие выдана." : "Водительское удостоверение выдано.", BR_UI_COLOR_GREEN);
}

stock BR_WorldOpenShop(playerid)
{
    new point = BR_WorldFindNearest(playerid, BR_WORLD_TYPE_SHOP, BR_WORLD_SERVICE_RANGE);
    if (point == -1) return BR_UINotify(playerid, "Рядом нет продуктового магазина.", BR_UI_COLOR_RED);
    return BR_ShopOpen(playerid);
}

stock BR_WorldCommand(playerid, const cmd[], const args[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (!strcmp(cmd, "/brpointset", true))
    {
        new index, typeToken[16], name[BR_WORLD_NAME_LENGTH]; index = 0;
        GetToken(args, index, typeToken, sizeof(typeToken));
        GetRemaining(args, index, name, sizeof(name));
        if (!strlen(typeToken) || !strlen(name))
            return SendClientMessage(playerid, COLOR_ORANGE, "/brpointset [1-10] [название точки]"), 1;
        return BR_WorldSetPoint(playerid, strval(typeToken), name);
    }
    if (!strcmp(cmd, "/brpointdel", true))
    {
        new index, idToken[16]; index = 0; GetToken(args, index, idToken, sizeof(idToken));
        if (!strlen(idToken)) return SendClientMessage(playerid, COLOR_ORANGE, "/brpointdel [ID из /brpoints]"), 1;
        return BR_WorldDeletePoint(playerid, strval(idToken));
    }
    if (!strcmp(cmd, "/brpoints", true)) return BR_WorldList(playerid);
    if (!strcmp(cmd, "/worldreload", true))
    {
        if (gAdmin[playerid] < 1) return BR_UINotify(playerid, "Недостаточно прав.", BR_UI_COLOR_RED);
        return BR_WorldInit();
    }
    if (!strcmp(cmd, "/atm", true)) return BR_WorldUseATM(playerid);
    if (!strcmp(cmd, "/refuel", true))
    {
        new index, amountToken[16]; index = 0; GetToken(args, index, amountToken, sizeof(amountToken));
        if (!strlen(amountToken)) return SendClientMessage(playerid, COLOR_ORANGE, "Использование: /refuel [литры 1-100]"), 1;
        return BR_WorldRefuel(playerid, strval(amountToken));
    }
    if (!strcmp(cmd, "/mechanic", true)) return BR_WorldRepair(playerid);
    if (!strcmp(cmd, "/hospital", true)) return BR_WorldHeal(playerid);
    if (!strcmp(cmd, "/licensecar", true)) return BR_WorldBuyLicense(playerid, false);
    if (!strcmp(cmd, "/licensegun", true)) return BR_WorldBuyLicense(playerid, true);
    if (!strcmp(cmd, "/shop", true)) return BR_WorldOpenShop(playerid);
    return 0;
}

stock BR_WorldConnect(playerid)
{
    gBRWorldPendingService[playerid] = 0;
    gBRWorldLastService[playerid] = 0;
    return 1;
}

stock BR_WorldExit()
{
    BR_WorldClearLabels();
    return 1;
}
