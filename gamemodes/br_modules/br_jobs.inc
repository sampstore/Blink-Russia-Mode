#if defined _BLINK_BR_JOBS_INC
    #endinput
#endif
#define _BLINK_BR_JOBS_INC

/* Route-based civilian jobs. Route points are configured on the actual CRMP
 * map by an administrator and persisted in br_job_points. */
#define BR_JOB_MAX_ID       (5)
#define BR_JOB_MAX_STOPS    (16)
#define BR_JOB_CHECKPOINT_R (4.0)
#define BR_JOB_MIN_SECONDS  (20)

new Float:gBRJobPointX[BR_JOB_MAX_ID + 1][BR_JOB_MAX_STOPS];
new Float:gBRJobPointY[BR_JOB_MAX_ID + 1][BR_JOB_MAX_STOPS];
new Float:gBRJobPointZ[BR_JOB_MAX_ID + 1][BR_JOB_MAX_STOPS];
new gBRJobPointInterior[BR_JOB_MAX_ID + 1][BR_JOB_MAX_STOPS];
new gBRJobPointWorld[BR_JOB_MAX_ID + 1][BR_JOB_MAX_STOPS];
new gBRJobPointCount[BR_JOB_MAX_ID + 1];
new bool:gBRJobActive[MAX_PLAYERS];
new gBRJobCurrentStop[MAX_PLAYERS];
new gBRJobStartTick[MAX_PLAYERS];
new gBRJobLastFinishTick[MAX_PLAYERS];
new gBRJobCompleted[MAX_PLAYERS];

forward BR_OnJobPointsLoaded();

stock BR_JobInit()
{
    for (new jobid = 0; jobid <= BR_JOB_MAX_ID; jobid++)
        gBRJobPointCount[jobid] = 0;
    mysql_tquery(g_SQL, "SELECT `job_id`,`stop_no`,`x`,`y`,`z`,`interior`,`virtual_world` FROM `br_job_points` ORDER BY `job_id`,`stop_no`", "BR_OnJobPointsLoaded");
    return 1;
}

public BR_OnJobPointsLoaded()
{
    new rows;
    cache_get_row_count(rows);
    for (new row = 0; row < rows; row++)
    {
        new jobid, stop;
        cache_get_value_name_int(row, "job_id", jobid);
        cache_get_value_name_int(row, "stop_no", stop);
        if (jobid < 1 || jobid > BR_JOB_MAX_ID || stop < 0 || stop >= BR_JOB_MAX_STOPS) continue;
        cache_get_value_name_float(row, "x", gBRJobPointX[jobid][stop]);
        cache_get_value_name_float(row, "y", gBRJobPointY[jobid][stop]);
        cache_get_value_name_float(row, "z", gBRJobPointZ[jobid][stop]);
        cache_get_value_name_int(row, "interior", gBRJobPointInterior[jobid][stop]);
        cache_get_value_name_int(row, "virtual_world", gBRJobPointWorld[jobid][stop]);
        if (stop + 1 > gBRJobPointCount[jobid]) gBRJobPointCount[jobid] = stop + 1;
    }
    printf("[Blink Russia] Loaded route points for %d job types.", BR_JOB_MAX_ID);
    return 1;
}

stock BR_JobGetTitle(jobid, output[], outputSize)
{
    BR_GetJobName(jobid, output, outputSize);
    return 1;
}

stock BR_JobSetPlayerJob(playerid, jobid)
{
    if (!IsValidLoggedPlayer(playerid) || jobid < 0 || jobid > BR_JOB_MAX_ID) return 0;
    if (gBRJobActive[playerid])
        return BR_UINotify(playerid, "Сначала завершите текущий рабочий маршрут.", BR_UI_COLOR_RED);
    gJob[playerid] = jobid;
    new query[160];
    mysql_format(g_SQL, query, sizeof(query), "UPDATE `accounts` SET `job_id`=%d WHERE `id`=%d", jobid, gAccountID[playerid]);
    mysql_tquery(g_SQL, query);
    new title[32], message[96];
    BR_JobGetTitle(jobid, title, sizeof(title));
    format(message, sizeof(message), "Профессия изменена: %s.", title);
    BR_UINotify(playerid, message, BR_UI_COLOR_GREEN);
    BR_UIRefreshHUD(playerid);
    BR_UIRefreshIdentity(playerid);
    return 1;
}

