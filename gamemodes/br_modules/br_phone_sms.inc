#if defined _BLINK_BR_PHONE_SMS_INC
    #endinput
#endif
#define _BLINK_BR_PHONE_SMS_INC

#define BR_PHONE_DIALOG_INBOX       (5400)
#define BR_PHONE_DIALOG_MESSAGE     (5401)
#define BR_PHONE_DIALOG_CONTACTS    (5402)
#define BR_PHONE_DIALOG_ADD_CONTACT (5403)
#define BR_PHONE_MAX_BODY           (160)
#define BR_PHONE_CALL_TIMEOUT       (45000)

new gBRPhoneCallPeer[MAX_PLAYERS];
new gBRPhoneCallStarted[MAX_PLAYERS];
new gBRPhonePendingContact[MAX_PLAYERS];
new gBRPhonePendingMessage[MAX_PLAYERS];
new gBRPhoneInboxPage[MAX_PLAYERS];
new gBRPhoneLastSMS[MAX_PLAYERS];
new gBRPhoneLastCallTick[MAX_PLAYERS];
new gBRPhoneUnreadCount[MAX_PLAYERS];
new gBRPhoneCallTimer[MAX_PLAYERS];
new gBRPhoneMessageCache[MAX_PLAYERS][10];
new gBRPhoneMessageSender[MAX_PLAYERS][10];
new gBRPhoneMessageRead[MAX_PLAYERS][10];
new gBRPhoneMessageText[MAX_PLAYERS][10][BR_PHONE_MAX_BODY + 1];
new gBRPhoneMessageDate[MAX_PLAYERS][10][24];
new gBRPhoneContactAccount[MAX_PLAYERS][20];
new gBRPhoneContactName[MAX_PLAYERS][20][32];
new gBRPhoneContactCount[MAX_PLAYERS];

forward BR_OnPhoneInboxLoaded(playerid, sessionToken);
forward BR_OnPhoneContactsLoaded(playerid, sessionToken);
forward BR_OnPhoneMessageLoaded(playerid, sessionToken, messageid);
forward BR_OnPhoneUnreadLoaded(playerid, sessionToken);
forward BR_PhoneCallTimeout(playerid, peerid, startedAt);

stock BR_PhoneReset(playerid)
{
    gBRPhoneCallPeer[playerid] = INVALID_PLAYER_ID;
    gBRPhoneCallStarted[playerid] = 0;
    gBRPhonePendingContact[playerid] = 0;
    gBRPhonePendingMessage[playerid] = 0;
    gBRPhoneInboxPage[playerid] = 0;
    gBRPhoneLastSMS[playerid] = 0;
    gBRPhoneLastCallTick[playerid] = 0;
    gBRPhoneUnreadCount[playerid] = 0;
    gBRPhoneCallTimer[playerid] = 0;
    gBRPhoneContactCount[playerid] = 0;
    for (new i = 0; i < 10; i++)
    {
        gBRPhoneMessageCache[playerid][i] = 0;
        gBRPhoneMessageSender[playerid][i] = 0;
        gBRPhoneMessageRead[playerid][i] = 0;
        gBRPhoneMessageText[playerid][i][0] = EOS;
        gBRPhoneMessageDate[playerid][i][0] = EOS;
    }
    for (new i = 0; i < 20; i++)
    {
        gBRPhoneContactAccount[playerid][i] = 0;
        gBRPhoneContactName[playerid][i][0] = EOS;
    }
    return 1;
}

stock BR_PhoneInitPlayer(playerid)
{
    BR_PhoneReset(playerid);
    return 1;
}

stock BR_PhoneOnLogin(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new query[256];
    mysql_format(g_SQL, query, sizeof(query),
        "SELECT COUNT(*) AS `unread` FROM `br_phone_messages` WHERE `receiver_account_id`=%d AND `is_read`=0",
        gAccountID[playerid]);
    mysql_tquery(g_SQL, query, "BR_OnPhoneUnreadLoaded", "ii", playerid, gSessionToken[playerid]);
    return 1;
}

