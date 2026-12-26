#if defined _BLINK_BR_SKILLS_INC
    #endinput
#endif
#define _BLINK_BR_SKILLS_INC

/* Character progression: persistent professional skills and a real PlayerTextDraw tree. */
#define BR_SKILL_COUNT            (5)
#define BR_SKILL_MAX_LEVEL        (10)
#define BR_SKILL_TD_COUNT         (28)
#define BR_SKILL_POINTS_PER_LEVEL (1)
#define BR_SKILL_DIALOG_INFO      (6600)

#define BR_SKILL_DRIVING          (1)
#define BR_SKILL_WORK             (2)
#define BR_SKILL_MEDICAL          (3)
#define BR_SKILL_MECHANIC         (4)
#define BR_SKILL_FISHING          (5)

enum E_BR_SKILL_TD
{
    BRSK_BG,
    BRSK_TOP,
    BRSK_LEFT,
    BRSK_TITLE,
    BRSK_POINTS,
    BRSK_SUBTITLE,
    BRSK_DRIVING_BG,
    BRSK_DRIVING_NAME,
    BRSK_DRIVING_LEVEL,
    BRSK_DRIVING_XP,
    BRSK_DRIVING_UP,
    BRSK_WORK_BG,
    BRSK_WORK_NAME,
    BRSK_WORK_LEVEL,
    BRSK_WORK_XP,
    BRSK_WORK_UP,
    BRSK_MEDICAL_BG,
    BRSK_MEDICAL_NAME,
    BRSK_MEDICAL_LEVEL,
    BRSK_MEDICAL_XP,
    BRSK_MEDICAL_UP,
    BRSK_MECHANIC_BG,
    BRSK_MECHANIC_NAME,
    BRSK_MECHANIC_LEVEL,
    BRSK_MECHANIC_XP,
    BRSK_MECHANIC_UP,
    BRSK_CLOSE,
    BRSK_FOOTER
};

new PlayerText:gBRSkillTD[MAX_PLAYERS][BR_SKILL_TD_COUNT];
new bool:gBRSkillTDReady[MAX_PLAYERS];
new bool:gBRSkillTDAOpen[MAX_PLAYERS];
new gBRSkillLevel[MAX_PLAYERS][BR_SKILL_COUNT + 1];
new gBRSkillXP[MAX_PLAYERS][BR_SKILL_COUNT + 1];
new gBRSkillPoints[MAX_PLAYERS];
new gBRSkillPendingLevel[MAX_PLAYERS];
new gBRSkillSession[MAX_PLAYERS];

forward BR_OnSkillsLoaded(playerid, sessionToken);

stock BR_SkillName(skillid, output[], outputSize)
{
    switch (skillid)
    {
        case BR_SKILL_DRIVING: format(output, outputSize, "Вождение");
        case BR_SKILL_WORK: format(output, outputSize, "Профессии");
        case BR_SKILL_MEDICAL: format(output, outputSize, "Медицина");
        case BR_SKILL_MECHANIC: format(output, outputSize, "Механика");
        case BR_SKILL_FISHING: format(output, outputSize, "Рыбалка");
        default: format(output, outputSize, "Неизвестный навык");
    }
    return 1;
}

stock BR_SkillReset(playerid)
{
    gBRSkillTDReady[playerid] = false;
    gBRSkillTDAOpen[playerid] = false;
    gBRSkillPoints[playerid] = 0;
    gBRSkillPendingLevel[playerid] = 0;
    gBRSkillSession[playerid] = 0;
    for (new skillid = 0; skillid <= BR_SKILL_COUNT; skillid++)
    {
        gBRSkillLevel[playerid][skillid] = 1;
        gBRSkillXP[playerid][skillid] = 0;
    }
    return 1;
}

stock BR_SkillLoad(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new query[256];
    mysql_format(g_SQL, query, sizeof(query),
        "SELECT a.`skill_points`,s.`skill_id`,s.`level`,s.`xp` FROM `accounts` a LEFT JOIN `br_player_skills` s ON s.`account_id`=a.`id` WHERE a.`id`=%d",
        gAccountID[playerid]);
    mysql_tquery(g_SQL, query, "BR_OnSkillsLoaded", "ii", playerid, gSessionToken[playerid]);
    return 1;
}