stock BR_JobSetPoint(playerid, jobid, stop)
{
    if (!IsValidLoggedPlayer(playerid) || gAdmin[playerid] < 1)
        return SendClientMessage(playerid, COLOR_RED, "Требуется администратор."), 0;
    if (jobid < 1 || jobid > BR_JOB_MAX_ID || stop < 0 || stop >= BR_JOB_MAX_STOPS)
        return SendClientMessage(playerid, COLOR_RED, "Job ID: 1-5, stop: 0-15."), 0;
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    gBRJobPointX[jobid][stop] = x;
    gBRJobPointY[jobid][stop] = y;
    gBRJobPointZ[jobid][stop] = z;
    gBRJobPointInterior[jobid][stop] = GetPlayerInterior(playerid);
    gBRJobPointWorld[jobid][stop] = GetPlayerVirtualWorld(playerid);
    if (stop + 1 > gBRJobPointCount[jobid]) gBRJobPointCount[jobid] = stop + 1;

    new query[320];
    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO `br_job_points` (`job_id`,`stop_no`,`x`,`y`,`z`,`interior`,`virtual_world`) VALUES (%d,%d,%f,%f,%f,%d,%d) ON DUPLICATE KEY UPDATE `x`=VALUES(`x`),`y`=VALUES(`y`),`z`=VALUES(`z`),`interior`=VALUES(`interior`),`virtual_world`=VALUES(`virtual_world`)",
        jobid, stop, x, y, z, GetPlayerInterior(playerid), GetPlayerVirtualWorld(playerid));
    mysql_tquery(g_SQL, query);
    SendClientMessage(playerid, COLOR_GREEN, "Контрольная точка маршрута сохранена в MySQL.");
    return 1;
}

stock BR_JobClearRoute(playerid, jobid)
{
    if (!IsValidLoggedPlayer(playerid) || gAdmin[playerid] < 1) return 0;
    if (jobid < 1 || jobid > BR_JOB_MAX_ID) return 0;
    new query[128];
    mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `br_job_points` WHERE `job_id`=%d", jobid);
    mysql_tquery(g_SQL, query);
    gBRJobPointCount[jobid] = 0;
    for (new stop = 0; stop < BR_JOB_MAX_STOPS; stop++)
    {
        gBRJobPointX[jobid][stop] = 0.0;
        gBRJobPointY[jobid][stop] = 0.0;
        gBRJobPointZ[jobid][stop] = 0.0;
        gBRJobPointInterior[jobid][stop] = 0;
        gBRJobPointWorld[jobid][stop] = 0;
    }
    return SendClientMessage(playerid, COLOR_GREEN, "Маршрут профессии очищен."), 1;
}

stock BR_JobSetCheckpoint(playerid)
{
    new jobid = gJob[playerid];
    new stop = gBRJobCurrentStop[playerid];
    if (jobid < 1 || jobid > BR_JOB_MAX_ID || stop < 0 || stop >= gBRJobPointCount[jobid]) return 0;
    SetPlayerInterior(playerid, gBRJobPointInterior[jobid][stop]);
    SetPlayerVirtualWorld(playerid, gBRJobPointWorld[jobid][stop]);
    SetPlayerCheckpoint(playerid,
        gBRJobPointX[jobid][stop],
        gBRJobPointY[jobid][stop],
        gBRJobPointZ[jobid][stop], BR_JOB_CHECKPOINT_R);
    new text[96];
    format(text, sizeof(text), "Маршрут: точка %d из %d", stop + 1, gBRJobPointCount[jobid]);
    BR_UINotify(playerid, text, BR_UI_COLOR_GOLD);
    return 1;
}

stock BR_JobStart(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (gJob[playerid] < 1 || gJob[playerid] > BR_JOB_MAX_ID)
        return BR_UINotify(playerid, "Сначала выберите профессию.", BR_UI_COLOR_RED);
    if (gBRJobActive[playerid])
        return BR_UINotify(playerid, "Рабочий маршрут уже запущен.", BR_UI_COLOR_GOLD);
    if (gBRJobPointCount[gJob[playerid]] < 1)
        return BR_UINotify(playerid, "Для этой профессии ещё не настроены точки CRMP-карты.", BR_UI_COLOR_RED);
    if (gBRJobLastFinishTick[playerid] != 0 && GetTickCount() - gBRJobLastFinishTick[playerid] < 10000)
        return BR_UINotify(playerid, "Подождите перед повторным запуском маршрута.", BR_UI_COLOR_GOLD);
    gBRJobActive[playerid] = true;
    gBRJobCurrentStop[playerid] = 0;
    gBRJobStartTick[playerid] = GetTickCount();
    BR_JobSetCheckpoint(playerid);
    BR_UINotify(playerid, "Рабочий маршрут начат. Следуйте к отметке.", BR_UI_COLOR_GREEN);
    return 1;
}

