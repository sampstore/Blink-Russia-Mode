#if defined _BLINK_BR_BUSINESS_INC
    #endinput
#endif
#define _BLINK_BR_BUSINESS_INC

/* Business stock, retail prices, restocking and audited player purchases. */
#define BR_BUSINESS_ITEM_MAX       (20)
#define BR_BUSINESS_RESTOCK_PRICE  (15)
#define BR_BUSINESS_OWNER_RANK     (0)

new gBRBusinessStock[MAX_BUSINESSES][BR_BUSINESS_ITEM_MAX];
new gBRBusinessItemPrice[MAX_BUSINESSES][BR_BUSINESS_ITEM_MAX];
new bool:gBRBusinessDataReady;
new bool:gBRBusinessBusy[MAX_PLAYERS];
new gBRBusinessPendingIndex[MAX_PLAYERS];
new gBRBusinessPendingItem[MAX_PLAYERS];
new gBRBusinessPendingAmount[MAX_PLAYERS];

forward BR_OnBusinessStockLoaded();

stock BR_BusinessManagerInit()
{
    gBRBusinessDataReady = false;
    for (new b = 0; b < MAX_BUSINESSES; b++)
        for (new item = 0; item < BR_BUSINESS_ITEM_MAX; item++)
        {
            gBRBusinessStock[b][item] = 0;
            gBRBusinessItemPrice[b][item] = 0;
        }
    mysql_tquery(g_SQL, "SELECT `business_id`,`item_id`,`stock`,`price` FROM `br_business_stock` ORDER BY `business_id`,`item_id`", "BR_OnBusinessStockLoaded");
    return 1;
}

public BR_OnBusinessStockLoaded()
{
    new rows;
    cache_get_row_count(rows);
    for (new row = 0; row < rows; row++)
    {
        new dbid, itemid, stock_amount, price, index = -1;
        cache_get_value_name_int(row, "business_id", dbid);
        cache_get_value_name_int(row, "item_id", itemid);
        cache_get_value_name_int(row, "stock", stock_amount);
        cache_get_value_name_int(row, "price", price);
        if (itemid < 1 || itemid >= BR_BUSINESS_ITEM_MAX) continue;
        for (new b = 0; b < gBusinessCount; b++)
            if (gBusinessDBID[b] == dbid) { index = b; break; }
        if (index == -1) continue;
        gBRBusinessStock[index][itemid] = stock_amount;
        gBRBusinessItemPrice[index][itemid] = price;
    }
    gBRBusinessDataReady = true;
    printf("[Blink Russia] Loaded retail stock for %d businesses.", gBusinessCount);
    return 1;
}

stock BR_BusinessNearest(playerid)
{
    return FindNearestBusiness(playerid, 4.0);
}

stock bool:BR_BusinessIsOwner(playerid, index)
{
    if (!IsValidLoggedPlayer(playerid) || index < 0 || index >= gBusinessCount) return false;
    return (gBusinessOwner[index] == gAccountID[playerid]);
}

stock BR_BusinessSaveProduct(index, itemid)
{
    if (index < 0 || index >= gBusinessCount || itemid < 1 || itemid >= BR_BUSINESS_ITEM_MAX) return 0;
    new query[256];
    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO `br_business_stock` (`business_id`,`item_id`,`stock`,`price`) VALUES (%d,%d,%d,%d) ON DUPLICATE KEY UPDATE `stock`=VALUES(`stock`),`price`=VALUES(`price`)",
        gBusinessDBID[index], itemid, gBRBusinessStock[index][itemid], gBRBusinessItemPrice[index][itemid]);
    mysql_tquery(g_SQL, query);
    return 1;
}