public BR_OnSkillsLoaded(playerid, sessionToken)
{
    if (!IsValidLoggedPlayer(playerid) || gSessionToken[playerid] != sessionToken) return 1;
    new rows;
    cache_get_row_count(rows);
    for (new row = 0; row < rows; row++)
    {
        new skillid, level, xp;
        cache_get_value_name_int(row, "skill_points", gBRSkillPoints[playerid]);
        cache_get_value_name_int(row, "skill_id", skillid);
        cache_get_value_name_int(row, "level", level);
        cache_get_value_name_int(row, "xp", xp);
        if (skillid < 1 || skillid > BR_SKILL_COUNT) continue;
        if (level < 1) level = 1;
        if (level > BR_SKILL_MAX_LEVEL) level = BR_SKILL_MAX_LEVEL;
        if (xp < 0) xp = 0;
        gBRSkillLevel[playerid][skillid] = level;
        gBRSkillXP[playerid][skillid] = xp;
    }
    if (gBRSkillPoints[playerid] < 0) gBRSkillPoints[playerid] = 0;
    BR_SkillRefresh(playerid);
    return 1;
}

stock BR_SkillSave(playerid, skillid)
{
    if (!IsValidLoggedPlayer(playerid) || skillid < 1 || skillid > BR_SKILL_COUNT) return 0;
    new query[256];
    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO `br_player_skills` (`account_id`,`skill_id`,`level`,`xp`) VALUES (%d,%d,%d,%d) ON DUPLICATE KEY UPDATE `level`=VALUES(`level`),`xp`=VALUES(`xp`)",
        gAccountID[playerid], skillid, gBRSkillLevel[playerid][skillid], gBRSkillXP[playerid][skillid]);
    mysql_tquery(g_SQL, query);
    mysql_format(g_SQL, query, sizeof(query), "UPDATE `accounts` SET `skill_points`=%d WHERE `id`=%d",
        gBRSkillPoints[playerid], gAccountID[playerid]);
    mysql_tquery(g_SQL, query);
    return 1;
}

stock BR_SkillBox(playerid, index, Float:x, Float:y, Float:w, Float:h, color)
{
    gBRSkillTD[playerid][index] = CreatePlayerTextDraw(playerid, x, y, " ");
    PlayerTextDrawFont(playerid, gBRSkillTD[playerid][index], 1);
    PlayerTextDrawLetterSize(playerid, gBRSkillTD[playerid][index], 0.0, 1.0);
    PlayerTextDrawTextSize(playerid, gBRSkillTD[playerid][index], x + w, y + h);
    PlayerTextDrawUseBox(playerid, gBRSkillTD[playerid][index], 1);
    PlayerTextDrawBoxColor(playerid, gBRSkillTD[playerid][index], color);
    PlayerTextDrawSetShadow(playerid, gBRSkillTD[playerid][index], 0);
    PlayerTextDrawSetOutline(playerid, gBRSkillTD[playerid][index], 0);
    return 1;
}

stock BR_SkillLabel(playerid, index, Float:x, Float:y, const label[], color, Float:sx = 0.16, Float:sy = 0.78)
{
    gBRSkillTD[playerid][index] = CreatePlayerTextDraw(playerid, x, y, label);
    PlayerTextDrawFont(playerid, gBRSkillTD[playerid][index], 1);
    PlayerTextDrawLetterSize(playerid, gBRSkillTD[playerid][index], sx, sy);
    PlayerTextDrawColor(playerid, gBRSkillTD[playerid][index], color);
    PlayerTextDrawSetShadow(playerid, gBRSkillTD[playerid][index], 1);
    PlayerTextDrawSetOutline(playerid, gBRSkillTD[playerid][index], 0);
    PlayerTextDrawSetProportional(playerid, gBRSkillTD[playerid][index], 1);
    return 1;
}

stock BR_SkillButton(playerid, index, Float:x, Float:y, const label[], Float:right, Float:bottom, color, boxColor)
{
    BR_SkillLabel(playerid, index, x, y, label, color, 0.15, 0.78);
    PlayerTextDrawUseBox(playerid, gBRSkillTD[playerid][index], 1);
    PlayerTextDrawBoxColor(playerid, gBRSkillTD[playerid][index], boxColor);
    PlayerTextDrawTextSize(playerid, gBRSkillTD[playerid][index], right, bottom);
    PlayerTextDrawSetSelectable(playerid, gBRSkillTD[playerid][index], 1);
    return 1;
}

