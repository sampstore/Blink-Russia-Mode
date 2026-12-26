#if defined _BLINK_BR_QUESTS_INC
    #endinput
#endif
#define _BLINK_BR_QUESTS_INC

#define BR_QUEST_COUNT          (3)
#define BR_QUEST_DAILY_DIALOG   (5600)
#define BR_ACHIEVEMENT_DIALOG   (5601)
#define BR_QUEST_EVENT_JOB      (1)
#define BR_QUEST_EVENT_BANK     (2)
#define BR_QUEST_EVENT_DRIVE    (3)
#define BR_QUEST_EVENT_CHAT     (4)
#define BR_QUEST_EVENT_SHOP     (5)
#define BR_QUEST_EVENT_REPORT   (6)
#define BR_QUEST_EVENT_PROPERTY (7)

new gBRQuestDay[MAX_PLAYERS];
new gBRQuestProgress[MAX_PLAYERS][BR_QUEST_COUNT];
new gBRQuestClaimed[MAX_PLAYERS][BR_QUEST_COUNT];
new gBRQuestTarget[MAX_PLAYERS][BR_QUEST_COUNT];
new gBRQuestReward[MAX_PLAYERS][BR_QUEST_COUNT];
new gBRQuestReady[MAX_PLAYERS];
new gBRAchievementFlags[MAX_PLAYERS][16];
new gBRAchievementCount[MAX_PLAYERS];
new gBRDailyRewardClaimed[MAX_PLAYERS];
new gBRQuestLastUpdate[MAX_PLAYERS];

forward BR_OnQuestDataLoaded(playerid, sessionToken);
forward BR_OnAchievementListLoaded(playerid, sessionToken);

stock BR_QuestDayKey()
{
    return gettime() / 86400;
}

stock BR_QuestDefinePlayer(playerid)
{
    gBRQuestDay[playerid] = BR_QuestDayKey();
    gBRQuestProgress[playerid][0] = 0;
    gBRQuestProgress[playerid][1] = 0;
    gBRQuestProgress[playerid][2] = 0;
    gBRQuestClaimed[playerid][0] = 0;
    gBRQuestClaimed[playerid][1] = 0;
    gBRQuestClaimed[playerid][2] = 0;
    gBRQuestTarget[playerid][0] = 3;
    gBRQuestTarget[playerid][1] = 2;
    gBRQuestTarget[playerid][2] = 5;
    gBRQuestReward[playerid][0] = 1200;
    gBRQuestReward[playerid][1] = 1600;
    gBRQuestReward[playerid][2] = 900;
    gBRQuestReady[playerid] = 0;
    gBRAchievementCount[playerid] = 0;
    gBRDailyRewardClaimed[playerid] = 0;
    gBRQuestLastUpdate[playerid] = 0;
    for (new i = 0; i < 16; i++) gBRAchievementFlags[playerid][i] = 0;
    return 1;
}

stock BR_QuestInitPlayer(playerid)
{
    BR_QuestDefinePlayer(playerid);
    return 1;
}

stock BR_QuestLoad(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new query[256];
    mysql_format(g_SQL, query, sizeof(query),
        "INSERT IGNORE INTO `br_player_progress` (`account_id`,`day_key`) VALUES (%d,%d)",
        gAccountID[playerid], BR_QuestDayKey());
    mysql_tquery(g_SQL, query);
    mysql_format(g_SQL, query, sizeof(query),
        "SELECT `day_key`,`q1_progress`,`q2_progress`,`q3_progress`,`q1_claimed`,`q2_claimed`,`q3_claimed`,`daily_claimed` FROM `br_player_progress` WHERE `account_id`=%d LIMIT 1",
        gAccountID[playerid]);
    mysql_tquery(g_SQL, query, "BR_OnQuestDataLoaded", "ii", playerid, gSessionToken[playerid]);
    mysql_format(g_SQL, query, sizeof(query),
        "SELECT `achievement_id` FROM `br_player_achievements` WHERE `account_id`=%d ORDER BY `achievement_id` ASC",
        gAccountID[playerid]);
    mysql_tquery(g_SQL, query, "BR_OnAchievementListLoaded", "ii", playerid, gSessionToken[playerid]);
    return 1;
}

