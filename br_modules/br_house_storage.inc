#if defined _BLINK_BR_HOUSE_STORAGE_INC
    #endinput
#endif
#define _BLINK_BR_HOUSE_STORAGE_INC

/* Persistent house storage. Only the registered owner can deposit/withdraw. */
#define BR_HOUSE_STORAGE_DIALOG       (6000)
#define BR_HOUSE_STORAGE_MAX_ITEMS    (20)

new bool:gBRHouseStorageBusy[MAX_PLAYERS];
new gBRHouseStoragePendingItem[MAX_PLAYERS];
new gBRHouseStoragePendingAmount[MAX_PLAYERS];
new gBRHouseStoragePendingHouse[MAX_PLAYERS];
new gBRHouseStorageSession[MAX_PLAYERS];

forward BR_OnHouseStorageLoaded(playerid, sessionToken, houseDBID);
forward BR_OnHouseWithdrawComplete(playerid, sessionToken, houseDBID, itemid, amount);

stock BR_HouseStorageGetHouse(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return -1;
    new index = gInsideHouse[playerid];
    if (index < 0 || index >= gHouseCount) return -1;
    if (gHouseOwner[index] != gAccountID[playerid]) return -1;
    return index;
}

stock BR_HouseStorageShow(playerid)
{
    new index = BR_HouseStorageGetHouse(playerid);
    if (index == -1) return BR_UINotify(playerid, "Õðàíèëèùå äîñòóïíî âëàäåëüöó âíóòðè ñîáñòâåííîãî äîìà.", BR_UI_COLOR_RED);
    if (gBRHouseStorageBusy[playerid]) return BR_UINotify(playerid, "Äîæäèòåñü çàâåðøåíèÿ îïåðàöèè õðàíèëèùà.", BR_UI_COLOR_GOLD);
    new query[192];
    mysql_format(g_SQL, query, sizeof(query),
        "SELECT `item_id`,`amount` FROM `br_house_storage` WHERE `house_id`=%d AND `amount`>0 ORDER BY `item_id` ASC LIMIT %d",
        gHouseDBID[index], BR_HOUSE_STORAGE_MAX_ITEMS);
    gBRHouseStorageBusy[playerid] = true;
    gBRHouseStoragePendingHouse[playerid] = gHouseDBID[index];
    mysql_tquery(g_SQL, query, "BR_OnHouseStorageLoaded", "iii", playerid, gSessionToken[playerid], gHouseDBID[index]);
    return 1;
}

public BR_OnHouseStorageLoaded(playerid, sessionToken, houseDBID)
{
    if (!IsValidLoggedPlayer(playerid) || gSessionToken[playerid] != sessionToken) return 1;
    gBRHouseStorageBusy[playerid] = false;
    new rows, body[1400], line[96], itemid, amount, itemName[40];
    cache_get_row_count(rows);
    body[0] = EOS;
    for (new row = 0; row < rows; row++)
    {
        cache_get_value_name_int(row, "item_id", itemid);
        cache_get_value_name_int(row, "amount", amount);
        GetItemName(itemid, itemName, sizeof(itemName));
        format(line, sizeof(line), "Ïðåäìåò ID %d | %s | x%d\n", itemid, itemName, amount);
        if (strlen(body) + strlen(line) < sizeof(body)) strcat(body, line, sizeof(body));
    }
    if (!strlen(body)) format(body, sizeof(body), "Äîìàøíåå õðàíèëèùå ïóñòî.\n\n/hdeposit [item_id] [êîëè÷åñòâî]\n/hwithdraw [item_id] [êîëè÷åñòâî]");
    else strcat(body, "\n/hdeposit [item_id] [êîëè÷åñòâî]\n/hwithdraw [item_id] [êîëè÷åñòâî]", sizeof(body));
    if (BR_HouseStorageGetHouse(playerid) == -1 || gHouseDBID[BR_HouseStorageGetHouse(playerid)] != houseDBID)
        return BR_UINotify(playerid, "Âû ïîêèíóëè äîì âî âðåìÿ çàãðóçêè õðàíèëèùà.", BR_UI_COLOR_RED), 1;
    ShowPlayerDialog(playerid, BR_HOUSE_STORAGE_DIALOG, DIALOG_STYLE_MSGBOX,
        "BLINK HOME  /  ÕÐÀÍÈËÈÙÅ", body, "Çàêðûòü", "");
    return 1;
}

stock BR_HouseStorageDeposit(playerid, itemid, amount)
{
    new index = BR_HouseStorageGetHouse(playerid);
    if (index == -1) return BR_UINotify(playerid, "Âû äîëæíû íàõîäèòüñÿ âíóòðè ñîáñòâåííîãî äîìà.", BR_UI_COLOR_RED);
    if (gBRHouseStorageBusy[playerid]) return BR_UINotify(playerid, "Ïðåäûäóùàÿ îïåðàöèÿ åù¸ âûïîëíÿåòñÿ.", BR_UI_COLOR_GOLD);
    if (itemid < 1 || itemid > 100 || amount < 1 || amount > 999)
        return BR_UINotify(playerid, "Íåêîððåêòíûé ïðåäìåò èëè êîëè÷åñòâî.", BR_UI_COLOR_RED);
    new slot = GetItemSlot(playerid, itemid);
    if (slot == -1 || gItemAmount[playerid][slot] < amount)
        return BR_UINotify(playerid, "Â èíâåíòàðå íåäîñòàòî÷íî ïðåäìåòîâ.", BR_UI_COLOR_RED);
    if (!RemoveItem(playerid, itemid, amount)) return 0;
    new query[256];
    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO `br_house_storage` (`house_id`,`owner_account_id`,`item_id`,`amount`) VALUES (%d,%d,%d,%d) ON DUPLICATE KEY UPDATE `amount`=`amount`+VALUES(`amount`)",
        gHouseDBID[index], gAccountID[playerid], itemid, amount);
    mysql_tquery(g_SQL, query);
    SaveCharacter(playerid);
    new message[96];
    format(message, sizeof(message), "Â õðàíèëèùå ïîìåùåíî ïðåäìåòîâ: %d.", amount);
    BR_UINotify(playerid, message, BR_UI_COLOR_GREEN);
    BR_HouseStorageShow(playerid);
    return 1;
}