stock BR_SkillCreate(playerid)
{
    if (gBRSkillTDReady[playerid]) return 1;
    BR_SkillBox(playerid, BRSK_BG, 102.0, 56.0, 436.0, 326.0, BR_UI_COLOR_BG);
    BR_SkillBox(playerid, BRSK_TOP, 102.0, 56.0, 436.0, 4.0, BR_UI_COLOR_ACCENT);
    BR_SkillBox(playerid, BRSK_LEFT, 102.0, 56.0, 3.0, 326.0, BR_UI_COLOR_ACCENT);
    BR_SkillLabel(playerid, BRSK_TITLE, 126.0, 76.0, "BLINK PROFILE  /  SKILL TREE", BR_UI_COLOR_TEXT, 0.25, 1.05);
    BR_SkillLabel(playerid, BRSK_POINTS, 410.0, 81.0, "POINTS: 0", BR_UI_COLOR_GOLD);
    BR_SkillLabel(playerid, BRSK_SUBTITLE, 126.0, 108.0, "ПРОФЕССИОНАЛЬНОЕ РАЗВИТИЕ ПЕРСОНАЖА", BR_UI_COLOR_MUTED, 0.13, 0.65);

    BR_SkillBox(playerid, BRSK_DRIVING_BG, 126.0, 141.0, 184.0, 64.0, BR_UI_COLOR_PANEL2);
    BR_SkillLabel(playerid, BRSK_DRIVING_NAME, 138.0, 151.0, "DRIVING", BR_UI_COLOR_TEXT);
    BR_SkillLabel(playerid, BRSK_DRIVING_LEVEL, 138.0, 170.0, "LEVEL 1", BR_UI_COLOR_GREEN);
    BR_SkillLabel(playerid, BRSK_DRIVING_XP, 138.0, 188.0, "XP 0 / 100", BR_UI_COLOR_MUTED, 0.12, 0.60);
    BR_SkillButton(playerid, BRSK_DRIVING_UP, 262.0, 154.0, "+", 295.0, 188.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_ACCENT);

    BR_SkillBox(playerid, BRSK_WORK_BG, 330.0, 141.0, 184.0, 64.0, BR_UI_COLOR_PANEL2);
    BR_SkillLabel(playerid, BRSK_WORK_NAME, 342.0, 151.0, "WORK", BR_UI_COLOR_TEXT);
    BR_SkillLabel(playerid, BRSK_WORK_LEVEL, 342.0, 170.0, "LEVEL 1", BR_UI_COLOR_GREEN);
    BR_SkillLabel(playerid, BRSK_WORK_XP, 342.0, 188.0, "XP 0 / 100", BR_UI_COLOR_MUTED, 0.12, 0.60);
    BR_SkillButton(playerid, BRSK_WORK_UP, 466.0, 154.0, "+", 499.0, 188.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_ACCENT);

    BR_SkillBox(playerid, BRSK_MEDICAL_BG, 126.0, 219.0, 184.0, 64.0, BR_UI_COLOR_PANEL2);
    BR_SkillLabel(playerid, BRSK_MEDICAL_NAME, 138.0, 229.0, "MEDICAL", BR_UI_COLOR_TEXT);
    BR_SkillLabel(playerid, BRSK_MEDICAL_LEVEL, 138.0, 248.0, "LEVEL 1", BR_UI_COLOR_GREEN);
    BR_SkillLabel(playerid, BRSK_MEDICAL_XP, 138.0, 266.0, "XP 0 / 100", BR_UI_COLOR_MUTED, 0.12, 0.60);
    BR_SkillButton(playerid, BRSK_MEDICAL_UP, 262.0, 232.0, "+", 295.0, 266.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_ACCENT);

    BR_SkillBox(playerid, BRSK_MECHANIC_BG, 330.0, 219.0, 184.0, 64.0, BR_UI_COLOR_PANEL2);
    BR_SkillLabel(playerid, BRSK_MECHANIC_NAME, 342.0, 229.0, "MECHANIC", BR_UI_COLOR_TEXT);
    BR_SkillLabel(playerid, BRSK_MECHANIC_LEVEL, 342.0, 248.0, "LEVEL 1", BR_UI_COLOR_GREEN);
    BR_SkillLabel(playerid, BRSK_MECHANIC_XP, 342.0, 266.0, "XP 0 / 100", BR_UI_COLOR_MUTED, 0.12, 0.60);
    BR_SkillButton(playerid, BRSK_MECHANIC_UP, 466.0, 232.0, "+", 499.0, 266.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_ACCENT);

    BR_SkillButton(playerid, BRSK_CLOSE, 126.0, 310.0, "CLOSE", 514.0, 342.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL);
    BR_SkillLabel(playerid, BRSK_FOOTER, 126.0, 353.0, "SKILL POINTS ARE EARNED THROUGH CHARACTER LEVELS", BR_UI_COLOR_MUTED, 0.11, 0.58);
    gBRSkillTDReady[playerid] = true;
    return 1;
}