stock BR_PhoneSendSMS(playerid, targetid, const body[])
{
    if (!IsValidLoggedPlayer(playerid) || !IsValidLoggedPlayer(targetid) || targetid == playerid)
        return 0;
    if (strlen(body) < 1 || strlen(body) > BR_PHONE_MAX_BODY)
        return BR_UINotify(playerid, "Сообщение должно содержать от 1 до 160 символов.", BR_UI_COLOR_RED), 0;
    if (GetTickCount() - gBRPhoneLastSMS[playerid] < 3000 && gBRPhoneLastSMS[playerid] != 0)
        return BR_UINotify(playerid, "Не отправляйте сообщения слишком часто.", BR_UI_COLOR_GOLD), 0;
    new query[512], senderName[MAX_PLAYER_NAME], message[192];
    GetPlayerName(playerid, senderName, sizeof(senderName));
    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO `br_phone_messages` (`sender_account_id`,`receiver_account_id`,`sender_name`,`body`,`is_read`,`created_at`) VALUES (%d,%d,'%e','%e',0,CURRENT_TIMESTAMP)",
        gAccountID[playerid], gAccountID[targetid], senderName, body);
    mysql_tquery(g_SQL, query);
    gBRPhoneLastSMS[playerid] = GetTickCount();
    gBRPhoneUnreadCount[targetid]++;
    format(message, sizeof(message), "Новое SMS от %s: %s", senderName, body);
    BR_UINotify(targetid, message, BR_UI_COLOR_GOLD);
    format(message, sizeof(message), "SMS отправлено игроку %d.", targetid);
    BR_UINotify(playerid, message, BR_UI_COLOR_GREEN);
    return 1;
}

stock BR_PhoneShowInbox(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new query[384];
    mysql_format(g_SQL, query, sizeof(query),
        "SELECT `id`,`sender_account_id`,`body`,`is_read`,DATE_FORMAT(`created_at`,'%%d.%%m %%H:%%i') AS `stamp` FROM `br_phone_messages` WHERE `receiver_account_id`=%d ORDER BY `id` DESC LIMIT 10",
        gAccountID[playerid]);
    mysql_tquery(g_SQL, query, "BR_OnPhoneInboxLoaded", "ii", playerid, gSessionToken[playerid]);
    BR_UINotify(playerid, "Загружаем входящие сообщения...", BR_UI_COLOR_GOLD);
    return 1;
}

public BR_OnPhoneInboxLoaded(playerid, sessionToken)
{
    if (!IsValidLoggedPlayer(playerid) || gSessionToken[playerid] != sessionToken) return 1;
    new rows, body[1024], line[192], senderid, messageid, readFlag;
    new stamp[24], text[BR_PHONE_MAX_BODY + 1];
    cache_get_row_count(rows);
    gBRPhoneInboxPage[playerid] = rows;
    body[0] = EOS;
    for (new row = 0; row < rows && row < 10; row++)
    {
        cache_get_value_name_int(row, "id", messageid);
        cache_get_value_name_int(row, "sender_account_id", senderid);
        cache_get_value_name_int(row, "is_read", readFlag);
        cache_get_value_name(row, "body", text, sizeof(text));
        cache_get_value_name(row, "stamp", stamp, sizeof(stamp));
        gBRPhoneMessageCache[playerid][row] = messageid;
        gBRPhoneMessageSender[playerid][row] = senderid;
        gBRPhoneMessageRead[playerid][row] = readFlag;
        format(gBRPhoneMessageText[playerid][row], BR_PHONE_MAX_BODY + 1, "%s", text);
        format(gBRPhoneMessageDate[playerid][row], 24, "%s", stamp);
        format(line, sizeof(line), "%s [%s] ID:%d | %s\n", readFlag ? "" : "[NEW]", stamp, messageid, text);
        strcat(body, line, sizeof(body));
    }
    if (rows == 0) format(body, sizeof(body), "Входящих сообщений пока нет.");
    ShowPlayerDialog(playerid, BR_PHONE_DIALOG_INBOX, DIALOG_STYLE_LIST,
        "BLINK MOBILE  /  ВХОДЯЩИЕ", body, "Открыть", "Назад");
    return 1;
}

stock BR_PhoneReadMessage(playerid, messageid)
{
    if (!IsValidLoggedPlayer(playerid) || messageid <= 0) return 0;
    new query[384];
    mysql_format(g_SQL, query, sizeof(query),
        "SELECT `id`,`sender_name`,`body`,DATE_FORMAT(`created_at`,'%%d.%%m.%%Y %%H:%%i') AS `stamp` FROM `br_phone_messages` WHERE `id`=%d AND `receiver_account_id`=%d LIMIT 1",
        messageid, gAccountID[playerid]);
    mysql_tquery(g_SQL, query, "BR_OnPhoneMessageLoaded", "iii", playerid, gSessionToken[playerid], messageid);
    return 1;
}

