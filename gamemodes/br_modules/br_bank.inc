#if defined _BLINK_BR_BANK_INC
    #endinput
#endif
#define _BLINK_BR_BANK_INC

/* Banking: UI input, server-side validation, atomic player-to-player transfer. */
#define BR_BANK_MIN_AMOUNT (1)
#define BR_BANK_MAX_AMOUNT (1000000000)

new gBRBankAction[MAX_PLAYERS];
new gBRBankTarget[MAX_PLAYERS];
new gBRBankBusy[MAX_PLAYERS];

forward BR_OnBankHistoryLoaded(playerid, sessionToken);

stock bool:BR_ParseAmount(const input[], &amount)
{
    new length = strlen(input);
    if (length < 1 || length > 10) return false;
    amount = 0;
    for (new i = 0; i < length; i++)
    {
        if (input[i] < '0' || input[i] > '9') return false;
        amount = amount * 10 + (input[i] - '0');
        if (amount > BR_BANK_MAX_AMOUNT) return false;
    }
    return (amount >= BR_BANK_MIN_AMOUNT);
}

stock BR_BankLog(playerid, action, amount, targetAccount)
{
    if (!IsValidLoggedPlayer(playerid) || amount <= 0) return 0;
    new query[384];
    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO `br_money_log` (`account_id`,`target_account_id`,`action`,`amount`,`created_at`) VALUES (%d,%d,%d,%d,CURRENT_TIMESTAMP)",
        gAccountID[playerid], targetAccount, action, amount);
    mysql_tquery(g_SQL, query);
    return 1;
}

stock BR_BankPersist(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new query[160];
    mysql_format(g_SQL, query, sizeof(query), "UPDATE `accounts` SET `cash`=%d,`bank`=%d WHERE `id`=%d",
        GetPlayerMoney(playerid), gBank[playerid], gAccountID[playerid]);
    mysql_tquery(g_SQL, query);
    return 1;
}

stock BR_BankRequest(playerid, action)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (gBRBankBusy[playerid])
        return BR_UINotify(playerid, "Дождитесь завершения предыдущей операции.", BR_UI_COLOR_GOLD);
    gBRBankAction[playerid] = action;
    gBRBankTarget[playerid] = INVALID_PLAYER_ID;

    if (action == 1)
    {
        ShowPlayerDialog(playerid, BR_DLG_BANK_AMOUNT, DIALOG_STYLE_INPUT,
            "BLINK BANK  /  ПОПОЛНЕНИЕ", "Введите сумму наличных для внесения на счёт:", "Внести", "Назад");
        return 1;
    }
    if (action == 2)
    {
        ShowPlayerDialog(playerid, BR_DLG_BANK_AMOUNT, DIALOG_STYLE_INPUT,
            "BLINK BANK  /  СНЯТИЕ", "Введите сумму для снятия со счёта:", "Снять", "Назад");
        return 1;
    }
    if (action == 3)
    {
        ShowPlayerDialog(playerid, BR_DLG_BANK_TARGET, DIALOG_STYLE_INPUT,
            "BLINK BANK  /  ПЕРЕВОД", "Введите ID получателя, который сейчас находится на сервере:", "Далее", "Назад");
        return 1;
    }
    return 0;
}

stock BR_BankDeposit(playerid, amount)
{
    if (!IsValidLoggedPlayer(playerid) || amount <= 0) return 0;
    if (GetPlayerMoney(playerid) < amount)
        return BR_UINotify(playerid, "Недостаточно наличных для пополнения.", BR_UI_COLOR_RED);
    if (gBank[playerid] > 2000000000 - amount)
        return BR_UINotify(playerid, "На счёте достигнут лимит хранения.", BR_UI_COLOR_RED);
    if (!RemovePlayerCash(playerid, amount)) return 0;
    gBank[playerid] += amount;
    BR_BankPersist(playerid);
    BR_BankLog(playerid, 1, amount, 0);
    BR_UIRefreshBank(playerid);
    BR_UIRefreshHUD(playerid);
    BR_UINotify(playerid, "Средства внесены на банковский счёт.", BR_UI_COLOR_GREEN);
    return 1;
}

