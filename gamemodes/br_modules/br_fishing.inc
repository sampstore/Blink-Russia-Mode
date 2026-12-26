#if defined _BLINK_BR_FISHING_INC
    #endinput
#endif
#define _BLINK_BR_FISHING_INC

/* Fishing activity configured by CRMP world point type 9. */
#define BR_FISHING_DURATION         (9000)
#define BR_FISHING_DIALOG           (6400)
#define BR_FISHING_MIN_REWARD        (70)
#define BR_FISHING_MAX_REWARD        (190)

new bool:gBRFishingActive[MAX_PLAYERS];
new gBRFishingTimer[MAX_PLAYERS];
new gBRFishingSession[MAX_PLAYERS];
new gBRFishingCatches[MAX_PLAYERS];
new gBRFishingSold[MAX_PLAYERS];
new gBRFishingLastStart[MAX_PLAYERS];

forward BR_FishingComplete(playerid, sessionToken);

stock BR_FishingReset(playerid)
{
    if (gBRFishingTimer[playerid] != 0) KillTimer(gBRFishingTimer[playerid]);
    gBRFishingTimer[playerid] = 0;
    gBRFishingActive[playerid] = false;
    gBRFishingSession[playerid] = 0;
    gBRFishingCatches[playerid] = 0;
    gBRFishingSold[playerid] = 0;
    gBRFishingLastStart[playerid] = 0;
    return 1;
}

stock BR_FishingStart(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (BR_WorldFindNearest(playerid, BR_WORLD_TYPE_FISHING, BR_WORLD_SERVICE_RANGE) == -1)
        return BR_UINotify(playerid, "Здесь нельзя рыбачить. Найдите оборудованный берег.", BR_UI_COLOR_RED);
    if (IsPlayerInAnyVehicle(playerid)) return BR_UINotify(playerid, "Выйдите из автомобиля, чтобы начать рыбалку.", BR_UI_COLOR_RED);
    if (gBRFishingActive[playerid]) return BR_UINotify(playerid, "Вы уже рыбачите.", BR_UI_COLOR_GOLD);
    new rod = GetItemSlot(playerid, ITEM_FISHING_ROD);
    new bait = GetItemSlot(playerid, ITEM_BAIT);
    if (rod == -1 || gItemAmount[playerid][rod] < 1)
        return BR_UINotify(playerid, "Для рыбалки нужна удочка.", BR_UI_COLOR_RED);
    if (bait == -1 || gItemAmount[playerid][bait] < 1)
        return BR_UINotify(playerid, "Нужна наживка. Её можно купить в магазине.", BR_UI_COLOR_RED);
    if (gBRFishingLastStart[playerid] != 0 && gettime() - gBRFishingLastStart[playerid] < 5)
        return BR_UINotify(playerid, "Подождите несколько секунд перед забросом.", BR_UI_COLOR_GOLD);
    if (!RemoveItem(playerid, ITEM_BAIT, 1)) return 0;
    gBRFishingActive[playerid] = true;
    gBRFishingSession[playerid] = gSessionToken[playerid];
    gBRFishingLastStart[playerid] = gettime();
    ApplyAnimation(playerid, "SAMP", "FishingIdle", 4.0, 1, 0, 0, 1, 0);
    gBRFishingTimer[playerid] = SetTimerEx("BR_FishingComplete", BR_FISHING_DURATION, false, "ii",
        playerid, gBRFishingSession[playerid]);
    BR_UINotify(playerid, "Поплавок в воде. Ожидайте клёва...", BR_UI_COLOR_GOLD);
    return 1;
}

