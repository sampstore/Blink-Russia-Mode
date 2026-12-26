#if defined _BLINK_BR_PROPERTIES_INC
    #endinput
#endif
#define _BLINK_BR_PROPERTIES_INC

/* House/business interaction layer over the persistent world data already
 * loaded by the gamemode's MySQL callbacks. */
#define BR_PROPERTY_NONE      (0)
#define BR_PROPERTY_HOUSE     (1)
#define BR_PROPERTY_BUSINESS  (2)

new gBRPropertyType[MAX_PLAYERS];
new gBRPropertyIndex[MAX_PLAYERS];

stock BR_PropertyRefresh(playerid)
{
    if (!IsValidLoggedPlayer(playerid) || !gBRUIReady[playerid]) return 0;
    new house = FindNearestHouse(playerid, 4.0);
    new business = FindNearestBusiness(playerid, 4.0);
    new text[128];
    gBRPropertyType[playerid] = BR_PROPERTY_NONE;
    gBRPropertyIndex[playerid] = -1;
    if (house != -1)
    {
        gBRPropertyType[playerid] = BR_PROPERTY_HOUSE;
        gBRPropertyIndex[playerid] = house;
        format(text, sizeof(text), "HOUSE  /  PROPERTY #%d", gHouseDBID[house]);
        PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_PROPERTY_NAME], text);
        if (gHouseOwner[house] == gAccountID[playerid]) format(text, sizeof(text), "OWNER: YOU");
        else if (gHouseOwner[house] == 0) format(text, sizeof(text), "OWNER: AVAILABLE");
        else format(text, sizeof(text), "OWNER: PRIVATE");
        PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_PROPERTY_OWNER], text);
        format(text, sizeof(text), "PRICE: $%d", gHousePrice[house]);
        PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_PROPERTY_PRICE], text);
        return 1;
    }
    if (business != -1)
    {
        gBRPropertyType[playerid] = BR_PROPERTY_BUSINESS;
        gBRPropertyIndex[playerid] = business;
        format(text, sizeof(text), "BUSINESS  /  PROPERTY #%d", gBusinessDBID[business]);
        PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_PROPERTY_NAME], text);
        if (gBusinessOwner[business] == gAccountID[playerid]) format(text, sizeof(text), "OWNER: YOU");
        else if (gBusinessOwner[business] == 0) format(text, sizeof(text), "OWNER: AVAILABLE");
        else format(text, sizeof(text), "OWNER: PRIVATE");
        PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_PROPERTY_OWNER], text);
        format(text, sizeof(text), "PRICE: $%d", gBusinessPrice[business]);
        PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_PROPERTY_PRICE], text);
        return 1;
    }
    PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_PROPERTY_NAME], "PROPERTY: NOT FOUND NEARBY");
    PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_PROPERTY_OWNER], "OWNER: --");
    PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_PROPERTY_PRICE], "PRICE: --");
    return 0;
}

stock BR_PropertyBuyHouse(playerid, index)
{
    if (index < 0 || index >= gHouseCount) return 0;
    if (gHouseOwner[index] != 0) return BR_UINotify(playerid, "Этот дом уже принадлежит другому владельцу.", BR_UI_COLOR_RED);
    if (GetPlayerMoney(playerid) < gHousePrice[index]) return BR_UINotify(playerid, "Недостаточно наличных для покупки дома.", BR_UI_COLOR_RED);
    if (!RemovePlayerCash(playerid, gHousePrice[index])) return 0;
    new query[192];
    mysql_format(g_SQL, query, sizeof(query), "UPDATE `houses` SET `owner_id`=%d WHERE `id`=%d AND `owner_id`=0",
        gAccountID[playerid], gHouseDBID[index]);
    mysql_tquery(g_SQL, query);
    gHouseOwner[index] = gAccountID[playerid];
    SaveCharacter(playerid);
    BR_UINotify(playerid, "Дом приобретён. Поздравляем с покупкой!", BR_UI_COLOR_GREEN);
    BR_PropertyRefresh(playerid);
    return 1;
}

stock BR_PropertyEnterHouse(playerid, index)
{
    if (index < 0 || index >= gHouseCount) return 0;
    if (gHouseOwner[index] != 0 && gHouseOwner[index] != gAccountID[playerid] && gHouseLocked[index])
        return BR_UINotify(playerid, "Дом закрыт владельцем.", BR_UI_COLOR_RED);
    gInsideHouse[playerid] = index;
    SetPlayerInterior(playerid, gHouseInterior[index]);
    SetPlayerVirtualWorld(playerid, HOUSE_WORLD_BASE + index);
    SetPlayerPos(playerid, gHouseIntX[index], gHouseIntY[index], gHouseIntZ[index]);
    SetPlayerFacingAngle(playerid, gHouseIntA[index]);
    BR_UINotify(playerid, "Вы вошли в дом.", BR_UI_COLOR_GREEN);
    return 1;
}

stock BR_PropertyExitHouse(playerid)
{
    new index = gInsideHouse[playerid];
    if (index < 0 || index >= gHouseCount) return 0;
    SetPlayerInterior(playerid, 0);
    SetPlayerVirtualWorld(playerid, 0);
    SetPlayerPos(playerid, gHouseX[index], gHouseY[index], gHouseZ[index]);
    SetPlayerFacingAngle(playerid, gHouseA[index]);
    gInsideHouse[playerid] = -1;
    BR_UINotify(playerid, "Вы вышли из дома.", BR_UI_COLOR_TEXT);
    return 1;
}