public BR_OnPhoneMessageLoaded(playerid, sessionToken, messageid)
{
    if (!IsValidLoggedPlayer(playerid) || gSessionToken[playerid] != sessionToken) return 1;
    new rows, sender[MAX_PLAYER_NAME], body[BR_PHONE_MAX_BODY + 1], stamp[24], title[96], query[256];
    cache_get_row_count(rows);
    if (rows < 1) return BR_UINotify(playerid, "Сообщение не найдено.", BR_UI_COLOR_RED), 1;
    cache_get_value_name(0, "sender_name", sender, sizeof(sender));
    cache_get_value_name(0, "body", body, sizeof(body));
    cache_get_value_name(0, "stamp", stamp, sizeof(stamp));
    format(title, sizeof(title), "SMS  /  %s  /  %s", sender, stamp);
    ShowPlayerDialog(playerid, BR_PHONE_DIALOG_MESSAGE, DIALOG_STYLE_MSGBOX, title, body, "Удалить", "Назад");
    gBRPhonePendingMessage[playerid] = messageid;
    mysql_format(g_SQL, query, sizeof(query),
        "UPDATE `br_phone_messages` SET `is_read`=1 WHERE `id`=%d AND `receiver_account_id`=%d",
        messageid, gAccountID[playerid]);
    mysql_tquery(g_SQL, query);
    if (gBRPhoneUnreadCount[playerid] > 0) gBRPhoneUnreadCount[playerid]--;
    return 1;
}

stock BR_PhoneDeleteMessage(playerid, messageid)
{
    if (!IsValidLoggedPlayer(playerid) || messageid <= 0) return 0;
    new query[256];
    mysql_format(g_SQL, query, sizeof(query),
        "DELETE FROM `br_phone_messages` WHERE `id`=%d AND `receiver_account_id`=%d",
        messageid, gAccountID[playerid]);
    mysql_tquery(g_SQL, query);
    gBRPhonePendingMessage[playerid] = 0;
    return BR_UINotify(playerid, "Сообщение удалено.", BR_UI_COLOR_GREEN);
}

stock BR_PhoneShowContacts(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new query[256];
    mysql_format(g_SQL, query, sizeof(query),
        "SELECT `contact_account_id`,`contact_name` FROM `br_phone_contacts` WHERE `owner_account_id`=%d ORDER BY `contact_name` ASC LIMIT 20",
        gAccountID[playerid]);
    mysql_tquery(g_SQL, query, "BR_OnPhoneContactsLoaded", "ii", playerid, gSessionToken[playerid]);
    return 1;
}

public BR_OnPhoneContactsLoaded(playerid, sessionToken)
{
    if (!IsValidLoggedPlayer(playerid) || gSessionToken[playerid] != sessionToken) return 1;
    new rows, body[768], line[96];
    cache_get_row_count(rows);
    gBRPhoneContactCount[playerid] = rows;
    body[0] = EOS;
    for (new row = 0; row < rows && row < 20; row++)
    {
        cache_get_value_name_int(row, "contact_account_id", gBRPhoneContactAccount[playerid][row]);
        cache_get_value_name(row, "contact_name", gBRPhoneContactName[playerid][row], 32);
        format(line, sizeof(line), "%s  /  #%d\n", gBRPhoneContactName[playerid][row], gBRPhoneContactAccount[playerid][row]);
        strcat(body, line, sizeof(body));
    }
    if (rows == 0) format(body, sizeof(body), "Контактов пока нет. Добавьте их командой /contactadd.");
    ShowPlayerDialog(playerid, BR_PHONE_DIALOG_CONTACTS, DIALOG_STYLE_LIST,
        "BLINK MOBILE  /  КОНТАКТЫ", body, "SMS", "Закрыть");
    return 1;
}