stock BR_SkillRefresh(playerid)
{
    if (!gBRSkillTDReady[playerid]) return 0;
    new text[48];
    format(text, sizeof(text), "POINTS: %d", gBRSkillPoints[playerid]);
    PlayerTextDrawSetString(playerid, gBRSkillTD[playerid][BRSK_POINTS], text);
    new levelIndex[4] = {BRSK_DRIVING_LEVEL, BRSK_WORK_LEVEL, BRSK_MEDICAL_LEVEL, BRSK_MECHANIC_LEVEL};
    new xpIndex[4] = {BRSK_DRIVING_XP, BRSK_WORK_XP, BRSK_MEDICAL_XP, BRSK_MECHANIC_XP};
    new skillId[4] = {BR_SKILL_DRIVING, BR_SKILL_WORK, BR_SKILL_MEDICAL, BR_SKILL_MECHANIC};
    for (new i = 0; i < 4; i++)
    {
        format(text, sizeof(text), "LEVEL %d / %d", gBRSkillLevel[playerid][skillId[i]], BR_SKILL_MAX_LEVEL);
        PlayerTextDrawSetString(playerid, gBRSkillTD[playerid][levelIndex[i]], text);
        format(text, sizeof(text), "XP %d / %d", gBRSkillXP[playerid][skillId[i]], 100 * gBRSkillLevel[playerid][skillId[i]]);
        PlayerTextDrawSetString(playerid, gBRSkillTD[playerid][xpIndex[i]], text);
    }
    return 1;
}

stock BR_SkillShow(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    BR_SkillCreate(playerid);
    BR_UIHidePanel(playerid);
    if (gInventoryOpen[playerid]) HideInventory(playerid);
    if (gRadioOpen[playerid])
    {
        gRadioOpen[playerid] = false;
        for (new i = 0; i < RADIO_COUNT; i++) PlayerTextDrawHide(playerid, gRadioTD[playerid][i]);
    }
    BR_SkillRefresh(playerid);
    gBRSkillTDAOpen[playerid] = true;
    for (new i = 0; i < BR_SKILL_TD_COUNT; i++) PlayerTextDrawShow(playerid, gBRSkillTD[playerid][i]);
    SelectTextDraw(playerid, BR_UI_COLOR_ACCENT);
    return 1;
}

stock BR_SkillHide(playerid)
{
    if (!gBRSkillTDReady[playerid] || !gBRSkillTDAOpen[playerid]) return 0;
    for (new i = 0; i < BR_SKILL_TD_COUNT; i++) PlayerTextDrawHide(playerid, gBRSkillTD[playerid][i]);
    gBRSkillTDAOpen[playerid] = false;
    CancelSelectTextDraw(playerid);
    return 1;
}

stock BR_SkillDestroy(playerid)
{
    if (!gBRSkillTDReady[playerid]) return 0;
    if (gBRSkillTDAOpen[playerid]) BR_SkillHide(playerid);
    for (new i = 0; i < BR_SKILL_TD_COUNT; i++) PlayerTextDrawDestroy(playerid, gBRSkillTD[playerid][i]);
    gBRSkillTDReady[playerid] = false;
    return 1;
}