stock BR_BusinessShowCatalog(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new index = BR_BusinessNearest(playerid);
    if (index == -1) return BR_UINotify(playerid, "Âû äîëæíû íàõîäèòüñÿ ðÿäîì ñ ìàãàçèíîì.", BR_UI_COLOR_RED);
    if (!gBRBusinessDataReady) return BR_UINotify(playerid, "Êàòàëîã ìàãàçèíà åù¸ çàãðóæàåòñÿ.", BR_UI_COLOR_GOLD);
    new body[1800], line[112], itemName[40], price;
    body[0] = EOS;
    for (new itemid = 1; itemid < BR_BUSINESS_ITEM_MAX; itemid++)
    {
        if (itemid > ITEM_DOCUMENT_FOLDER) continue;
        GetItemName(itemid, itemName, sizeof(itemName));
        price = gBRBusinessItemPrice[index][itemid];
        if (price <= 0) price = BR_ItemCatalogPrice(itemid);
        format(line, sizeof(line), "ID %d | %s | Öåíà $%d | Îñòàòîê %d\n", itemid, itemName, price, gBRBusinessStock[index][itemid]);
        if (strlen(body) + strlen(line) < sizeof(body)) strcat(body, line, sizeof(body));
    }
    ShowPlayerDialog(playerid, 6200, DIALOG_STYLE_MSGBOX, "BLINK MARKET  /  ÀÑÑÎÐÒÈÌÅÍÒ", body, "Çàêðûòü", "");
    return 1;
}

stock BR_BusinessRestock(playerid, itemid, amount)
{
    new index = BR_BusinessNearest(playerid);
    if (index == -1 || !BR_BusinessIsOwner(playerid, index))
        return BR_UINotify(playerid, "Ïîïîëíÿòü ñêëàä ìîæåò òîëüêî âëàäåëåö áèçíåñà.", BR_UI_COLOR_RED);
    if (itemid < 1 || itemid >= BR_BUSINESS_ITEM_MAX || itemid > ITEM_DOCUMENT_FOLDER || amount < 1 || amount > 1000)
        return BR_UINotify(playerid, "Ïðîâåðüòå ID ïðåäìåòà è êîëè÷åñòâî (1-1000).", BR_UI_COLOR_RED);
    if (gBRBusinessStock[index][itemid] > 99999 - amount)
        return BR_UINotify(playerid, "Íà ñêëàäå äîñòèãíóò ëèìèò õðàíåíèÿ.", BR_UI_COLOR_RED);
    new cost = amount * BR_BUSINESS_RESTOCK_PRICE;
    if (!RemovePlayerCash(playerid, cost))
        return BR_UINotify(playerid, "Çàêóïêà òîâàðà ñòîèò $15 çà åäèíèöó.", BR_UI_COLOR_RED);
    gBRBusinessStock[index][itemid] += amount;
    if (gBRBusinessItemPrice[index][itemid] <= 0)
        gBRBusinessItemPrice[index][itemid] = BR_ItemCatalogPrice(itemid) * 2;
    BR_BusinessSaveProduct(index, itemid);
    SaveCharacter(playerid);
    new message[96];
    format(message, sizeof(message), "Íà ñêëàä äîáàâëåíî %d åäèíèö. Çàêóïêà: $%d.", amount, cost);
    BR_UINotify(playerid, message, BR_UI_COLOR_GREEN);
    return 1;
}

stock BR_BusinessSetPrice(playerid, itemid, price)
{
    new index = BR_BusinessNearest(playerid);
    if (index == -1 || !BR_BusinessIsOwner(playerid, index))
        return BR_UINotify(playerid, "Óïðàâëÿòü öåíàìè ìîæåò òîëüêî âëàäåëåö áèçíåñà.", BR_UI_COLOR_RED);
    if (itemid < 1 || itemid >= BR_BUSINESS_ITEM_MAX || itemid > ITEM_DOCUMENT_FOLDER || price < 1 || price > 100000)
        return BR_UINotify(playerid, "Öåíà äîëæíà áûòü îò $1 äî $100 000.", BR_UI_COLOR_RED);
    gBRBusinessItemPrice[index][itemid] = price;
    BR_BusinessSaveProduct(index, itemid);
    return BR_UINotify(playerid, "Ðîçíè÷íàÿ öåíà ñîõðàíåíà.", BR_UI_COLOR_GREEN), 1;
}

