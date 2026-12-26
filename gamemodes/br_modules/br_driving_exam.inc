#if defined _BLINK_BR_DRIVING_EXAM_INC
    #endinput
#endif
#define _BLINK_BR_DRIVING_EXAM_INC

/* -------------------------------------------------------------------------
 * Blink Russia driving school.
 * The route is configured on the actual CRMP map by /examset and stored in
 * MySQL. The exam is server-authoritative: the client only draws the panel.
 * ------------------------------------------------------------------------- */
#define BR_EXAM_MAX_STEPS          (6)
#define BR_EXAM_DURATION           (600)
#define BR_EXAM_PRICE              (10000)
#define BR_EXAM_MIN_SPEED          (0.0)
#define BR_EXAM_MAX_SPEED          (160.0)
#define BR_EXAM_POINT_RADIUS       (5.0)
#define BR_EXAM_UI_COUNT           (18)
#define BR_EXAM_UI_REFRESH         (1000)
#define BR_EXAM_DIALOG_INFO        (6700)

#define BR_EXAM_COLOR_BG           (0xEF0A1019)
#define BR_EXAM_COLOR_PANEL        (0xF017202C)
#define BR_EXAM_COLOR_ACCENT       (0xE32645FF)
#define BR_EXAM_COLOR_TEXT         (0xF4F6FAFF)
#define BR_EXAM_COLOR_MUTED        (0x91A0B4FF)
#define BR_EXAM_COLOR_GREEN        (0x4BD59AFF)
#define BR_EXAM_COLOR_GOLD         (0xF2C66DFF)

new Float:gBRExamX[BR_EXAM_MAX_STEPS];
new Float:gBRExamY[BR_EXAM_MAX_STEPS];
new Float:gBRExamZ[BR_EXAM_MAX_STEPS];
new gBRExamInterior[BR_EXAM_MAX_STEPS];
new gBRExamWorld[BR_EXAM_MAX_STEPS];
new bool:gBRExamPointReady[BR_EXAM_MAX_STEPS];
new gBRExamPointCount;

new bool:gBRExamActive[MAX_PLAYERS];
new gBRExamVehicle[MAX_PLAYERS];
new gBRExamStep[MAX_PLAYERS];
new gBRExamStartedAt[MAX_PLAYERS];
new gBRExamSession[MAX_PLAYERS];
new gBRExamFaults[MAX_PLAYERS];
new gBRExamLastSpeed[MAX_PLAYERS];
new gBRExamLastSpeedTick[MAX_PLAYERS];
new bool:gBRExamUIReady[MAX_PLAYERS];
new bool:gBRExamUIOpen[MAX_PLAYERS];
new PlayerText:gBRExamTD[MAX_PLAYERS][BR_EXAM_UI_COUNT];
new gBRExamLastRefresh[MAX_PLAYERS];

forward BR_OnExamPointsLoaded();
forward BR_OnExamPointSaved(adminid, sessionToken, stepid);

stock BR_ExamCreateBox(playerid, index, Float:x, Float:y, Float:w, Float:h, color)
{
    gBRExamTD[playerid][index] = CreatePlayerTextDraw(playerid, x, y, " ");
    PlayerTextDrawFont(playerid, gBRExamTD[playerid][index], 1);
    PlayerTextDrawLetterSize(playerid, gBRExamTD[playerid][index], 0.0, 1.0);
    PlayerTextDrawUseBox(playerid, gBRExamTD[playerid][index], 1);
    PlayerTextDrawBoxColor(playerid, gBRExamTD[playerid][index], color);
    PlayerTextDrawTextSize(playerid, gBRExamTD[playerid][index], x + w, y + h);
    PlayerTextDrawSetProportional(playerid, gBRExamTD[playerid][index], 1);
    return 1;
}

stock BR_ExamCreateLabel(playerid, index, Float:x, Float:y, const text[], Float:letterX, Float:letterY, color)
{
    gBRExamTD[playerid][index] = CreatePlayerTextDraw(playerid, x, y, text);
    PlayerTextDrawFont(playerid, gBRExamTD[playerid][index], 1);
    PlayerTextDrawLetterSize(playerid, gBRExamTD[playerid][index], letterX, letterY);
    PlayerTextDrawColor(playerid, gBRExamTD[playerid][index], color);
    PlayerTextDrawSetOutline(playerid, gBRExamTD[playerid][index], 1);
    PlayerTextDrawSetProportional(playerid, gBRExamTD[playerid][index], 1);
    return 1;
}