stock BR_PhoneAddContact(playerid, targetid, const alias[])
{
    if (!IsValidLoggedPlayer(playerid) || !IsValidLoggedPlayer(targetid) || targetid == playerid) return 0;
    if (strlen(alias) < 2 || strlen(alias) > 24) return BR_UINotify(playerid, "Имя контакта должно содержать 2-24 символа.", BR_UI_COLOR_RED), 0;
    new query[384];
    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO `br_phone_contacts` (`owner_account_id`,`contact_account_id`,`contact_name`) VALUES (%d,%d,'%e') ON DUPLICATE KEY UPDATE `contact_name`=VALUES(`contact_name`)",
        gAccountID[playerid], gAccountID[targetid], alias);
    mysql_tquery(g_SQL, query);
    return BR_UINotify(playerid, "Контакт сохранён в телефонной книге.", BR_UI_COLOR_GREEN);
}

stock BR_PhoneRemoveContact(playerid, targetAccount)
{
    if (!IsValidLoggedPlayer(playerid) || targetAccount <= 0) return 0;
    new query[256];
    mysql_format(g_SQL, query, sizeof(query),
        "DELETE FROM `br_phone_contacts` WHERE `owner_account_id`=%d AND `contact_account_id`=%d",
        gAccountID[playerid], targetAccount);
    mysql_tquery(g_SQL, query);
    return BR_UINotify(playerid, "Контакт удалён.", BR_UI_COLOR_GOLD);
}

stock BR_PhoneCallBegin(playerid, targetid)
{
    if (!IsValidLoggedPlayer(playerid) || !IsValidLoggedPlayer(targetid) || targetid == playerid) return 0;
    if (gBRPhoneCallPeer[playerid] != INVALID_PLAYER_ID || gBRPhoneCallPeer[targetid] != INVALID_PLAYER_ID)
        return BR_UINotify(playerid, "Один из абонентов уже занят.", BR_UI_COLOR_RED), 0;
    if (GetPlayerVirtualWorld(playerid) != GetPlayerVirtualWorld(targetid) || GetPlayerInterior(playerid) != GetPlayerInterior(targetid))
        return BR_UINotify(playerid, "Абонент недоступен.", BR_UI_COLOR_RED), 0;
    if (GetTickCount() - gBRPhoneLastCallTick[playerid] < 10000 && gBRPhoneLastCallTick[playerid] != 0)
        return BR_UINotify(playerid, "Подождите перед следующим вызовом.", BR_UI_COLOR_GOLD), 0;
    gBRPhoneCallPeer[playerid] = targetid;
    gBRPhoneCallPeer[targetid] = playerid;
    gBRPhoneCallStarted[playerid] = gettime();
    gBRPhoneCallStarted[targetid] = gettime();
    gBRPhoneLastCallTick[playerid] = GetTickCount();
    gBRPhoneCallTimer[playerid] = SetTimerEx("BR_PhoneCallTimeout", BR_PHONE_CALL_TIMEOUT, false, "iii", playerid, targetid, gettime());
    new name[MAX_PLAYER_NAME], targetName[MAX_PLAYER_NAME], message[128];
    GetPlayerName(playerid, name, sizeof(name));
    GetPlayerName(targetid, targetName, sizeof(targetName));
    format(message, sizeof(message), "Входящий вызов от %s. Ответьте /answer или отклоните /hangup.", name);
    BR_UINotify(targetid, message, BR_UI_COLOR_GOLD);
    format(message, sizeof(message), "Вызов игроку %s начат. /hangup — завершить.", targetName);
    return BR_UINotify(playerid, message, BR_UI_COLOR_GREEN);
}

stock BR_PhoneCallEnd(playerid, const reason[])
{
    if (playerid < 0 || playerid >= MAX_PLAYERS) return 0;
    new peerid = gBRPhoneCallPeer[playerid], message[128];
    if (gBRPhoneCallTimer[playerid]) KillTimer(gBRPhoneCallTimer[playerid]);
    gBRPhoneCallTimer[playerid] = 0;
    gBRPhoneCallPeer[playerid] = INVALID_PLAYER_ID;
    gBRPhoneCallStarted[playerid] = 0;
    if (peerid >= 0 && peerid < MAX_PLAYERS && gBRPhoneCallPeer[peerid] == playerid)
    {
        if (gBRPhoneCallTimer[peerid]) KillTimer(gBRPhoneCallTimer[peerid]);
        gBRPhoneCallTimer[peerid] = 0;
        gBRPhoneCallPeer[peerid] = INVALID_PLAYER_ID;
        gBRPhoneCallStarted[peerid] = 0;
        if (IsValidLoggedPlayer(peerid))
        {
            format(message, sizeof(message), "Звонок завершён: %s.", reason);
            BR_UINotify(peerid, message, BR_UI_COLOR_GOLD);
        }
    }
    if (IsValidLoggedPlayer(playerid))
    {
        format(message, sizeof(message), "Звонок завершён: %s.", reason);
        BR_UINotify(playerid, message, BR_UI_COLOR_GOLD);
    }
    return 1;
}

