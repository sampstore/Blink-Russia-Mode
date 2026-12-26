#if defined _BLINK_BR_MARKETPLACE_INC
    #endinput
#endif
#define _BLINK_BR_MARKETPLACE_INC

/* Persistent city classifieds with moderated text, expiry and contact routing. */
#define BR_MARKET_DIALOG_LIST       (6100)
#define BR_MARKET_DIALOG_VIEW       (6101)
#define BR_MARKET_MAX_CACHE         (12)
#define BR_MARKET_AD_COST           (100)
#define BR_MARKET_AD_LIFETIME        (86400)
#define BR_MARKET_COOLDOWN           (600)

new gBRMarketCacheID[MAX_PLAYERS][BR_MARKET_MAX_CACHE];
new gBRMarketCacheSeller[MAX_PLAYERS][BR_MARKET_MAX_CACHE];
new gBRMarketCacheName[MAX_PLAYERS][BR_MARKET_MAX_CACHE][MAX_PLAYER_NAME];
new gBRMarketCacheText[MAX_PLAYERS][BR_MARKET_MAX_CACHE][128];
new gBRMarketCacheCount[MAX_PLAYERS];
new gBRMarketLastPost[MAX_PLAYERS];
new gBRMarketSelected[MAX_PLAYERS];

forward BR_OnMarketListLoaded(playerid, sessionToken);
forward BR_OnMarketPostCreated(playerid, sessionToken);

stock BR_MarketReset(playerid)
{
    gBRMarketCacheCount[playerid] = 0;
    gBRMarketLastPost[playerid] = 0;
    gBRMarketSelected[playerid] = -1;
    for (new i = 0; i < BR_MARKET_MAX_CACHE; i++)
    {
        gBRMarketCacheID[playerid][i] = 0;
        gBRMarketCacheSeller[playerid][i] = 0;
        gBRMarketCacheName[playerid][i][0] = EOS;
        gBRMarketCacheText[playerid][i][0] = EOS;
    }
    return 1;
}

stock bool:BR_MarketTextValid(const text[])
{
    new length = strlen(text);
    if (length < 8 || length > 120) return false;
    for (new i = 0; i < length; i++)
    {
        if (text[i] == '\n' || text[i] == '\r' || text[i] == '{' || text[i] == '}') return false;
    }
    return true;
}

stock BR_MarketPost(playerid, const text[])
{
    if (!IsValidLoggedPlayer(playerid) || !BR_MarketTextValid(text))
        return BR_UINotify(playerid, "ќбъ€вление должно содержать 8-120 символов.", BR_UI_COLOR_RED);
    if (gBRMarketLastPost[playerid] != 0 && gettime() - gBRMarketLastPost[playerid] < BR_MARKET_COOLDOWN)
        return BR_UINotify(playerid, "Ќовое объ€вление можно разместить раз в 10 минут.", BR_UI_COLOR_GOLD);
    if (GetPlayerMoney(playerid) < BR_MARKET_AD_COST)
        return BR_UINotify(playerid, "–азмещение объ€влени€ стоит $100.", BR_UI_COLOR_RED);
    if (!RemovePlayerCash(playerid, BR_MARKET_AD_COST)) return 0;
    new name[MAX_PLAYER_NAME], query[512];
    GetPlayerName(playerid, name, sizeof(name));
    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO `br_market_ads` (`seller_account_id`,`seller_name`,`message`,`created_at`,`expires_at`,`active`) VALUES (%d,'%e','%e',CURRENT_TIMESTAMP,DATE_ADD(CURRENT_TIMESTAMP, INTERVAL 1 DAY),1)",
        gAccountID[playerid], name, text);
    mysql_tquery(g_SQL, query, "BR_OnMarketPostCreated", "ii", playerid, gSessionToken[playerid]);
    gBRMarketLastPost[playerid] = gettime();
    SaveCharacter(playerid);
    BR_UINotify(playerid, "ќбъ€вление отправлено на городскую доску. —рок публикации Ч 24 часа.", BR_UI_COLOR_GREEN);
    return 1;
}

public BR_OnMarketPostCreated(playerid, sessionToken)
{
    if (!IsValidLoggedPlayer(playerid) || gSessionToken[playerid] != sessionToken) return 1;
    return 1;
}

stock BR_MarketShow(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    mysql_tquery(g_SQL,
        "SELECT `id`,`seller_account_id`,`seller_name`,`message` FROM `br_market_ads` WHERE `active`=1 AND `expires_at`>CURRENT_TIMESTAMP ORDER BY `created_at` DESC LIMIT 12",
        "BR_OnMarketListLoaded", "ii", playerid, gSessionToken[playerid]);
    return 1;
}