public BR_FishingComplete(playerid, sessionToken)
{
    if (!IsValidLoggedPlayer(playerid) || !gBRFishingActive[playerid] ||
        gSessionToken[playerid] != sessionToken || gBRFishingSession[playerid] != sessionToken) return 1;
    gBRFishingTimer[playerid] = 0;
    gBRFishingActive[playerid] = false;
    ClearAnimations(playerid);
    if (BR_WorldFindNearest(playerid, BR_WORLD_TYPE_FISHING, BR_WORLD_SERVICE_RANGE) == -1)
        return BR_UINotify(playerid, "Вы отошли от места рыбалки. Рыба сорвалась.", BR_UI_COLOR_RED), 1;
    new chance = random(100);
    if (chance < 18)
    {
        BR_UINotify(playerid, "Рыба сорвалась. Попробуйте ещё раз.", BR_UI_COLOR_GOLD);
        return 1;
    }
    new amount = (chance > 85) ? 2 : 1;
    if (!AddItem(playerid, ITEM_FISH, amount))
        return BR_UINotify(playerid, "Улов есть, но инвентарь заполнен. Освободите место.", BR_UI_COLOR_RED), 1;
    gBRFishingCatches[playerid] += amount;
    SaveCharacter(playerid);
    new message[96];
    format(message, sizeof(message), "Вы поймали рыбу x%d. Всего поймано: %d.", amount, gBRFishingCatches[playerid]);
    BR_UINotify(playerid, message, BR_UI_COLOR_GREEN);
    BR_QuestProgress(playerid, BR_QUEST_EVENT_JOB, amount);
    return 1;
}

stock BR_FishingStop(playerid)
{
    if (!IsValidLoggedPlayer(playerid) || !gBRFishingActive[playerid]) return 0;
    if (gBRFishingTimer[playerid] != 0) KillTimer(gBRFishingTimer[playerid]);
    gBRFishingTimer[playerid] = 0;
    gBRFishingActive[playerid] = false;
    ClearAnimations(playerid);
    return BR_UINotify(playerid, "Рыбалка остановлена. Наживка не возвращается.", BR_UI_COLOR_GOLD), 1;
}

stock BR_FishingSell(playerid, amount)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (BR_WorldFindNearest(playerid, BR_WORLD_TYPE_FISH_MARKET, BR_WORLD_SERVICE_RANGE) == -1)
        return BR_UINotify(playerid, "Продать улов можно только на рыбном рынке.", BR_UI_COLOR_RED);
    if (amount < 1 || amount > 100)
        return BR_UINotify(playerid, "Укажите количество рыбы от 1 до 100.", BR_UI_COLOR_RED);
    new slot = GetItemSlot(playerid, ITEM_FISH);
    if (slot == -1 || gItemAmount[playerid][slot] < amount)
        return BR_UINotify(playerid, "У вас нет столько рыбы.", BR_UI_COLOR_RED);
    if (!RemoveItem(playerid, ITEM_FISH, amount)) return 0;
    new price = BR_FISHING_MIN_REWARD + random(BR_FISHING_MAX_REWARD - BR_FISHING_MIN_REWARD + 1);
    new total = price * amount;
    AddPlayerCash(playerid, total);
    gBRFishingSold[playerid] += amount;
    SaveCharacter(playerid);
    new message[128];
    format(message, sizeof(message), "Продано %d шт. рыбы по $%d. Выручка: $%d.", amount, price, total);
    BR_UINotify(playerid, message, BR_UI_COLOR_GREEN);
    BR_QuestProgress(playerid, BR_QUEST_EVENT_SHOP, amount);
    BR_UIRefreshHUD(playerid);
    return 1;
}

stock BR_FishingCommand(playerid, const cmd[], const args[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (!strcmp(cmd, "/fish", true)) return BR_FishingStart(playerid);
    if (!strcmp(cmd, "/fishstop", true)) return BR_FishingStop(playerid);
    if (!strcmp(cmd, "/sellfish", true))
    {
        new index, amountToken[16]; index = 0; GetToken(args, index, amountToken, sizeof(amountToken));
        if (!strlen(amountToken)) return SendClientMessage(playerid, COLOR_ORANGE, "Использование: /sellfish [количество]."), 1;
        return BR_FishingSell(playerid, strval(amountToken));
    }
    return 0;
}

stock BR_FishingOnConnect(playerid) { return BR_FishingReset(playerid); }
stock BR_FishingOnDisconnect(playerid) { return BR_FishingReset(playerid); }