stock BR_HouseStorageWithdraw(playerid, itemid, amount)
{
    new index = BR_HouseStorageGetHouse(playerid);
    if (index == -1) return BR_UINotify(playerid, "Âû äîëæíû íàõîäèòüñÿ âíóòðè ñîáñòâåííîãî äîìà.", BR_UI_COLOR_RED);
    if (gBRHouseStorageBusy[playerid]) return BR_UINotify(playerid, "Ïðåäûäóùàÿ îïåðàöèÿ åù¸ âûïîëíÿåòñÿ.", BR_UI_COLOR_GOLD);
    if (itemid < 1 || itemid > 100 || amount < 1 || amount > 999)
        return BR_UINotify(playerid, "Íåêîððåêòíûé ïðåäìåò èëè êîëè÷åñòâî.", BR_UI_COLOR_RED);
    if (GetItemSlot(playerid, itemid) == -1)
    {
        new freeSlot = -1;
        for (new slot = 0; slot < MAX_INVENTORY_ITEMS; slot++)
            if (gItemID[playerid][slot] == 0) { freeSlot = slot; break; }
        if (freeSlot == -1) return BR_UINotify(playerid, "Â èíâåíòàðå íåò ñâîáîäíîãî ìåñòà.", BR_UI_COLOR_RED);
    }
    gBRHouseStorageBusy[playerid] = true;
    gBRHouseStoragePendingItem[playerid] = itemid;
    gBRHouseStoragePendingAmount[playerid] = amount;
    gBRHouseStoragePendingHouse[playerid] = gHouseDBID[index];
    gBRHouseStorageSession[playerid] = gSessionToken[playerid];
    new query[224];
    mysql_format(g_SQL, query, sizeof(query),
        "UPDATE `br_house_storage` SET `amount`=`amount`-%d WHERE `house_id`=%d AND `owner_account_id`=%d AND `item_id`=%d AND `amount`>=%d",
        amount, gHouseDBID[index], gAccountID[playerid], itemid, amount);
    mysql_tquery(g_SQL, query, "BR_OnHouseWithdrawComplete", "iiiii", playerid, gSessionToken[playerid],
        gHouseDBID[index], itemid, amount);
    return 1;
}

public BR_OnHouseWithdrawComplete(playerid, sessionToken, houseDBID, itemid, amount)
{
    if (!IsValidLoggedPlayer(playerid) || gSessionToken[playerid] != sessionToken) return 1;
    gBRHouseStorageBusy[playerid] = false;
    if (cache_affected_rows() < 1)
        return BR_UINotify(playerid, "Â õðàíèëèùå íåäîñòàòî÷íî òàêîãî ïðåäìåòà.", BR_UI_COLOR_RED), 1;
    if (!AddItem(playerid, itemid, amount))
    {
        // Do not lose an item if inventory capacity changed during the query.
        new restoreQuery[192];
        mysql_format(g_SQL, restoreQuery, sizeof(restoreQuery),
            "UPDATE `br_house_storage` SET `amount`=`amount`+%d WHERE `house_id`=%d AND `item_id`=%d",
            amount, houseDBID, itemid);
        mysql_tquery(g_SQL, restoreQuery);
        return BR_UINotify(playerid, "Íåò ìåñòà â èíâåíòàðå. Ïðåäìåò âîçâðàù¸í â õðàíèëèùå.", BR_UI_COLOR_RED), 1;
    }
    SaveCharacter(playerid);
    BR_UINotify(playerid, "Ïðåäìåòû çàáðàíû èç äîìàøíåãî õðàíèëèùà.", BR_UI_COLOR_GREEN);
    BR_HouseStorageShow(playerid);
    return 1;
}

stock BR_HouseStorageCommand(playerid, const cmd[], const args[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (!strcmp(cmd, "/hstorage", true) || !strcmp(cmd, "/housebox", true))
        return BR_HouseStorageShow(playerid);
    if (!strcmp(cmd, "/hdeposit", true) || !strcmp(cmd, "/hwithdraw", true))
    {
        new index, itemToken[16], amountToken[16]; index = 0;
        GetToken(args, index, itemToken, sizeof(itemToken));
        GetToken(args, index, amountToken, sizeof(amountToken));
        if (!strlen(itemToken) || !strlen(amountToken))
            return SendClientMessage(playerid, COLOR_ORANGE, "Èñïîëüçîâàíèå: /hdeposit èëè /hwithdraw [item_id] [êîëè÷åñòâî]."), 1;
        if (!strcmp(cmd, "/hdeposit", true)) return BR_HouseStorageDeposit(playerid, strval(itemToken), strval(amountToken));
        return BR_HouseStorageWithdraw(playerid, strval(itemToken), strval(amountToken));
    }
    return 0;
}

stock BR_HouseStorageOnConnect(playerid)
{
    gBRHouseStorageBusy[playerid] = false;
    gBRHouseStoragePendingItem[playerid] = 0;
    gBRHouseStoragePendingAmount[playerid] = 0;
    gBRHouseStoragePendingHouse[playerid] = 0;
    gBRHouseStorageSession[playerid] = 0;
    return 1;
}

stock BR_HouseStorageOnDisconnect(playerid)
{
    gBRHouseStorageBusy[playerid] = false;
    return 1;
}