public BR_OnMarketListLoaded(playerid, sessionToken)
{
    if (!IsValidLoggedPlayer(playerid) || gSessionToken[playerid] != sessionToken) return 1;
    new rows, body[1800], line[160];
    cache_get_row_count(rows);
    gBRMarketCacheCount[playerid] = 0;
    body[0] = EOS;
    for (new row = 0; row < rows && row < BR_MARKET_MAX_CACHE; row++)
    {
        new index = gBRMarketCacheCount[playerid]++;
        cache_get_value_name_int(row, "id", gBRMarketCacheID[playerid][index]);
        cache_get_value_name_int(row, "seller_account_id", gBRMarketCacheSeller[playerid][index]);
        cache_get_value_name(row, "seller_name", gBRMarketCacheName[playerid][index], MAX_PLAYER_NAME);
        cache_get_value_name(row, "message", gBRMarketCacheText[playerid][index], 128);
        format(line, sizeof(line), "%d. %s Ч %s\n", index + 1, gBRMarketCacheName[playerid][index], gBRMarketCacheText[playerid][index]);
        if (strlen(body) + strlen(line) < sizeof(body)) strcat(body, line, sizeof(body));
    }
    if (!strlen(body)) format(body, sizeof(body), "јктивных объ€влений пока нет.");
    ShowPlayerDialog(playerid, BR_MARKET_DIALOG_LIST, DIALOG_STYLE_LIST,
        "BLINK MARKET  /  √ќ–ќƒ— јя ƒќ— ј", body, "ќткрыть", "«акрыть");
    return 1;
}

stock BR_MarketContact(playerid, cacheIndex)
{
    if (!IsValidLoggedPlayer(playerid) || cacheIndex < 0 || cacheIndex >= gBRMarketCacheCount[playerid]) return 0;
    new accountid = gBRMarketCacheSeller[playerid][cacheIndex], targetid = INVALID_PLAYER_ID;
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (IsValidLoggedPlayer(i) && gAccountID[i] == accountid) { targetid = i; break; }
    }
    if (targetid == INVALID_PLAYER_ID)
        return BR_UINotify(playerid, "јвтор объ€влени€ сейчас не в сети.", BR_UI_COLOR_GOLD);
    if (targetid == playerid)
        return BR_UINotify(playerid, "Ёто ваше объ€вление.", BR_UI_COLOR_GOLD);
    new message[128], name[MAX_PLAYER_NAME];
    GetPlayerName(playerid, name, sizeof(name));
    format(message, sizeof(message), "јвтор объ€влени€ %s получил запрос св€зи от %s. ID: %d.",
        gBRMarketCacheName[playerid][cacheIndex], name, playerid);
    BR_UINotify(targetid, message, BR_UI_COLOR_GOLD);
    format(message, sizeof(message), "јвтор объ€влени€: %s (%d). ћожете св€затьс€ через /sms %d [текст].",
        gBRMarketCacheName[playerid][cacheIndex], targetid, targetid);
    return BR_UINotify(playerid, message, BR_UI_COLOR_GREEN), 1;
}

stock BR_MarketRemove(playerid, adID)
{
    if (!IsValidLoggedPlayer(playerid) || adID <= 0) return 0;
    new query[192];
    mysql_format(g_SQL, query, sizeof(query),
        "UPDATE `br_market_ads` SET `active`=0 WHERE `id`=%d AND `seller_account_id`=%d",
        adID, gAccountID[playerid]);
    mysql_tquery(g_SQL, query);
    return BR_UINotify(playerid, "«апрос на сн€тие объ€влени€ отправлен.", BR_UI_COLOR_GREEN), 1;
}

stock BR_MarketDialogResponse(playerid, dialogid, response, listitem)
{
    if (dialogid != BR_MARKET_DIALOG_LIST) return 0;
    if (!response) return 1;
    if (listitem < 0 || listitem >= gBRMarketCacheCount[playerid]) return 1;
    return BR_MarketContact(playerid, listitem);
}

stock BR_MarketCommand(playerid, const cmd[], const args[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (!strcmp(cmd, "/market", true) || !strcmp(cmd, "/ads", true)) return BR_MarketShow(playerid);
    if (!strcmp(cmd, "/ad", true) || !strcmp(cmd, "/marketpost", true))
    {
        new text[128]; GetRemaining(args, 0, text, sizeof(text));
        if (!strlen(text)) return SendClientMessage(playerid, COLOR_ORANGE, "»спользование: /ad [текст объ€влени€ 8-120 символов]."), 1;
        return BR_MarketPost(playerid, text);
    }
    if (!strcmp(cmd, "/marketremove", true))
    {
        new index, idToken[16]; index = 0; GetToken(args, index, idToken, sizeof(idToken));
        if (!strlen(idToken)) return SendClientMessage(playerid, COLOR_ORANGE, "»спользование: /marketremove [ID объ€влени€]."), 1;
        return BR_MarketRemove(playerid, strval(idToken));
    }
    return 0;
}

stock BR_MarketOnConnect(playerid) { return BR_MarketReset(playerid); }
stock BR_MarketOnDisconnect(playerid) { return BR_MarketReset(playerid); }
