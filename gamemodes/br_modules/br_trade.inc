#if defined _BLINK_BR_TRADE_INC
    #endinput
#endif
#define _BLINK_BR_TRADE_INC

#define BR_TRADE_NONE       (0)
#define BR_TRADE_CASH       (1)
#define BR_TRADE_ITEM       (2)
#define BR_TRADE_DIALOG     (5500)
#define BR_TRADE_TIMEOUT    (60000)
#define BR_TRADE_MAX_CASH   (100000000)

new gBRTradeType[MAX_PLAYERS];
new gBRTradeTarget[MAX_PLAYERS];
new gBRTradeItem[MAX_PLAYERS];
new gBRTradeAmount[MAX_PLAYERS];
new gBRTradeCash[MAX_PLAYERS];
new gBRTradeCreated[MAX_PLAYERS];
new gBRTradeTimer[MAX_PLAYERS];
new gBRTradeBusy[MAX_PLAYERS];
new gBRTradeLastRequest[MAX_PLAYERS];
new gBRTradeSession[MAX_PLAYERS];

forward BR_TradeExpire(playerid, session);

stock BR_TradeReset(playerid)
{
    if (gBRTradeTimer[playerid]) KillTimer(gBRTradeTimer[playerid]);
    gBRTradeTimer[playerid] = 0;
    gBRTradeType[playerid] = BR_TRADE_NONE;
    gBRTradeTarget[playerid] = INVALID_PLAYER_ID;
    gBRTradeItem[playerid] = 0;
    gBRTradeAmount[playerid] = 0;
    gBRTradeCash[playerid] = 0;
    gBRTradeCreated[playerid] = 0;
    gBRTradeBusy[playerid] = 0;
    gBRTradeSession[playerid]++;
    if (gBRTradeSession[playerid] <= 0) gBRTradeSession[playerid] = 1;
    return 1;
}

stock BR_TradeInitPlayer(playerid)
{
    BR_TradeReset(playerid);
    gBRTradeLastRequest[playerid] = 0;
    return 1;
}

stock bool:BR_TradePlayersNear(playerid, targetid, Float:range)
{
    if (!IsValidLoggedPlayer(playerid) || !IsValidLoggedPlayer(targetid) || playerid == targetid) return false;
    if (GetPlayerVirtualWorld(playerid) != GetPlayerVirtualWorld(targetid)) return false;
    if (GetPlayerInterior(playerid) != GetPlayerInterior(targetid)) return false;
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    return (GetPlayerDistanceFromPoint(targetid, x, y, z) <= range);
}

stock BR_TradeCreate(playerid, targetid, type, itemid, amount, cash)
{
    if (!BR_TradePlayersNear(playerid, targetid, 4.0))
        return BR_UINotify(playerid, "Игрок слишком далеко для обмена.", BR_UI_COLOR_RED), 0;
    if (gBRTradeType[playerid] != BR_TRADE_NONE || gBRTradeType[targetid] != BR_TRADE_NONE)
        return BR_UINotify(playerid, "Один из игроков уже участвует в обмене.", BR_UI_COLOR_RED), 0;
    if (GetTickCount() - gBRTradeLastRequest[playerid] < 5000 && gBRTradeLastRequest[playerid] != 0)
        return BR_UINotify(playerid, "Подождите перед следующим предложением.", BR_UI_COLOR_GOLD), 0;
    if (type == BR_TRADE_CASH)
    {
        if (cash < 1 || cash > BR_TRADE_MAX_CASH || gCash[playerid] < cash)
            return BR_UINotify(playerid, "Недостаточно наличных или некорректная сумма.", BR_UI_COLOR_RED), 0;
    }
    else if (type == BR_TRADE_ITEM)
    {
        if (itemid < 1 || itemid > 100 || amount < 1 || amount > 100)
            return BR_UINotify(playerid, "Некорректный предмет или количество.", BR_UI_COLOR_RED), 0;
        new slot = GetItemSlot(playerid, itemid);
        if (slot < 0 || gItemAmount[playerid][slot] < amount)
            return BR_UINotify(playerid, "У вас нет такого количества предмета.", BR_UI_COLOR_RED), 0;
    }
    else return 0;

    gBRTradeType[targetid] = type;
    gBRTradeTarget[targetid] = playerid;
    gBRTradeItem[targetid] = itemid;
    gBRTradeAmount[targetid] = amount;
    gBRTradeCash[targetid] = cash;
    gBRTradeCreated[targetid] = gettime();
    gBRTradeLastRequest[playerid] = GetTickCount();
    gBRTradeSession[targetid]++;
    if (gBRTradeSession[targetid] <= 0) gBRTradeSession[targetid] = 1;
    gBRTradeTimer[targetid] = SetTimerEx("BR_TradeExpire", BR_TRADE_TIMEOUT, false, "ii", targetid, gBRTradeSession[targetid]);

    new senderName[MAX_PLAYER_NAME], message[160];
    GetPlayerName(playerid, senderName, sizeof(senderName));
    if (type == BR_TRADE_CASH)
        format(message, sizeof(message), "%s предлагает передать вам $%d. Ответьте /tradeaccept или /tradedecline.", senderName, cash);
    else
    {
        new itemName[32];
        GetItemName(itemid, itemName, sizeof(itemName));
        format(message, sizeof(message), "%s предлагает %s x%d. Ответьте /tradeaccept или /tradedecline.", senderName, itemName, amount);
    }
    BR_UINotify(targetid, message, BR_UI_COLOR_GOLD);
    BR_UINotify(playerid, "Предложение обмена отправлено. Ожидайте ответа.", BR_UI_COLOR_GREEN);
    return 1;
}