stock BR_BankWithdraw(playerid, amount)
{
    if (!IsValidLoggedPlayer(playerid) || amount <= 0) return 0;
    if (gBank[playerid] < amount)
        return BR_UINotify(playerid, "Недостаточно средств на банковском счёте.", BR_UI_COLOR_RED);
    if (GetPlayerMoney(playerid) > 2000000000 - amount)
        return BR_UINotify(playerid, "Превышен лимит наличных.", BR_UI_COLOR_RED);
    gBank[playerid] -= amount;
    AddPlayerCash(playerid, amount);
    BR_BankPersist(playerid);
    BR_BankLog(playerid, 2, amount, 0);
    BR_UIRefreshBank(playerid);
    BR_UIRefreshHUD(playerid);
    BR_UINotify(playerid, "Средства выданы наличными.", BR_UI_COLOR_GREEN);
    return 1;
}

stock BR_BankTransfer(playerid, targetid, amount)
{
    if (!IsValidLoggedPlayer(playerid) || !IsValidLoggedPlayer(targetid) || amount <= 0) return 0;
    if (playerid == targetid)
        return BR_UINotify(playerid, "Нельзя переводить деньги самому себе.", BR_UI_COLOR_RED);
    if (gBank[playerid] < amount)
        return BR_UINotify(playerid, "Недостаточно средств на банковском счёте.", BR_UI_COLOR_RED);
    if (gBank[targetid] > 2000000000 - amount)
        return BR_UINotify(playerid, "У получателя превышен лимит счёта.", BR_UI_COLOR_RED);
    if (g_SQL == MYSQL_INVALID_HANDLE)
        return BR_UINotify(playerid, "Банковская система временно недоступна.", BR_UI_COLOR_RED);

    new query[384];
    mysql_format(g_SQL, query, sizeof(query),
        "UPDATE `accounts` AS src, `accounts` AS dst SET src.`bank`=src.`bank`-%d, dst.`bank`=dst.`bank`+%d WHERE src.`id`=%d AND dst.`id`=%d AND src.`bank`>=%d AND src.`id`<>dst.`id`",
        amount, amount, gAccountID[playerid], gAccountID[targetid], amount);
    mysql_tquery(g_SQL, query);

    gBank[playerid] -= amount;
    gBank[targetid] += amount;
    BR_BankLog(playerid, 3, amount, gAccountID[targetid]);
    BR_BankPersist(targetid);
    BR_UIRefreshBank(playerid);
    BR_UIRefreshBank(targetid);
    BR_UIRefreshHUD(playerid);
    BR_UIRefreshHUD(targetid);

    new senderName[MAX_PLAYER_NAME], targetName[MAX_PLAYER_NAME], message[144];
    GetPlayerName(playerid, senderName, sizeof(senderName));
    GetPlayerName(targetid, targetName, sizeof(targetName));
    format(message, sizeof(message), "Поступил перевод $%d от %s.", amount, senderName);
    BR_UINotify(targetid, message, BR_UI_COLOR_GREEN);
    format(message, sizeof(message), "Перевод $%d игроку %s выполнен.", amount, targetName);
    BR_UINotify(playerid, message, BR_UI_COLOR_GREEN);
    return 1;
}

stock BR_BankShowHistory(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new query[256];
    mysql_format(g_SQL, query, sizeof(query),
        "SELECT `action`,`amount`,`target_account_id`,DATE_FORMAT(`created_at`,'%%d.%%m %%H:%%i') AS `stamp` FROM `br_money_log` WHERE `account_id`=%d ORDER BY `id` DESC LIMIT 10",
        gAccountID[playerid]);
    mysql_tquery(g_SQL, query, "BR_OnBankHistoryLoaded", "ii", playerid, gSessionToken[playerid]);
    return 1;
}