stock BR_JobStop(playerid, bool:completed = false)
{
    if (!IsValidLoggedPlayer(playerid) || !gBRJobActive[playerid]) return 0;
    DisablePlayerCheckpoint(playerid);
    gBRJobActive[playerid] = false;
    gBRJobCurrentStop[playerid] = 0;
    gBRJobLastFinishTick[playerid] = GetTickCount();
    if (!completed)
    {
        BR_UINotify(playerid, "Рабочий маршрут отменён. Выплата не начислена.", BR_UI_COLOR_RED);
        return 1;
    }
    new payout = 600 + (gJob[playerid] * 175);
    payout = BR_SkillJobBonus(playerid, payout);
    new xp = 5 + gJob[playerid];
    if (!AddPlayerCash(playerid, payout)) return 0;
    gExperience[playerid] += xp;
    if (gExperience[playerid] >= 100)
    {
        gExperience[playerid] -= 100;
        gLevel[playerid]++;
        BR_UINotify(playerid, "Поздравляем! Вы получили новый уровень.", BR_UI_COLOR_GOLD);
    }
    SaveCharacter(playerid);
    gBRJobCompleted[playerid]++;
    new message[128];
    format(message, sizeof(message), "Маршрут завершён: +$%d, +%d XP. Выполнено: %d.", payout, xp, gBRJobCompleted[playerid]);
    BR_UINotify(playerid, message, BR_UI_COLOR_GREEN);
    BR_UIRefreshHUD(playerid);
    return 1;
}

stock BR_JobSelect(playerid, jobid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (jobid >= 1 && jobid <= BR_JOB_MAX_ID)
    {
        BR_JobSetPlayerJob(playerid, jobid);
        BR_UIOpenJobs(playerid);
        return 1;
    }
    if (jobid == 100) return BR_JobStart(playerid);
    if (jobid == 101) return BR_JobStop(playerid, false);
    return 0;
}

stock BR_JobCheckpoint(playerid)
{
    if (!IsValidLoggedPlayer(playerid) || !gBRJobActive[playerid]) return 0;
    new jobid = gJob[playerid];
    new stop = gBRJobCurrentStop[playerid];
    if (jobid < 1 || jobid > BR_JOB_MAX_ID || stop >= gBRJobPointCount[jobid])
        return BR_JobStop(playerid, false), 1;
    if (GetPlayerInterior(playerid) != gBRJobPointInterior[jobid][stop] ||
        GetPlayerVirtualWorld(playerid) != gBRJobPointWorld[jobid][stop])
        return 0;
    new Float:distance = GetPlayerDistanceFromPoint(playerid,
        gBRJobPointX[jobid][stop], gBRJobPointY[jobid][stop], gBRJobPointZ[jobid][stop]);
    if (distance > BR_JOB_CHECKPOINT_R + 1.0) return 0;
    gBRJobCurrentStop[playerid]++;
    if (gBRJobCurrentStop[playerid] >= gBRJobPointCount[jobid])
        return BR_JobStop(playerid, true), 1;
    BR_JobSetCheckpoint(playerid);
    return 1;
}

stock BR_JobCommand(playerid, const cmd[], const args[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (!strcmp(cmd, "/jobpoint", true))
    {
        new index, jobToken[16], stopToken[16];
        index = 0;
        GetToken(args, index, jobToken, sizeof(jobToken));
        GetToken(args, index, stopToken, sizeof(stopToken));
        if (!strlen(jobToken) || !strlen(stopToken))
            return SendClientMessage(playerid, COLOR_ORANGE, "Использование: /jobpoint [job 1-5] [stop 0-15]"), 1;
        return BR_JobSetPoint(playerid, strval(jobToken), strval(stopToken));
    }
    if (!strcmp(cmd, "/jobclear", true))
    {
        new index, token[16];
        index = 0;
        GetToken(args, index, token, sizeof(token));
        if (!strlen(token)) return SendClientMessage(playerid, COLOR_ORANGE, "Использование: /jobclear [job 1-5]"), 1;
        return BR_JobClearRoute(playerid, strval(token));
    }
    if (!strcmp(cmd, "/jobstart", true)) return BR_JobStart(playerid);
    if (!strcmp(cmd, "/jobstop", true)) return BR_JobStop(playerid, false);
    if (!strcmp(cmd, "/jobstatus", true))
    {
        new name[32], message[128];
        BR_GetJobName(gJob[playerid], name, sizeof(name));
        format(message, sizeof(message), "Профессия: %s. Точек маршрута: %d. Выполнено маршрутов: %d.",
            name, (gJob[playerid] >= 1 && gJob[playerid] <= BR_JOB_MAX_ID) ? gBRJobPointCount[gJob[playerid]] : 0,
            gBRJobCompleted[playerid]);
        return SendClientMessage(playerid, COLOR_ORANGE, message), 1;
    }
    return 0;
}

stock BR_JobOnConnect(playerid)
{
    gBRJobActive[playerid] = false;
    gBRJobCurrentStop[playerid] = 0;
    gBRJobStartTick[playerid] = 0;
    gBRJobLastFinishTick[playerid] = 0;
    gBRJobCompleted[playerid] = 0;
    return 1;
}

stock BR_JobOnDisconnect(playerid)
{
    if (gBRJobActive[playerid]) DisablePlayerCheckpoint(playerid);
    gBRJobActive[playerid] = false;
    return 1;
}