stock BR_TradeAccept(playerid)
{
    if (!IsValidLoggedPlayer(playerid) || gBRTradeType[playerid] == BR_TRADE_NONE)
        return BR_UINotify(playerid, "У вас нет активного предложения обмена.", BR_UI_COLOR_RED), 0;
    new senderid = gBRTradeTarget[playerid], type = gBRTradeType[playerid];
    if (!BR_TradePlayersNear(playerid, senderid, 4.0))
    {
        BR_TradeReset(playerid);
        return BR_UINotify(playerid, "Обмен отменён: игрок отошёл слишком далеко.", BR_UI_COLOR_RED), 0;
    }
    if (gBRTradeBusy[playerid] || gBRTradeBusy[senderid])
        return BR_UINotify(playerid, "Обмен уже обрабатывается.", BR_UI_COLOR_GOLD), 0;
    gBRTradeBusy[playerid] = 1;
    gBRTradeBusy[senderid] = 1;

    if (type == BR_TRADE_CASH)
    {
        new cash = gBRTradeCash[playerid];
        if (gCash[senderid] < cash || gCash[playerid] > 2000000000 - cash)
        {
            BR_TradeReset(playerid);
            gBRTradeBusy[senderid] = 0;
            gBRTradeBusy[playerid] = 0;
            return BR_UINotify(playerid, "Баланс изменился, обмен не выполнен.", BR_UI_COLOR_RED), 0;
        }
        if (!RemovePlayerCash(senderid, cash) || !AddPlayerCash(playerid, cash))
        {
            if (gCash[senderid] < cash) AddPlayerCash(senderid, cash);
            BR_TradeReset(playerid);
            gBRTradeBusy[senderid] = 0;
            gBRTradeBusy[playerid] = 0;
            return BR_UINotify(playerid, "Не удалось выполнить перевод наличных.", BR_UI_COLOR_RED), 0;
        }
        SaveCharacter(senderid);
        SaveCharacter(playerid);
        BR_UINotify(senderid, "Игрок принял предложение и получил ваши деньги.", BR_UI_COLOR_GOLD);
        BR_UINotify(playerid, "Вы получили деньги по обмену.", BR_UI_COLOR_GREEN);
    }
    else if (type == BR_TRADE_ITEM)
    {
        new itemid = gBRTradeItem[playerid], amount = gBRTradeAmount[playerid];
        new senderSlot = GetItemSlot(senderid, itemid);
        if (senderSlot < 0 || gItemAmount[senderid][senderSlot] < amount)
        {
            BR_TradeReset(playerid);
            gBRTradeBusy[senderid] = 0;
            gBRTradeBusy[playerid] = 0;
            return BR_UINotify(playerid, "Предмет уже отсутствует у отправителя.", BR_UI_COLOR_RED), 0;
        }
        new receiverSlot = GetItemSlot(playerid, itemid);
        if (receiverSlot < 0)
        {
            for (new slot = 0; slot < MAX_INVENTORY_ITEMS; slot++)
                if (gItemID[playerid][slot] == 0) { receiverSlot = slot; break; }
        }
        if (receiverSlot < 0 || gItemAmount[playerid][receiverSlot] > 1000000 - amount)
        {
            BR_TradeReset(playerid);
            gBRTradeBusy[senderid] = 0;
            gBRTradeBusy[playerid] = 0;
            return BR_UINotify(playerid, "В инвентаре нет места для предмета.", BR_UI_COLOR_RED), 0;
        }
        if (!RemoveItem(senderid, itemid, amount) || !AddItem(playerid, itemid, amount))
        {
            BR_TradeReset(playerid);
            gBRTradeBusy[senderid] = 0;
            gBRTradeBusy[playerid] = 0;
            return BR_UINotify(playerid, "Не удалось передать предмет.", BR_UI_COLOR_RED), 0;
        }
        SaveCharacter(senderid);
        SaveCharacter(playerid);
        BR_UINotify(senderid, "Предмет передан по обмену.", BR_UI_COLOR_GOLD);
        BR_UINotify(playerid, "Предмет получен по обмену.", BR_UI_COLOR_GREEN);
    }
    BR_TradeReset(playerid);
    gBRTradeBusy[senderid] = 0;
    gBRTradeBusy[playerid] = 0;
    return 1;
}