stock BR_BusinessBuyItem(playerid, itemid, amount)
{
    new index = BR_BusinessNearest(playerid);
    if (index == -1) return BR_UINotify(playerid, "Ïîäîéäèòå ê ïðèëàâêó ìàãàçèíà.", BR_UI_COLOR_RED);
    if (!gBRBusinessDataReady) return BR_UINotify(playerid, "Ìàãàçèí åù¸ çàãðóæàåò àññîðòèìåíò.", BR_UI_COLOR_GOLD);
    if (itemid < 1 || itemid >= BR_BUSINESS_ITEM_MAX || itemid > ITEM_DOCUMENT_FOLDER || amount < 1 || amount > 50)
        return BR_UINotify(playerid, "Íåêîððåêòíûé òîâàð èëè êîëè÷åñòâî.", BR_UI_COLOR_RED);
    if (gBusinessOwner[index] == gAccountID[playerid])
        return BR_UINotify(playerid, "Âëàäåëåö íå ìîæåò ïîêóïàòü òîâàðû ó ñàìîãî ñåáÿ.", BR_UI_COLOR_RED);
    if (gBRBusinessStock[index][itemid] < amount)
        return BR_UINotify(playerid, "Â ìàãàçèíå íåäîñòàòî÷íî òîâàðà.", BR_UI_COLOR_RED);
    new price = gBRBusinessItemPrice[index][itemid];
    if (price <= 0) price = BR_ItemCatalogPrice(itemid);
    if (price <= 0 || amount > 1000000000 / price)
        return BR_UINotify(playerid, "Îøèáêà ðàñ÷¸òà ñòîèìîñòè.", BR_UI_COLOR_RED);
    new cost = price * amount;
    if (GetPlayerMoney(playerid) < cost) return BR_UINotify(playerid, "Íåäîñòàòî÷íî íàëè÷íûõ.", BR_UI_COLOR_RED);
    if (!AddItem(playerid, itemid, amount)) return BR_UINotify(playerid, "Íå õâàòàåò ìåñòà â èíâåíòàðå.", BR_UI_COLOR_RED);
    if (!RemovePlayerCash(playerid, cost))
    {
        RemoveItem(playerid, itemid, amount);
        return BR_UINotify(playerid, "Îïëàòà íå ïðîøëà. Òîâàð âîçâðàù¸í.", BR_UI_COLOR_RED);
    }
    gBRBusinessStock[index][itemid] -= amount;
    new fee = cost / 10;
    if (gBusinessSafe[index] < 2000000000 - fee) gBusinessSafe[index] += fee;
    BR_BusinessSaveProduct(index, itemid);
    new query[160];
    mysql_format(g_SQL, query, sizeof(query), "UPDATE `businesses` SET `safe_money`=%d WHERE `id`=%d",
        gBusinessSafe[index], gBusinessDBID[index]);
    mysql_tquery(g_SQL, query);
    SaveCharacter(playerid);
    BR_QuestProgress(playerid, BR_QUEST_EVENT_SHOP, amount);
    new itemName[40], message[128];
    GetItemName(itemid, itemName, sizeof(itemName));
    format(message, sizeof(message), "Ïîêóïêà: %s x%d. Ñïèñàíî $%d.", itemName, amount, cost);
    BR_UINotify(playerid, message, BR_UI_COLOR_GREEN);
    BR_UIRefreshHUD(playerid);
    return 1;
}

stock BR_BusinessCommand(playerid, const cmd[], const args[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (!strcmp(cmd, "/bizcatalog", true)) return BR_BusinessShowCatalog(playerid);
    if (!strcmp(cmd, "/bizrestock", true) || !strcmp(cmd, "/bizprice", true) || !strcmp(cmd, "/bizbuy", true))
    {
        new index, itemToken[16], amountToken[16]; index = 0;
        GetToken(args, index, itemToken, sizeof(itemToken));
        GetToken(args, index, amountToken, sizeof(amountToken));
        if (!strlen(itemToken) || !strlen(amountToken))
            return SendClientMessage(playerid, COLOR_ORANGE, "Èñïîëüçîâàíèå: /bizrestock /bizprice /bizbuy [item_id] [amount èëè öåíà]."), 1;
        new itemid = strval(itemToken), value = strval(amountToken);
        if (!strcmp(cmd, "/bizrestock", true)) return BR_BusinessRestock(playerid, itemid, value);
        if (!strcmp(cmd, "/bizprice", true)) return BR_BusinessSetPrice(playerid, itemid, value);
        return BR_BusinessBuyItem(playerid, itemid, value);
    }
    return 0;
}

stock BR_BusinessConnect(playerid)
{
    gBRBusinessBusy[playerid] = false;
    gBRBusinessPendingIndex[playerid] = -1;
    gBRBusinessPendingItem[playerid] = 0;
    gBRBusinessPendingAmount[playerid] = 0;
    return 1;
}

#endif