stock BR_PropertyToggleHouseLock(playerid, index)
{
    if (index < 0 || index >= gHouseCount || gHouseOwner[index] != gAccountID[playerid])
        return BR_UINotify(playerid, "Вы не владелец этого дома.", BR_UI_COLOR_RED);
    gHouseLocked[index] = !gHouseLocked[index];
    new query[160];
    mysql_format(g_SQL, query, sizeof(query), "UPDATE `houses` SET `locked`=%d WHERE `id`=%d AND `owner_id`=%d",
        gHouseLocked[index], gHouseDBID[index], gAccountID[playerid]);
    mysql_tquery(g_SQL, query);
    if (gHouseLocked[index]) return BR_UINotify(playerid, "Дом закрыт.", BR_UI_COLOR_GOLD);
    return BR_UINotify(playerid, "Дом открыт.", BR_UI_COLOR_GREEN);
}

stock BR_PropertyBuyBusiness(playerid, index)
{
    if (index < 0 || index >= gBusinessCount) return 0;
    if (gBusinessOwner[index] != 0) return BR_UINotify(playerid, "Этот бизнес уже занят.", BR_UI_COLOR_RED);
    if (GetPlayerMoney(playerid) < gBusinessPrice[index]) return BR_UINotify(playerid, "Недостаточно наличных для покупки бизнеса.", BR_UI_COLOR_RED);
    if (!RemovePlayerCash(playerid, gBusinessPrice[index])) return 0;
    new query[192];
    mysql_format(g_SQL, query, sizeof(query), "UPDATE `businesses` SET `owner_id`=%d WHERE `id`=%d AND `owner_id`=0",
        gAccountID[playerid], gBusinessDBID[index]);
    mysql_tquery(g_SQL, query);
    gBusinessOwner[index] = gAccountID[playerid];
    SaveCharacter(playerid);
    BR_UINotify(playerid, "Бизнес приобретён.", BR_UI_COLOR_GREEN);
    BR_PropertyRefresh(playerid);
    return 1;
}

stock BR_PropertyCollectBusiness(playerid, index)
{
    if (index < 0 || index >= gBusinessCount || gBusinessOwner[index] != gAccountID[playerid])
        return BR_UINotify(playerid, "Вы не владелец этого бизнеса.", BR_UI_COLOR_RED);
    new amount = gBusinessSafe[index];
    if (amount <= 0) return BR_UINotify(playerid, "В кассе пока нет дохода.", BR_UI_COLOR_GOLD);
    if (!AddPlayerCash(playerid, amount)) return BR_UINotify(playerid, "Превышен лимит наличных.", BR_UI_COLOR_RED);
    gBusinessSafe[index] = 0;
    new query[160];
    mysql_format(g_SQL, query, sizeof(query), "UPDATE `businesses` SET `safe_money`=0 WHERE `id`=%d AND `owner_id`=%d",
        gBusinessDBID[index], gAccountID[playerid]);
    mysql_tquery(g_SQL, query);
    SaveCharacter(playerid);
    new message[96];
    format(message, sizeof(message), "Вы забрали из кассы $%d.", amount);
    return BR_UINotify(playerid, message, BR_UI_COLOR_GREEN);
}

stock BR_PropertyUIAction(playerid, action)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    BR_PropertyRefresh(playerid);
    new index = gBRPropertyIndex[playerid];
    if (gBRPropertyType[playerid] == BR_PROPERTY_NONE || index < 0)
        return BR_UINotify(playerid, "Подойдите ближе к дому или бизнесу.", BR_UI_COLOR_RED);
    if (gBRPropertyType[playerid] == BR_PROPERTY_HOUSE)
    {
        switch (action)
        {
            case 1: return BR_PropertyBuyHouse(playerid, index);
            case 2: return BR_PropertyEnterHouse(playerid, index);
            case 3: return BR_PropertyToggleHouseLock(playerid, index);
            case 4: return BR_UINotify(playerid, "У дома нет кассы бизнеса.", BR_UI_COLOR_GOLD);
        }
    }
    if (gBRPropertyType[playerid] == BR_PROPERTY_BUSINESS)
    {
        switch (action)
        {
            case 1: return BR_PropertyBuyBusiness(playerid, index);
            case 2: return BR_UINotify(playerid, "Вход в бизнес будет открыт после настройки его интерьера.", BR_UI_COLOR_GOLD);
            case 3: return BR_UINotify(playerid, "Замки бизнеса управляются из панели владельца.", BR_UI_COLOR_GOLD);
            case 4: return BR_PropertyCollectBusiness(playerid, index);
        }
    }
    return 0;
}

stock BR_PropertyCommand(playerid, const cmd[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (!strcmp(cmd, "/exitproperty", true) || !strcmp(cmd, "/exit", true))
        return BR_PropertyExitHouse(playerid);
    if (!strcmp(cmd, "/propertyrefresh", true))
    {
        BR_PropertyRefresh(playerid);
        return BR_UINotify(playerid, "Данные ближайшей недвижимости обновлены.", BR_UI_COLOR_TEXT), 1;
    }
    return 0;
}

stock BR_PropertyOnConnect(playerid)
{
    gBRPropertyType[playerid] = BR_PROPERTY_NONE;
    gBRPropertyIndex[playerid] = -1;
    return 1;
}