stock BR_TradeDecline(playerid, const reason[] = "отказ")
{
    if (playerid < 0 || playerid >= MAX_PLAYERS || gBRTradeType[playerid] == BR_TRADE_NONE) return 0;
    new senderid = gBRTradeTarget[playerid], message[96];
    if (senderid >= 0 && senderid < MAX_PLAYERS && IsValidLoggedPlayer(senderid))
    {
        format(message, sizeof(message), "Игрок отклонил обмен: %s.", reason);
        BR_UINotify(senderid, message, BR_UI_COLOR_RED);
    }
    BR_TradeReset(playerid);
    BR_UINotify(playerid, "Предложение обмена отклонено.", BR_UI_COLOR_GOLD);
    return 1;
}

public BR_TradeExpire(playerid, session)
{
    if (playerid < 0 || playerid >= MAX_PLAYERS || gBRTradeSession[playerid] != session) return 1;
    if (gBRTradeType[playerid] != BR_TRADE_NONE)
        BR_TradeDecline(playerid, "время ожидания истекло");
    return 1;
}

stock BR_TradeCommand(playerid, const cmd[], const args[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new index, token1[24], token2[24], token3[24];
    if (!strcmp(cmd, "/tradecash", true))
    {
        index = 0;
        GetToken(args, index, token1, sizeof(token1));
        GetToken(args, index, token2, sizeof(token2));
        new targetid = strval(token1), amount = strval(token2);
        if (!strlen(token1) || !strlen(token2) || targetid < 0 || targetid >= MAX_PLAYERS || amount < 1)
            return SendUsage(playerid, "Использование: /tradecash [ID] [сумма]"), 1;
        return BR_TradeCreate(playerid, targetid, BR_TRADE_CASH, 0, 0, amount), 1;
    }
    if (!strcmp(cmd, "/tradeitem", true))
    {
        index = 0;
        GetToken(args, index, token1, sizeof(token1));
        GetToken(args, index, token2, sizeof(token2));
        GetToken(args, index, token3, sizeof(token3));
        new targetid = strval(token1), itemid = strval(token2), amount = strval(token3);
        if (!strlen(token1) || !strlen(token2) || !strlen(token3) || targetid < 0 || targetid >= MAX_PLAYERS || itemid < 1 || amount < 1)
            return SendUsage(playerid, "Использование: /tradeitem [ID] [ID предмета] [количество]"), 1;
        return BR_TradeCreate(playerid, targetid, BR_TRADE_ITEM, itemid, amount, 0), 1;
    }
    if (!strcmp(cmd, "/tradeaccept", true)) return BR_TradeAccept(playerid), 1;
    if (!strcmp(cmd, "/tradedecline", true)) return BR_TradeDecline(playerid, "отказ"), 1;
    return 0;
}

stock BR_TradeOnDisconnect(playerid)
{
    if (gBRTradeType[playerid] != BR_TRADE_NONE) BR_TradeDecline(playerid, "игрок отключился");
    for (new i = 0; i < MAX_PLAYERS; i++)
        if (gBRTradeType[i] != BR_TRADE_NONE && gBRTradeTarget[i] == playerid)
            BR_TradeDecline(i, "игрок отключился");
    BR_TradeReset(playerid);
    return 1;
}