public BR_OnQuestDataLoaded(playerid, sessionToken)
{
    if (!IsValidLoggedPlayer(playerid) || gSessionToken[playerid] != sessionToken) return 1;
    new rows, day;
    cache_get_row_count(rows);
    if (rows < 1) return 1;
    cache_get_value_name_int(0, "day_key", day);
    if (day != BR_QuestDayKey())
    {
        gBRQuestDay[playerid] = BR_QuestDayKey();
        gBRQuestProgress[playerid][0] = 0;
        gBRQuestProgress[playerid][1] = 0;
        gBRQuestProgress[playerid][2] = 0;
        gBRQuestClaimed[playerid][0] = 0;
        gBRQuestClaimed[playerid][1] = 0;
        gBRQuestClaimed[playerid][2] = 0;
        gBRDailyRewardClaimed[playerid] = 0;
        new query[256];
        mysql_format(g_SQL, query, sizeof(query),
            "UPDATE `br_player_progress` SET `day_key`=%d,`q1_progress`=0,`q2_progress`=0,`q3_progress`=0,`q1_claimed`=0,`q2_claimed`=0,`q3_claimed`=0,`daily_claimed`=0 WHERE `account_id`=%d",
            gBRQuestDay[playerid], gAccountID[playerid]);
        mysql_tquery(g_SQL, query);
    }
    else
    {
        gBRQuestDay[playerid] = day;
        cache_get_value_name_int(0, "q1_progress", gBRQuestProgress[playerid][0]);
        cache_get_value_name_int(0, "q2_progress", gBRQuestProgress[playerid][1]);
        cache_get_value_name_int(0, "q3_progress", gBRQuestProgress[playerid][2]);
        cache_get_value_name_int(0, "q1_claimed", gBRQuestClaimed[playerid][0]);
        cache_get_value_name_int(0, "q2_claimed", gBRQuestClaimed[playerid][1]);
        cache_get_value_name_int(0, "q3_claimed", gBRQuestClaimed[playerid][2]);
        cache_get_value_name_int(0, "daily_claimed", gBRDailyRewardClaimed[playerid]);
    }
    gBRQuestReady[playerid] = 1;
    return 1;
}

public BR_OnAchievementListLoaded(playerid, sessionToken)
{
    if (!IsValidLoggedPlayer(playerid) || gSessionToken[playerid] != sessionToken) return 1;
    new rows, achievementid;
    cache_get_row_count(rows);
    gBRAchievementCount[playerid] = 0;
    for (new row = 0; row < rows; row++)
    {
        cache_get_value_name_int(row, "achievement_id", achievementid);
        if (achievementid > 0 && achievementid < 16 && !gBRAchievementFlags[playerid][achievementid])
        {
            gBRAchievementFlags[playerid][achievementid] = 1;
            gBRAchievementCount[playerid]++;
        }
    }
    return 1;
}

stock BR_QuestSave(playerid)
{
    if (!IsValidLoggedPlayer(playerid) || !gBRQuestReady[playerid]) return 0;
    new query[512];
    mysql_format(g_SQL, query, sizeof(query),
        "UPDATE `br_player_progress` SET `day_key`=%d,`q1_progress`=%d,`q2_progress`=%d,`q3_progress`=%d,`q1_claimed`=%d,`q2_claimed`=%d,`q3_claimed`=%d,`daily_claimed`=%d WHERE `account_id`=%d",
        gBRQuestDay[playerid], gBRQuestProgress[playerid][0], gBRQuestProgress[playerid][1],
        gBRQuestProgress[playerid][2], gBRQuestClaimed[playerid][0], gBRQuestClaimed[playerid][1],
        gBRQuestClaimed[playerid][2], gBRDailyRewardClaimed[playerid], gAccountID[playerid]);
    mysql_tquery(g_SQL, query);
    return 1;
}

stock BR_QuestName(questid, output[], outputSize)
{
    switch (questid)
    {
        case 0: format(output, outputSize, "Выполнить 3 рабочих маршрута");
        case 1: format(output, outputSize, "Совершить 2 банковские операции");
        case 2: format(output, outputSize, "Проехать 5 километров");
        default: format(output, outputSize, "Неизвестное задание");
    }
    return 1;
}