public BR_PhoneCallTimeout(playerid, peerid, startedAt)
{
    if (playerid < 0 || playerid >= MAX_PLAYERS || peerid < 0 || peerid >= MAX_PLAYERS) return 1;
    if (gBRPhoneCallPeer[playerid] == peerid && gBRPhoneCallStarted[playerid] == startedAt)
        BR_PhoneCallEnd(playerid, "нет ответа");
    return 1;
}

stock BR_PhoneAnswer(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new peerid = gBRPhoneCallPeer[playerid];
    if (peerid < 0 || peerid >= MAX_PLAYERS || !IsValidLoggedPlayer(peerid))
        return BR_UINotify(playerid, "Входящих вызовов нет.", BR_UI_COLOR_RED), 0;
    if (gBRPhoneCallTimer[peerid]) KillTimer(gBRPhoneCallTimer[peerid]);
    gBRPhoneCallTimer[peerid] = 0;
    BR_UINotify(playerid, "Вызов принят. Используйте /c [текст] для разговора.", BR_UI_COLOR_GREEN);
    BR_UINotify(peerid, "Абонент ответил на вызов.", BR_UI_COLOR_GREEN);
    return 1;
}

stock BR_PhoneSendCallText(playerid, const body[])
{
    if (!IsValidLoggedPlayer(playerid) || strlen(body) < 1 || strlen(body) > 120) return 0;
    new peerid = gBRPhoneCallPeer[playerid], sender[MAX_PLAYER_NAME], message[192];
    if (peerid < 0 || peerid >= MAX_PLAYERS || !IsValidLoggedPlayer(peerid))
        return BR_UINotify(playerid, "Вы не разговариваете по телефону.", BR_UI_COLOR_RED), 0;
    GetPlayerName(playerid, sender, sizeof(sender));
    format(message, sizeof(message), "[ТЕЛЕФОН] %s: %s", sender, body);
    SendClientMessage(peerid, COLOR_PURPLE, message);
    SendClientMessage(playerid, COLOR_PURPLE, message);
    return 1;
}

stock BR_PhoneEmergency(playerid, const body[])
{
    if (!IsValidLoggedPlayer(playerid) || strlen(body) < 3 || strlen(body) > 120) return 0;
    return BR_DispatchCreate(playerid, body);
}