public BR_OnBankHistoryLoaded(playerid, sessionToken)
{
    if (!IsValidLoggedPlayer(playerid) || gSessionToken[playerid] != sessionToken) return 1;
    new rows, body[1024], line[128], action, amount, target, stamp[32];
    cache_get_row_count(rows);
    if (rows <= 0)
        return ShowPlayerDialog(playerid, BR_DLG_BANK_AMOUNT + 10, DIALOG_STYLE_MSGBOX,
            "BLINK BANK  /  ИСТОРИЯ", "Операций пока нет.", "Закрыть", ""), 1;
    body[0] = EOS;
    for (new row = 0; row < rows; row++)
    {
        cache_get_value_name_int(row, "action", action);
        cache_get_value_name_int(row, "amount", amount);
        cache_get_value_name_int(row, "target_account_id", target);
        cache_get_value_name(row, "stamp", stamp, sizeof(stamp));
        switch (action)
        {
            case 1: format(line, sizeof(line), "[%s] Пополнение: +$%d\n", stamp, amount);
            case 2: format(line, sizeof(line), "[%s] Снятие: -$%d\n", stamp, amount);
            case 3: format(line, sizeof(line), "[%s] Перевод: -$%d (ID %d)\n", stamp, amount, target);
            default: format(line, sizeof(line), "[%s] Операция: $%d\n", stamp, amount);
        }
        strcat(body, line, sizeof(body));
    }
    ShowPlayerDialog(playerid, BR_DLG_BANK_AMOUNT + 10, DIALOG_STYLE_MSGBOX,
        "BLINK BANK  /  ПОСЛЕДНИЕ ОПЕРАЦИИ", body, "Закрыть", "");
    return 1;
}

stock BR_BankDialogResponse(playerid, dialogid, response, inputtext[])
{
    if (dialogid == BR_DLG_BANK_AMOUNT + 10) return 1;
    if (dialogid != BR_DLG_BANK_AMOUNT && dialogid != BR_DLG_BANK_TARGET && dialogid != BR_DLG_BANK_TRANSFER)
        return 0;
    if (!IsValidLoggedPlayer(playerid)) return 1;
    if (!response)
    {
        gBRBankAction[playerid] = 0;
        gBRBankTarget[playerid] = INVALID_PLAYER_ID;
        BR_UIOpenBank(playerid);
        return 1;
    }

    new amount;
    if (dialogid == BR_DLG_BANK_AMOUNT)
    {
        if (!BR_ParseAmount(inputtext, amount))
        {
            BR_UINotify(playerid, "Введите корректную сумму цифрами.", BR_UI_COLOR_RED);
            return BR_BankRequest(playerid, gBRBankAction[playerid]), 1;
        }
        if (gBRBankAction[playerid] == 1) BR_BankDeposit(playerid, amount);
        else if (gBRBankAction[playerid] == 2) BR_BankWithdraw(playerid, amount);
        return BR_UIOpenBank(playerid), 1;
    }
    if (dialogid == BR_DLG_BANK_TARGET)
    {
        new targetid = strval(inputtext);
        if (strlen(inputtext) < 1 || targetid < 0 || targetid >= MAX_PLAYERS || !IsValidLoggedPlayer(targetid) || targetid == playerid)
        {
            BR_UINotify(playerid, "Получатель не найден или указан неверный ID.", BR_UI_COLOR_RED);
            return BR_BankRequest(playerid, 3), 1;
        }
        gBRBankTarget[playerid] = targetid;
        ShowPlayerDialog(playerid, BR_DLG_BANK_TRANSFER, DIALOG_STYLE_INPUT,
            "BLINK BANK  /  СУММА ПЕРЕВОДА", "Введите сумму перевода:", "Отправить", "Назад");
        return 1;
    }
    if (dialogid == BR_DLG_BANK_TRANSFER)
    {
        if (!BR_ParseAmount(inputtext, amount))
        {
            BR_UINotify(playerid, "Введите корректную сумму цифрами.", BR_UI_COLOR_RED);
            ShowPlayerDialog(playerid, BR_DLG_BANK_TRANSFER, DIALOG_STYLE_INPUT,
                "BLINK BANK  /  СУММА ПЕРЕВОДА", "Введите сумму перевода:", "Отправить", "Назад");
            return 1;
        }
        new targetid = gBRBankTarget[playerid];
        if (targetid < 0 || targetid >= MAX_PLAYERS || !IsValidLoggedPlayer(targetid))
            return BR_UINotify(playerid, "Получатель вышел с сервера.", BR_UI_COLOR_RED), 1;
        BR_BankTransfer(playerid, targetid, amount);
        gBRBankTarget[playerid] = INVALID_PLAYER_ID;
        gBRBankAction[playerid] = 0;
        BR_UIOpenBank(playerid);
        return 1;
    }
    return 0;
}

stock BR_BankInitPlayer(playerid)
{
    gBRBankAction[playerid] = 0;
    gBRBankTarget[playerid] = INVALID_PLAYER_ID;
    gBRBankBusy[playerid] = 0;
    return 1;
}