stock BR_QuestProgress(playerid, eventid, amount)
{
    if (!IsValidLoggedPlayer(playerid) || !gBRQuestReady[playerid] || amount <= 0) return 0;
    if (gBRQuestDay[playerid] != BR_QuestDayKey())
    {
        gBRQuestReady[playerid] = 0;
        BR_QuestLoad(playerid);
        return 0;
    }
    new questid = -1;
    switch (eventid)
    {
        case BR_QUEST_EVENT_JOB: questid = 0;
        case BR_QUEST_EVENT_BANK: questid = 1;
        case BR_QUEST_EVENT_DRIVE: questid = 2;
    }
    if (questid < 0 || questid >= BR_QUEST_COUNT || gBRQuestClaimed[playerid][questid]) return 0;
    gBRQuestProgress[playerid][questid] += amount;
    if (gBRQuestProgress[playerid][questid] > gBRQuestTarget[playerid][questid])
        gBRQuestProgress[playerid][questid] = gBRQuestTarget[playerid][questid];
    BR_QuestSave(playerid);
    if (gBRQuestProgress[playerid][questid] >= gBRQuestTarget[playerid][questid])
    {
        new name[64], message[128];
        BR_QuestName(questid, name, sizeof(name));
        format(message, sizeof(message), "Ежедневное задание выполнено: %s. Награда доступна в /quests.", name);
        BR_UINotify(playerid, message, BR_UI_COLOR_GREEN);
        BR_AchievementUnlock(playerid, 1 + questid);
    }
    return 1;
}

stock BR_QuestShow(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (!gBRQuestReady[playerid]) return BR_UINotify(playerid, "Задания загружаются. Повторите через секунду.", BR_UI_COLOR_GOLD), 0;
    new body[768], line[192], questName[64];
    body[0] = EOS;
    for (new i = 0; i < BR_QUEST_COUNT; i++)
    {
        BR_QuestName(i, questName, sizeof(questName));
        format(line, sizeof(line), "%d. %s\n   Прогресс: %d/%d | Награда: $%d | %s\n\n",
            i + 1, questName, gBRQuestProgress[playerid][i], gBRQuestTarget[playerid][i],
            gBRQuestReward[playerid][i], gBRQuestClaimed[playerid][i] ? "ПОЛУЧЕНО" :
            (gBRQuestProgress[playerid][i] >= gBRQuestTarget[playerid][i] ? "ГОТОВО" : "В ПРОЦЕССЕ"));
        strcat(body, line, sizeof(body));
    }
    format(line, sizeof(line), "Ежедневный бонус: %s\n",
        gBRDailyRewardClaimed[playerid] ? "УЖЕ ПОЛУЧЕН" : "ДОСТУПЕН: /dailyclaim");
    strcat(body, line, sizeof(body));
    ShowPlayerDialog(playerid, BR_QUEST_DAILY_DIALOG, DIALOG_STYLE_MSGBOX,
        "BLINK  /  ЕЖЕДНЕВНЫЕ ЗАДАНИЯ", body, "Закрыть", "");
    return 1;
}

stock BR_QuestClaim(playerid, questid)
{
    if (!IsValidLoggedPlayer(playerid) || questid < 0 || questid >= BR_QUEST_COUNT) return 0;
    if (!gBRQuestReady[playerid] || gBRQuestProgress[playerid][questid] < gBRQuestTarget[playerid][questid])
        return BR_UINotify(playerid, "Задание ещё не выполнено.", BR_UI_COLOR_RED), 0;
    if (gBRQuestClaimed[playerid][questid]) return BR_UINotify(playerid, "Награда уже получена.", BR_UI_COLOR_GOLD), 0;
    gBRQuestClaimed[playerid][questid] = 1;
    AddPlayerCash(playerid, gBRQuestReward[playerid][questid]);
    gExperience[playerid] += 25;
    SaveCharacter(playerid);
    BR_QuestSave(playerid);
    BR_AchievementUnlock(playerid, 8 + questid);
    return BR_UINotify(playerid, "Награда за задание получена.", BR_UI_COLOR_GREEN);
}