stock BR_SkillSpend(playerid, skillid)
{
    if (!IsValidLoggedPlayer(playerid) || skillid < 1 || skillid > BR_SKILL_COUNT) return 0;
    if (gBRSkillPoints[playerid] <= 0) return BR_UINotify(playerid, "Нет свободных очков навыков.", BR_UI_COLOR_RED);
    if (gBRSkillLevel[playerid][skillid] >= BR_SKILL_MAX_LEVEL)
        return BR_UINotify(playerid, "Этот навык уже достиг максимального уровня.", BR_UI_COLOR_GOLD);
    gBRSkillPoints[playerid]--;
    gBRSkillLevel[playerid][skillid]++;
    BR_SkillSave(playerid, skillid);
    BR_SkillRefresh(playerid);
    new name[32], message[96];
    BR_SkillName(skillid, name, sizeof(name));
    format(message, sizeof(message), "Навык %s повышен до %d уровня.", name, gBRSkillLevel[playerid][skillid]);
    BR_UINotify(playerid, message, BR_UI_COLOR_GREEN);
    return 1;
}

stock BR_SkillAwardXP(playerid, skillid, amount)
{
    if (!IsValidLoggedPlayer(playerid) || skillid < 1 || skillid > BR_SKILL_COUNT || amount <= 0) return 0;
    if (gBRSkillLevel[playerid][skillid] >= BR_SKILL_MAX_LEVEL) return 0;
    gBRSkillXP[playerid][skillid] += amount;
    new threshold = 100 * gBRSkillLevel[playerid][skillid];
    while (gBRSkillXP[playerid][skillid] >= threshold && gBRSkillLevel[playerid][skillid] < BR_SKILL_MAX_LEVEL)
    {
        gBRSkillXP[playerid][skillid] -= threshold;
        gBRSkillLevel[playerid][skillid]++;
        gBRSkillPoints[playerid]++;
        threshold = 100 * gBRSkillLevel[playerid][skillid];
        BR_UINotify(playerid, "Профессиональный навык повысился. Получено очко навыка.", BR_UI_COLOR_GOLD);
    }
    BR_SkillSave(playerid, skillid);
    BR_SkillRefresh(playerid);
    return 1;
}

stock BR_SkillJobBonus(playerid, amount)
{
    if (!IsValidLoggedPlayer(playerid) || amount <= 0) return amount;
    return amount + ((amount * (gBRSkillLevel[playerid][BR_SKILL_WORK] - 1)) / 100 * 3);
}

stock BR_SkillVehicleBonus(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    return gBRSkillLevel[playerid][BR_SKILL_DRIVING] - 1;
}

stock BR_SkillOnClick(playerid, PlayerText:clicked)
{
    if (!gBRSkillTDAOpen[playerid]) return 0;
    if (clicked == gBRSkillTD[playerid][BRSK_CLOSE]) return BR_SkillHide(playerid);
    if (clicked == gBRSkillTD[playerid][BRSK_DRIVING_UP]) return BR_SkillSpend(playerid, BR_SKILL_DRIVING);
    if (clicked == gBRSkillTD[playerid][BRSK_WORK_UP]) return BR_SkillSpend(playerid, BR_SKILL_WORK);
    if (clicked == gBRSkillTD[playerid][BRSK_MEDICAL_UP]) return BR_SkillSpend(playerid, BR_SKILL_MEDICAL);
    if (clicked == gBRSkillTD[playerid][BRSK_MECHANIC_UP]) return BR_SkillSpend(playerid, BR_SKILL_MECHANIC);
    return 0;
}

stock BR_SkillOnEscape(playerid, Text:clickedid)
{
    if (clickedid == Text:INVALID_TEXT_DRAW && gBRSkillTDAOpen[playerid])
        return BR_SkillHide(playerid);
    return 0;
}

stock BR_SkillCommand(playerid, const cmd[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (!strcmp(cmd, "/skills", true) || !strcmp(cmd, "/skilltree", true)) return BR_SkillShow(playerid);
    return 0;
}

stock BR_SkillOnConnect(playerid) { return BR_SkillReset(playerid); }
stock BR_SkillOnLogin(playerid) { return BR_SkillLoad(playerid); }
stock BR_SkillOnDisconnect(playerid) { return BR_SkillDestroy(playerid); }