stock BR_ExamCreateButton(playerid, index, Float:x, Float:y, const text[], Float:right, Float:bottom, color, boxColor)
{
    gBRExamTD[playerid][index] = CreatePlayerTextDraw(playerid, x, y, text);
    PlayerTextDrawFont(playerid, gBRExamTD[playerid][index], 1);
    PlayerTextDrawLetterSize(playerid, gBRExamTD[playerid][index], 0.18, 0.95);
    PlayerTextDrawColor(playerid, gBRExamTD[playerid][index], color);
    PlayerTextDrawSetOutline(playerid, gBRExamTD[playerid][index], 1);
    PlayerTextDrawSetProportional(playerid, gBRExamTD[playerid][index], 1);
    PlayerTextDrawUseBox(playerid, gBRExamTD[playerid][index], 1);
    PlayerTextDrawBoxColor(playerid, gBRExamTD[playerid][index], boxColor);
    PlayerTextDrawTextSize(playerid, gBRExamTD[playerid][index], right, bottom);
    PlayerTextDrawSetSelectable(playerid, gBRExamTD[playerid][index], 1);
    return 1;
}

stock BR_ExamCreateUI(playerid)
{
    if (gBRExamUIReady[playerid]) return 1;
    BR_ExamCreateBox(playerid, 0, 104.0, 100.0, 432.0, 244.0, BR_EXAM_COLOR_BG);
    BR_ExamCreateBox(playerid, 1, 104.0, 100.0, 432.0, 4.0, BR_EXAM_COLOR_ACCENT);
    BR_ExamCreateBox(playerid, 2, 120.0, 148.0, 400.0, 1.0, 0x384657FF);
    BR_ExamCreateBox(playerid, 3, 120.0, 205.0, 400.0, 54.0, BR_EXAM_COLOR_PANEL);
    BR_ExamCreateBox(playerid, 4, 120.0, 270.0, 400.0, 1.0, 0x384657FF);
    BR_ExamCreateLabel(playerid, 5, 124.0, 116.0, "BLINK DRIVER SCHOOL  /  CRMP", 0.27, 1.10, BR_EXAM_COLOR_TEXT);
    BR_ExamCreateLabel(playerid, 6, 124.0, 155.0, "PRACTICAL EXAMINATION", 0.18, 0.82, BR_EXAM_COLOR_MUTED);
    BR_ExamCreateLabel(playerid, 7, 124.0, 177.0, "Follow the configured route and obey traffic rules.", 0.17, 0.78, BR_EXAM_COLOR_TEXT);
    BR_ExamCreateLabel(playerid, 8, 136.0, 216.0, "ROUTE PROGRESS  /  0 OF 0", 0.19, 0.90, BR_EXAM_COLOR_TEXT);
    BR_ExamCreateLabel(playerid, 9, 136.0, 241.0, "TIME LEFT  /  10:00", 0.16, 0.75, BR_EXAM_COLOR_GOLD);
    BR_ExamCreateLabel(playerid, 10, 124.0, 282.0, "FEE: $10,000     REQUIRED: DRIVING LICENSE NOT ISSUED", 0.13, 0.65, BR_EXAM_COLOR_MUTED);
    BR_ExamCreateButton(playerid, 11, 124.0, 306.0, "START EXAM", 250.0, 334.0, BR_EXAM_COLOR_TEXT, 0x8F182AFF);
    BR_ExamCreateButton(playerid, 12, 258.0, 306.0, "CANCEL EXAM", 384.0, 334.0, BR_EXAM_COLOR_TEXT, BR_EXAM_COLOR_PANEL);
    BR_ExamCreateButton(playerid, 13, 392.0, 306.0, "CLOSE  X", 516.0, 334.0, BR_EXAM_COLOR_TEXT, 0x3B202AFF);
    BR_ExamCreateLabel(playerid, 14, 124.0, 350.0, "EXAM RULES", 0.16, 0.70, BR_EXAM_COLOR_ACCENT);
    BR_ExamCreateLabel(playerid, 15, 124.0, 367.0, "No leaving the vehicle. Route checkpoints must be reached in order.", 0.12, 0.58, BR_EXAM_COLOR_MUTED);
    BR_ExamCreateLabel(playerid, 16, 124.0, 383.0, "Speed limit: 160 km/h. Maximum 3 violations.", 0.12, 0.58, BR_EXAM_COLOR_MUTED);
    BR_ExamCreateLabel(playerid, 17, 445.0, 116.0, "B/R  01", 0.15, 0.70, BR_EXAM_COLOR_ACCENT);
    gBRExamUIReady[playerid] = true;
    gBRExamUIOpen[playerid] = false;
    return 1;
}