stock BR_DailyClaim(playerid)
{
    if (!IsValidLoggedPlayer(playerid) || !gBRQuestReady[playerid]) return 0;
    if (gBRDailyRewardClaimed[playerid]) return BR_UINotify(playerid, "Ежедневный бонус уже получен сегодня.", BR_UI_COLOR_GOLD), 0;
    gBRDailyRewardClaimed[playerid] = 1;
    AddPlayerCash(playerid, 1000 + gLevel[playerid] * 100);
    gExperience[playerid] += 20;
    SaveCharacter(playerid);
    BR_QuestSave(playerid);
    BR_AchievementUnlock(playerid, 4);
    return BR_UINotify(playerid, "Ежедневный бонус получен: деньги и опыт зачислены.", BR_UI_COLOR_GREEN);
}

stock BR_AchievementName(achievementid, output[], outputSize)
{
    switch (achievementid)
    {
        case 1: format(output, outputSize, "Первый рабочий день");
        case 2: format(output, outputSize, "Активный житель");
        case 3: format(output, outputSize, "Любитель дорог");
        case 4: format(output, outputSize, "Ежедневный посетитель");
        case 5: format(output, outputSize, "Первый миллион");
        case 6: format(output, outputSize, "Первый автомобиль");
        case 7: format(output, outputSize, "Первое жильё");
        case 8: format(output, outputSize, "Участник городской жизни");
        case 9: format(output, outputSize, "Профессионал доставки");
        case 10: format(output, outputSize, "Дальняя дорога");
        case 11: format(output, outputSize, "Банковский клиент");
        default: format(output, outputSize, "Скрытая награда");
    }
    return 1;
}

stock BR_AchievementUnlock(playerid, achievementid)
{
    if (!IsValidLoggedPlayer(playerid) || achievementid < 1 || achievementid >= 16) return 0;
    if (gBRAchievementFlags[playerid][achievementid]) return 0;
    gBRAchievementFlags[playerid][achievementid] = 1;
    gBRAchievementCount[playerid]++;
    new query[256], name[64], message[128];
    mysql_format(g_SQL, query, sizeof(query),
        "INSERT IGNORE INTO `br_player_achievements` (`account_id`,`achievement_id`,`created_at`) VALUES (%d,%d,CURRENT_TIMESTAMP)",
        gAccountID[playerid], achievementid);
    mysql_tquery(g_SQL, query);
    BR_AchievementName(achievementid, name, sizeof(name));
    format(message, sizeof(message), "Достижение получено: %s.", name);
    BR_UINotify(playerid, message, BR_UI_COLOR_GOLD);
    return 1;
}

stock BR_AchievementShow(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new body[768], line[96], name[64], shown = 0;
    body[0] = EOS;
    for (new id = 1; id < 16; id++)
    {
        if (!gBRAchievementFlags[playerid][id]) continue;
        BR_AchievementName(id, name, sizeof(name));
        format(line, sizeof(line), "[UNLOCKED] %s\n", name);
        strcat(body, line, sizeof(body));
        shown++;
    }
    if (!shown) format(body, sizeof(body), "Пока нет полученных достижений. Выполняйте задания и развивайте персонажа.");
    else
    {
        format(line, sizeof(line), "\nВсего достижений: %d", shown);
        strcat(body, line, sizeof(body));
    }
    ShowPlayerDialog(playerid, BR_ACHIEVEMENT_DIALOG, DIALOG_STYLE_MSGBOX,
        "BLINK  /  ДОСТИЖЕНИЯ", body, "Закрыть", "");
    return 1;
}

stock BR_QuestCommand(playerid, const cmd[], const args[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (!strcmp(cmd, "/quests", true) || !strcmp(cmd, "/daily", true)) return BR_QuestShow(playerid), 1;
    if (!strcmp(cmd, "/dailyclaim", true)) return BR_DailyClaim(playerid), 1;
    if (!strcmp(cmd, "/questclaim", true))
    {
        new index, token[16];
        index = 0; GetToken(args, index, token, sizeof(token));
        new questid = strval(token) - 1;
        if (!strlen(token) || questid < 0 || questid >= BR_QUEST_COUNT)
            return SendUsage(playerid, "Использование: /questclaim [1-3]"), 1;
        return BR_QuestClaim(playerid, questid), 1;
    }
    if (!strcmp(cmd, "/achievements", true) || !strcmp(cmd, "/ach", true)) return BR_AchievementShow(playerid), 1;
    return 0;
}