stock BR_PhoneCommand(playerid, const cmd[], const args[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new index, token[32], targetid, alias[32], body[BR_PHONE_MAX_BODY + 1];
    if (!strcmp(cmd, "/inbox", true) || !strcmp(cmd, "/smslist", true)) return BR_PhoneShowInbox(playerid), 1;
    if (!strcmp(cmd, "/contacts", true) || !strcmp(cmd, "/phonebook", true)) return BR_PhoneShowContacts(playerid), 1;
    if (!strcmp(cmd, "/sms", true))
    {
        index = 0;
        GetToken(args, index, token, sizeof(token));
        GetRemaining(args, index, body, sizeof(body));
        targetid = strval(token);
        if (!strlen(token) || !strlen(body)) return SendUsage(playerid, "Использование: /sms [ID игрока] [текст]"), 1;
        if (targetid < 0 || targetid >= MAX_PLAYERS || !IsValidLoggedPlayer(targetid)) return BR_UINotify(playerid, "Игрок не найден.", BR_UI_COLOR_RED), 1;
        return BR_PhoneSendSMS(playerid, targetid, body), 1;
    }
    if (!strcmp(cmd, "/contactadd", true))
    {
        index = 0;
        GetToken(args, index, token, sizeof(token));
        GetToken(args, index, alias, sizeof(alias));
        targetid = strval(token);
        if (!strlen(token) || !strlen(alias) || targetid < 0 || targetid >= MAX_PLAYERS || !IsValidLoggedPlayer(targetid))
            return SendUsage(playerid, "Использование: /contactadd [ID игрока] [имя]"), 1;
        return BR_PhoneAddContact(playerid, targetid, alias), 1;
    }
    if (!strcmp(cmd, "/contactdel", true))
    {
        index = 0;
        GetToken(args, index, token, sizeof(token));
        targetid = strval(token);
        if (!strlen(token) || targetid <= 0) return SendUsage(playerid, "Использование: /contactdel [ID аккаунта]"), 1;
        return BR_PhoneRemoveContact(playerid, targetid), 1;
    }
    if (!strcmp(cmd, "/smsread", true))
    {
        index = 0; GetToken(args, index, token, sizeof(token)); targetid = strval(token);
        if (!strlen(token) || targetid <= 0) return SendUsage(playerid, "Использование: /smsread [ID сообщения]"), 1;
        return BR_PhoneReadMessage(playerid, targetid), 1;
    }
    if (!strcmp(cmd, "/smsdelete", true))
    {
        index = 0; GetToken(args, index, token, sizeof(token)); targetid = strval(token);
        if (!strlen(token) || targetid <= 0) return SendUsage(playerid, "Использование: /smsdelete [ID сообщения]"), 1;
        return BR_PhoneDeleteMessage(playerid, targetid), 1;
    }
    if (!strcmp(cmd, "/call", true))
    {
        index = 0; GetToken(args, index, token, sizeof(token)); targetid = strval(token);
        if (!strlen(token) || targetid < 0 || targetid >= MAX_PLAYERS) return SendUsage(playerid, "Использование: /call [ID игрока]"), 1;
        return BR_PhoneCallBegin(playerid, targetid), 1;
    }
    if (!strcmp(cmd, "/answer", true)) return BR_PhoneAnswer(playerid), 1;
    if (!strcmp(cmd, "/hangup", true)) return BR_PhoneCallEnd(playerid, "завершён абонентом"), 1;
    if (!strcmp(cmd, "/c", true))
    {
        if (!strlen(args)) return SendUsage(playerid, "Использование: /c [текст разговора]"), 1;
        return BR_PhoneSendCallText(playerid, args), 1;
    }
    if (!strcmp(cmd, "/112", true))
    {
        if (!strlen(args)) return SendUsage(playerid, "Использование: /112 [описание ситуации]"), 1;
        return BR_PhoneEmergency(playerid, args), 1;
    }
    return 0;
}

stock BR_PhoneDialogResponse(playerid, dialogid, response, listitem)
{
    if (dialogid == BR_PHONE_DIALOG_INBOX)
    {
        if (!response) return 1;
        if (listitem < 0 || listitem >= 10 || gBRPhoneMessageCache[playerid][listitem] <= 0) return 1;
        return BR_PhoneReadMessage(playerid, gBRPhoneMessageCache[playerid][listitem]), 1;
    }
    if (dialogid == BR_PHONE_DIALOG_MESSAGE)
    {
        if (response && gBRPhonePendingMessage[playerid] > 0)
            BR_PhoneDeleteMessage(playerid, gBRPhonePendingMessage[playerid]);
        else BR_PhoneShowInbox(playerid);
        return 1;
    }
    if (dialogid == BR_PHONE_DIALOG_CONTACTS)
    {
        if (response && listitem >= 0 && listitem < gBRPhoneContactCount[playerid])
        {
            new message[64];
            format(message, sizeof(message), "Для SMS используйте /sms [ID игрока] [текст]. Контакт #%d.", gBRPhoneContactAccount[playerid][listitem]);
            BR_UINotify(playerid, message, BR_UI_COLOR_GOLD);
        }
        return 1;
    }
    return 0;
}

stock BR_PhoneOnDisconnect(playerid)
{
    if (gBRPhoneCallPeer[playerid] != INVALID_PLAYER_ID) BR_PhoneCallEnd(playerid, "абонент отключился");
    if (gBRPhoneCallTimer[playerid]) KillTimer(gBRPhoneCallTimer[playerid]);
    gBRPhoneCallTimer[playerid] = 0;
    return 1;
}

public BR_OnPhoneUnreadLoaded(playerid, sessionToken)
{
    if (!IsValidLoggedPlayer(playerid) || gSessionToken[playerid] != sessionToken) return 1;
    cache_get_value_name_int(0, "unread", gBRPhoneUnreadCount[playerid]);
    return 1;
}