stock BR_ExamRefreshUI(playerid)
{
    if (!gBRExamUIReady[playerid] || !gBRExamUIOpen[playerid]) return 0;
    new line[96], secondsLeft, minutesLeft, secondsPart;
    if (gBRExamActive[playerid])
    {
        secondsLeft = BR_EXAM_DURATION - ((GetTickCount() - gBRExamStartedAt[playerid]) / 1000);
        if (secondsLeft < 0) secondsLeft = 0;
        minutesLeft = secondsLeft / 60;
        secondsPart = secondsLeft % 60;
        format(line, sizeof(line), "ROUTE PROGRESS  /  %d OF %d", gBRExamStep[playerid] + 1, gBRExamPointCount);
        PlayerTextDrawSetString(playerid, gBRExamTD[playerid][8], line);
        format(line, sizeof(line), "TIME LEFT  /  %02d:%02d  /  FAULTS %d", minutesLeft, secondsPart, gBRExamFaults[playerid]);
        PlayerTextDrawSetString(playerid, gBRExamTD[playerid][9], line);
        PlayerTextDrawSetString(playerid, gBRExamTD[playerid][10], "EXAM ACTIVE  /  FOLLOW THE RED CHECKPOINT");
        PlayerTextDrawColor(playerid, gBRExamTD[playerid][10], BR_EXAM_COLOR_GREEN);
    }
    else
    {
        format(line, sizeof(line), "ROUTE POINTS CONFIGURED: %d / %d", gBRExamPointCount, BR_EXAM_MAX_STEPS);
        PlayerTextDrawSetString(playerid, gBRExamTD[playerid][8], line);
        PlayerTextDrawSetString(playerid, gBRExamTD[playerid][9], "TIME LEFT  /  10:00");
        PlayerTextDrawSetString(playerid, gBRExamTD[playerid][10], gCarLicense[playerid] ? "LICENSE ALREADY ISSUED" : "FEE: $10,000  /  LICENSE WILL BE ISSUED ON PASS");
        PlayerTextDrawColor(playerid, gBRExamTD[playerid][10], BR_EXAM_COLOR_MUTED);
    }
    return 1;
}

stock BR_ExamShow(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (!gBRExamUIReady[playerid]) BR_ExamCreateUI(playerid);
    if (gBRExamUIOpen[playerid]) return 1;
    gBRExamUIOpen[playerid] = true;
    BR_ExamRefreshUI(playerid);
    SelectTextDraw(playerid, BR_EXAM_COLOR_ACCENT);
    for (new i = 0; i < BR_EXAM_UI_COUNT; i++) PlayerTextDrawShow(playerid, gBRExamTD[playerid][i]);
    return 1;
}

stock BR_ExamHide(playerid)
{
    if (!gBRExamUIReady[playerid] || !gBRExamUIOpen[playerid]) return 0;
    gBRExamUIOpen[playerid] = false;
    for (new i = 0; i < BR_EXAM_UI_COUNT; i++) PlayerTextDrawHide(playerid, gBRExamTD[playerid][i]);
    CancelSelectTextDraw(playerid);
    return 1;
}

stock BR_ExamDestroy(playerid)
{
    if (!gBRExamUIReady[playerid]) return 0;
    if (gBRExamUIOpen[playerid])
    {
        gBRExamUIOpen[playerid] = false;
        CancelSelectTextDraw(playerid);
    }
    for (new i = 0; i < BR_EXAM_UI_COUNT; i++) PlayerTextDrawDestroy(playerid, gBRExamTD[playerid][i]);
    gBRExamUIReady[playerid] = false;
    return 1;
}

stock BR_DrivingExamInit()
{
    gBRExamPointCount = 0;
    for (new i = 0; i < BR_EXAM_MAX_STEPS; i++)
    {
        gBRExamPointReady[i] = false;
        gBRExamX[i] = 0.0;
        gBRExamY[i] = 0.0;
        gBRExamZ[i] = 0.0;
        gBRExamInterior[i] = 0;
        gBRExamWorld[i] = 0;
    }
    mysql_tquery(g_SQL, "SELECT `step_id`,`x`,`y`,`z`,`interior`,`virtual_world` FROM `br_driving_exam_points` WHERE `active`=1 ORDER BY `step_id` ASC", "BR_OnExamPointsLoaded");
    return 1;
}

public BR_OnExamPointsLoaded()
{
    new rows;
    cache_get_row_count(rows);
    gBRExamPointCount = 0;
    for (new row = 0; row < rows; row++)
    {
        new stepid;
        cache_get_value_name_int(row, "step_id", stepid);
        if (stepid < 0 || stepid >= BR_EXAM_MAX_STEPS) continue;
        cache_get_value_name_float(row, "x", gBRExamX[stepid]);
        cache_get_value_name_float(row, "y", gBRExamY[stepid]);
        cache_get_value_name_float(row, "z", gBRExamZ[stepid]);
        cache_get_value_name_int(row, "interior", gBRExamInterior[stepid]);
        cache_get_value_name_int(row, "virtual_world", gBRExamWorld[stepid]);
        gBRExamPointReady[stepid] = true;
        if (stepid + 1 > gBRExamPointCount) gBRExamPointCount = stepid + 1;
    }
    printf("[Blink Russia] Driving school route loaded: %d steps.", gBRExamPointCount);
    return 1;
}

stock BR_DrivingExamSetPoint(playerid, stepid)
{
    if (!IsValidLoggedPlayer(playerid) || gAdmin[playerid] < 10)
        return BR_UINotify(playerid, "Требуется 10-й уровень администратора.", BR_UI_COLOR_RED), 0;
    if (stepid < 0 || stepid >= BR_EXAM_MAX_STEPS)
        return BR_UINotify(playerid, "Номер точки должен быть от 0 до 5.", BR_UI_COLOR_RED), 0;
    GetPlayerPos(playerid, gBRExamX[stepid], gBRExamY[stepid], gBRExamZ[stepid]);
    gBRExamInterior[stepid] = GetPlayerInterior(playerid);
    gBRExamWorld[stepid] = GetPlayerVirtualWorld(playerid);
    gBRExamPointReady[stepid] = true;
    if (stepid + 1 > gBRExamPointCount) gBRExamPointCount = stepid + 1;
    new query[384];
    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO `br_driving_exam_points` (`step_id`,`x`,`y`,`z`,`interior`,`virtual_world`,`active`) VALUES (%d,%f,%f,%f,%d,%d,1) ON DUPLICATE KEY UPDATE `x`=VALUES(`x`),`y`=VALUES(`y`),`z`=VALUES(`z`),`interior`=VALUES(`interior`),`virtual_world`=VALUES(`virtual_world`),`active`=1",
        stepid, gBRExamX[stepid], gBRExamY[stepid], gBRExamZ[stepid], gBRExamInterior[stepid], gBRExamWorld[stepid]);
    mysql_tquery(g_SQL, query);
    new message[96];
    format(message, sizeof(message), "Точка автошколы %d сохранена. Всего точек: %d/%d.", stepid, gBRExamPointCount, BR_EXAM_MAX_STEPS);
    return BR_UINotify(playerid, message, BR_UI_COLOR_GREEN);
}

stock BR_DrivingExamStart(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (gBRExamActive[playerid]) return BR_UINotify(playerid, "Экзамен уже идёт.", BR_UI_COLOR_GOLD);
    if (gCarLicense[playerid]) return BR_UINotify(playerid, "У вас уже есть водительское удостоверение.", BR_UI_COLOR_GOLD);
    if (gBRExamPointCount < 3) return BR_UINotify(playerid, "Маршрут автошколы ещё не настроен администрацией.", BR_UI_COLOR_RED);
    for (new i = 0; i < gBRExamPointCount; i++)
        if (!gBRExamPointReady[i]) return BR_UINotify(playerid, "В маршруте есть пропущенная точка. Сообщите администрации.", BR_UI_COLOR_RED);
    if (!IsPlayerInAnyVehicle(playerid) || GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
        return BR_UINotify(playerid, "Для экзамена сядьте за руль учебного или личного автомобиля.", BR_UI_COLOR_RED);
    if (GetPlayerInterior(playerid) != gBRExamInterior[0] || GetPlayerVirtualWorld(playerid) != gBRExamWorld[0])
        return BR_UINotify(playerid, "Вы находитесь не в том мире, где начинается маршрут автошколы.", BR_UI_COLOR_RED);
    if (!IsPlayerInRangeOfPoint(playerid, 12.0, gBRExamX[0], gBRExamY[0], gBRExamZ[0]))
        return BR_UINotify(playerid, "Подъедьте к стартовой точке автошколы.", BR_UI_COLOR_RED);
    if (GetPlayerMoney(playerid) < BR_EXAM_PRICE) return BR_UINotify(playerid, "Недостаточно денег для оплаты экзамена.", BR_UI_COLOR_RED);
    if (!RemovePlayerCash(playerid, BR_EXAM_PRICE)) return 0;
    gBRExamActive[playerid] = true;
    gBRExamVehicle[playerid] = GetPlayerVehicleID(playerid);
    gBRExamStep[playerid] = 0;
    gBRExamStartedAt[playerid] = GetTickCount();
    gBRExamSession[playerid] = gSessionToken[playerid];
    gBRExamFaults[playerid] = 0;
    gBRExamLastSpeed[playerid] = 0;
    gBRExamLastSpeedTick[playerid] = 0;
    SetPlayerCheckpoint(playerid, gBRExamX[0], gBRExamY[0], gBRExamZ[0], BR_EXAM_POINT_RADIUS);
    BR_ExamRefreshUI(playerid);
    BR_UINotify(playerid, "Экзамен начался. Следуйте всем контрольным точкам по порядку.", BR_UI_COLOR_GREEN);
    return 1;
}

stock BR_DrivingExamStop(playerid, bool:refund)
{
    if (!gBRExamActive[playerid]) return 0;
    gBRExamActive[playerid] = false;
    DisablePlayerCheckpoint(playerid);
    if (refund) AddPlayerCash(playerid, BR_EXAM_PRICE);
    gBRExamVehicle[playerid] = INVALID_VEHICLE_ID;
    gBRExamStep[playerid] = 0;
    BR_ExamRefreshUI(playerid);
    return 1;
}

stock BR_DrivingExamPass(playerid)
{
    if (!gBRExamActive[playerid]) return 0;
    BR_DrivingExamStop(playerid, false);
    gCarLicense[playerid] = 1;
    new query[192];
    mysql_format(g_SQL, query, sizeof(query), "UPDATE `accounts` SET `car_license`=1 WHERE `id`=%d", gAccountID[playerid]);
    mysql_tquery(g_SQL, query);
    BR_UINotify(playerid, "Экзамен сдан! Водительское удостоверение получено.", BR_UI_COLOR_GREEN);
    BR_UIRefreshIdentity(playerid);
    BR_UIRefreshHUD(playerid);
    return 1;
}

stock BR_DrivingExamFail(playerid, const reason[])
{
    if (!gBRExamActive[playerid]) return 0;
    BR_DrivingExamStop(playerid, false);
    new message[160];
    format(message, sizeof(message), "Экзамен не сдан: %s. Повторная попытка доступна после нового оформления.", reason);
    BR_UINotify(playerid, message, BR_UI_COLOR_RED);
    return 1;
}

stock BR_DrivingExamCheckpoint(playerid)
{
    if (!IsValidLoggedPlayer(playerid) || !gBRExamActive[playerid]) return 0;
    if (!IsPlayerInAnyVehicle(playerid) || GetPlayerState(playerid) != PLAYER_STATE_DRIVER || GetPlayerVehicleID(playerid) != gBRExamVehicle[playerid])
        return BR_DrivingExamFail(playerid, "вы покинули экзаменационный автомобиль"), 1;
    gBRExamStep[playerid]++;
    if (gBRExamStep[playerid] >= gBRExamPointCount)
    {
        BR_DrivingExamPass(playerid);
        return 1;
    }
    SetPlayerCheckpoint(playerid, gBRExamX[gBRExamStep[playerid]], gBRExamY[gBRExamStep[playerid]], gBRExamZ[gBRExamStep[playerid]], BR_EXAM_POINT_RADIUS);
    BR_ExamRefreshUI(playerid);
    new message[96];
    format(message, sizeof(message), "Контрольная точка %d/%d пройдена.", gBRExamStep[playerid], gBRExamPointCount);
    BR_UINotify(playerid, message, BR_UI_COLOR_GOLD);
    return 1;
}

stock BR_DrivingExamOnSecond()
{
    new now = GetTickCount();
    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
    {
        if (!gBRExamActive[playerid] || !IsValidLoggedPlayer(playerid)) continue;
        if (gSessionToken[playerid] != gBRExamSession[playerid])
        {
            BR_DrivingExamStop(playerid, false);
            continue;
        }
        if (!IsPlayerInAnyVehicle(playerid) || GetPlayerState(playerid) != PLAYER_STATE_DRIVER || GetPlayerVehicleID(playerid) != gBRExamVehicle[playerid])
        {
            BR_DrivingExamFail(playerid, "покидание водительского места");
            continue;
        }
        if (GetPlayerInterior(playerid) != gBRExamInterior[gBRExamStep[playerid]] || GetPlayerVirtualWorld(playerid) != gBRExamWorld[gBRExamStep[playerid]])
        {
            BR_DrivingExamFail(playerid, "изменение интерьера или виртуального мира");
            continue;
        }
        if (now - gBRExamStartedAt[playerid] > BR_EXAM_DURATION * 1000)
        {
            BR_DrivingExamFail(playerid, "время экзамена истекло");
            continue;
        }
        if (gBRExamUIOpen[playerid] && now - gBRExamLastRefresh[playerid] >= BR_EXAM_UI_REFRESH)
        {
            gBRExamLastRefresh[playerid] = now;
            BR_ExamRefreshUI(playerid);
        }
    }
    return 1;
}

stock BR_DrivingExamCommand(playerid, const cmd[], const args[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (!strcmp(cmd, "/drivingtest", true) || !strcmp(cmd, "/autoschool", true))
    {
        BR_ExamShow(playerid);
        return 1;
    }
    if (!strcmp(cmd, "/examstop", true))
    {
        if (!BR_DrivingExamStop(playerid, false)) BR_UINotify(playerid, "Сейчас экзамен не идёт.", BR_UI_COLOR_GOLD);
        else BR_UINotify(playerid, "Экзамен остановлен без возврата оплаты.", BR_UI_COLOR_RED);
        return 1;
    }
    if (!strcmp(cmd, "/examset", true))
    {
        if (gAdmin[playerid] < 10) return BR_UINotify(playerid, "Требуется 10-й уровень администратора.", BR_UI_COLOR_RED), 1;
        new index, token[12];
        index = 0;
        GetToken(args, index, token, sizeof(token));
        if (!strlen(token)) return SendUsage(playerid, "Использование: /examset [точка 0-5]"), 1;
        BR_DrivingExamSetPoint(playerid, strval(token));
        return 1;
    }
    if (!strcmp(cmd, "/examroute", true))
    {
        new message[96];
        format(message, sizeof(message), "Маршрут автошколы: %d/%d контрольных точек.", gBRExamPointCount, BR_EXAM_MAX_STEPS);
        return BR_UINotify(playerid, message, BR_UI_COLOR_TEXT), 1;
    }
    return 0;
}

stock BR_DrivingExamOnClick(playerid, PlayerText:clicked)
{
    if (!gBRExamUIReady[playerid] || !gBRExamUIOpen[playerid]) return 0;
    if (clicked == gBRExamTD[playerid][11])
    {
        BR_DrivingExamStart(playerid);
        BR_ExamRefreshUI(playerid);
        return 1;
    }
    if (clicked == gBRExamTD[playerid][12])
    {
        if (gBRExamActive[playerid]) BR_DrivingExamStop(playerid, false);
        BR_ExamRefreshUI(playerid);
        return 1;
    }
    if (clicked == gBRExamTD[playerid][13])
    {
        BR_ExamHide(playerid);
        return 1;
    }
    return 0;
}

stock BR_DrivingExamOnEscape(playerid, Text:clickedid)
{
    if (clickedid == Text:INVALID_TEXT_DRAW && gBRExamUIOpen[playerid])
        return BR_ExamHide(playerid), 1;
    return 0;
}

stock BR_DrivingExamOnConnect(playerid)
{
    gBRExamActive[playerid] = false;
    gBRExamVehicle[playerid] = INVALID_VEHICLE_ID;
    gBRExamStep[playerid] = 0;
    gBRExamStartedAt[playerid] = 0;
    gBRExamSession[playerid] = 0;
    gBRExamFaults[playerid] = 0;
    gBRExamLastSpeed[playerid] = 0;
    gBRExamLastSpeedTick[playerid] = 0;
    gBRExamUIReady[playerid] = false;
    gBRExamUIOpen[playerid] = false;
    gBRExamLastRefresh[playerid] = 0;
    return 1;
}

stock BR_DrivingExamOnDisconnect(playerid)
{
    if (gBRExamActive[playerid]) DisablePlayerCheckpoint(playerid);
    gBRExamActive[playerid] = false;
    BR_ExamDestroy(playerid);
    return 1;
}
