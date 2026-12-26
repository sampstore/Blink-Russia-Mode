#if defined _BLINK_BR_UI_CORE_INC
    #endinput
#endif
#define _BLINK_BR_UI_CORE_INC

/*
 * Blink Russia RP - shared PlayerTextDraw interface.
 * All screen layouts use the standard SA-MP 640x448 coordinate space.
 * This module owns only presentation state; gameplay mutations are delegated
 * to the relevant server-side modules.
 */

#define BR_SCREEN_NONE       (0)
#define BR_SCREEN_PHONE      (1)
#define BR_SCREEN_BANK       (2)
#define BR_SCREEN_ID         (3)
#define BR_SCREEN_VEHICLE    (4)
#define BR_SCREEN_JOBS       (5)
#define BR_SCREEN_FACTION    (6)
#define BR_SCREEN_ADMIN      (7)
#define BR_SCREEN_PROPERTY   (8)

#define BR_UI_COLOR_BG       (0xF00B1018)
#define BR_UI_COLOR_PANEL    (0xF0141C27)
#define BR_UI_COLOR_PANEL2   (0xF01B2634)
#define BR_UI_COLOR_ACCENT   (0xE32645FF)
#define BR_UI_COLOR_TEXT     (0xF2F5F9FF)
#define BR_UI_COLOR_MUTED    (0x8E9BADFF)
#define BR_UI_COLOR_GREEN    (0x48D597FF)
#define BR_UI_COLOR_RED      (0xE85B68FF)
#define BR_UI_COLOR_GOLD     (0xF4C66AFF)

#define BR_UI_NOTIFY_TIME    (3500)
#define BR_UI_HUD_INTERVAL   (1000)

#define BR_DLG_BANK_AMOUNT   (4800)
#define BR_DLG_BANK_TARGET   (4801)
#define BR_DLG_BANK_TRANSFER (4802)
#define BR_DLG_JOB_CONFIRM   (4810)
#define BR_DLG_PROPERTY_NAME (4820)

forward BR_BankRequest(playerid, action);
forward BR_VehicleAction(playerid, action);
forward BR_JobSelect(playerid, jobid);
forward BR_UINotifyHide(playerid);
forward BR_FactionUIAction(playerid, action);
forward BR_AdminUIAction(playerid, action);
forward BR_PropertyUIAction(playerid, action);
forward BR_OnDialogResponse(playerid, dialogid, response, listitem, inputtext[]);
forward BR_OnUISecond();
forward BR_OnJobCheckpoint(playerid);

/* PlayerTextDraw indexes. Every player gets one compact, reusable UI bank. */
enum E_BR_UI_TD
{
    BRUI_HUD_BG,
    BRUI_HUD_ACCENT,
    BRUI_HUD_BRAND,
    BRUI_HUD_NAME,
    BRUI_HUD_CASH,
    BRUI_HUD_BANK,
    BRUI_HUD_LEVEL,
    BRUI_HUD_FACTION,
    BRUI_HUD_JOB,
    BRUI_HUD_NEEDS,
    BRUI_HUD_CLOCK,
    BRUI_HUD_SERVER,

    BRUI_PHONE_BG,
    BRUI_PHONE_TOP,
    BRUI_PHONE_BRAND,
    BRUI_PHONE_CLOCK,
    BRUI_PHONE_BANK,
    BRUI_PHONE_INVENTORY,
    BRUI_PHONE_ID,
    BRUI_PHONE_JOBS,
    BRUI_PHONE_FACTION,
    BRUI_PHONE_VEHICLE,
    BRUI_PHONE_PROPERTY,
    BRUI_PHONE_ADMIN,
    BRUI_PHONE_CLOSE,
    BRUI_PHONE_FOOTER,

    BRUI_BANK_BG,
    BRUI_BANK_TOP,
    BRUI_BANK_TITLE,
    BRUI_BANK_SUBTITLE,
    BRUI_BANK_BALANCE_LABEL,
    BRUI_BANK_BALANCE,
    BRUI_BANK_CASH_LABEL,
    BRUI_BANK_CASH,
    BRUI_BANK_DEPOSIT,
    BRUI_BANK_WITHDRAW,
    BRUI_BANK_TRANSFER,
    BRUI_BANK_HISTORY,
    BRUI_BANK_CLOSE,
    BRUI_BANK_FOOTER,

    BRUI_ID_BG,
    BRUI_ID_TOP,
    BRUI_ID_TITLE,
    BRUI_ID_NAME,
    BRUI_ID_NUMBER,
    BRUI_ID_LEVEL,
    BRUI_ID_FACTION,
    BRUI_ID_JOB,
    BRUI_ID_LICENSES,
    BRUI_ID_ISSUED,
    BRUI_ID_CLOSE,

    BRUI_CAR_BG,
    BRUI_CAR_TOP,
    BRUI_CAR_TITLE,
    BRUI_CAR_MODEL,
    BRUI_CAR_SPEED,
    BRUI_CAR_FUEL,
    BRUI_CAR_ENGINE,
    BRUI_CAR_LIGHTS,
    BRUI_CAR_LOCK,
    BRUI_CAR_LEFT,
    BRUI_CAR_RIGHT,
    BRUI_CAR_HAZARD,
    BRUI_CAR_SIGNAL_OFF,
    BRUI_CAR_RADIO,
    BRUI_CAR_NITRO,
    BRUI_CAR_ENGINE_STATUS,
    BRUI_CAR_CLOSE,
    BRUI_CAR_FOOTER,

    BRUI_JOB_BG,
    BRUI_JOB_TOP,
    BRUI_JOB_TITLE,
    BRUI_JOB_STATUS,
    BRUI_JOB_COURIER,
    BRUI_JOB_TAXI,
    BRUI_JOB_TRUCKER,
    BRUI_JOB_BUS,
    BRUI_JOB_FARMER,
    BRUI_JOB_START,
    BRUI_JOB_STOP,
    BRUI_JOB_CLOSE,
    BRUI_JOB_FOOTER,

    BRUI_FACTION_BG,
    BRUI_FACTION_TOP,
    BRUI_FACTION_TITLE,
    BRUI_FACTION_NAME,
    BRUI_FACTION_RANK,
    BRUI_FACTION_DUTY,
    BRUI_FACTION_DUTY_BUTTON,
    BRUI_FACTION_CHAT,
    BRUI_FACTION_INVITE,
    BRUI_FACTION_MEMBERS,
    BRUI_FACTION_LEAVE,
    BRUI_FACTION_CLOSE,
    BRUI_FACTION_FOOTER,

    BRUI_ADMIN_BG,
    BRUI_ADMIN_TOP,
    BRUI_ADMIN_TITLE,
    BRUI_ADMIN_REPORTS,
    BRUI_ADMIN_GOTO,
    BRUI_ADMIN_GETHERE,
    BRUI_ADMIN_KICK,
    BRUI_ADMIN_MUTE,
    BRUI_ADMIN_BAN,
    BRUI_ADMIN_VEHICLE,
    BRUI_ADMIN_CLOSE,
    BRUI_ADMIN_FOOTER,

    BRUI_PROPERTY_BG,
    BRUI_PROPERTY_TOP,
    BRUI_PROPERTY_TITLE,
    BRUI_PROPERTY_NAME,
    BRUI_PROPERTY_OWNER,
    BRUI_PROPERTY_PRICE,
    BRUI_PROPERTY_BUY,
    BRUI_PROPERTY_ENTER,
    BRUI_PROPERTY_LOCK,
    BRUI_PROPERTY_COLLECT,
    BRUI_PROPERTY_CLOSE,
    BRUI_PROPERTY_FOOTER,

    BRUI_TOAST_BG,
    BRUI_TOAST_TEXT,
    BRUI_TD_COUNT
};

new PlayerText:gBRUI[MAX_PLAYERS][BRUI_TD_COUNT];
new bool:gBRUIReady[MAX_PLAYERS];
new bool:gBRHUDVisible[MAX_PLAYERS];
new gBRUIScreen[MAX_PLAYERS];
new gBRNotifyTimer[MAX_PLAYERS];
new gBRNotifyColor[MAX_PLAYERS];
new gBRNotifyText[MAX_PLAYERS][144];
new gBRLastHudUpdate[MAX_PLAYERS];

stock BR_GetFactionName(factionid, output[], outputSize)
{
    switch (factionid)
    {
        case 1: format(output, outputSize, "POLICE DEPARTMENT");
        case 2: format(output, outputSize, "MEDICAL SERVICE");
        case 3: format(output, outputSize, "GOVERNMENT");
        case 4: format(output, outputSize, "ROAD SERVICE");
        case 5: format(output, outputSize, "NEWS AGENCY");
        default: format(output, outputSize, "NO FACTION");
    }
    return 1;
}

stock BR_GetJobName(jobid, output[], outputSize)
{
    switch (jobid)
    {
        case 1: format(output, outputSize, "COURIER");
        case 2: format(output, outputSize, "TAXI DRIVER");
        case 3: format(output, outputSize, "TRUCKER");
        case 4: format(output, outputSize, "BUS DRIVER");
        case 5: format(output, outputSize, "FARMER");
        default: format(output, outputSize, "NO JOB");
    }
    return 1;
}

stock BR_UIBox(playerid, E_BR_UI_TD:index, Float:x, Float:y, Float:w, Float:h, color)
{
    gBRUI[playerid][index] = CreatePlayerTextDraw(playerid, x, y, " ");
    PlayerTextDrawFont(playerid, gBRUI[playerid][index], 1);
    PlayerTextDrawLetterSize(playerid, gBRUI[playerid][index], 0.0, 1.0);
    PlayerTextDrawTextSize(playerid, gBRUI[playerid][index], x + w, y + h);
    PlayerTextDrawUseBox(playerid, gBRUI[playerid][index], 1);
    PlayerTextDrawBoxColor(playerid, gBRUI[playerid][index], color);
    PlayerTextDrawSetOutline(playerid, gBRUI[playerid][index], 0);
    PlayerTextDrawSetShadow(playerid, gBRUI[playerid][index], 0);
    PlayerTextDrawSetProportional(playerid, gBRUI[playerid][index], 1);
    return 1;
}

stock BR_UILabel(playerid, E_BR_UI_TD:index, Float:x, Float:y, const text[], font, Float:sizeX, Float:sizeY, color)
{
    gBRUI[playerid][index] = CreatePlayerTextDraw(playerid, x, y, text);
    PlayerTextDrawFont(playerid, gBRUI[playerid][index], font);
    PlayerTextDrawLetterSize(playerid, gBRUI[playerid][index], sizeX, sizeY);
    PlayerTextDrawColor(playerid, gBRUI[playerid][index], color);
    PlayerTextDrawSetOutline(playerid, gBRUI[playerid][index], 0);
    PlayerTextDrawSetShadow(playerid, gBRUI[playerid][index], 1);
    PlayerTextDrawSetProportional(playerid, gBRUI[playerid][index], 1);
    return 1;
}

stock BR_UIButton(playerid, E_BR_UI_TD:index, Float:x, Float:y, const text[], Float:right, Float:bottom, color, boxColor)
{
    gBRUI[playerid][index] = CreatePlayerTextDraw(playerid, x, y, text);
    PlayerTextDrawFont(playerid, gBRUI[playerid][index], 1);
    PlayerTextDrawLetterSize(playerid, gBRUI[playerid][index], 0.18, 0.95);
    PlayerTextDrawTextSize(playerid, gBRUI[playerid][index], right, bottom);
    PlayerTextDrawColor(playerid, gBRUI[playerid][index], color);
    PlayerTextDrawUseBox(playerid, gBRUI[playerid][index], 1);
    PlayerTextDrawBoxColor(playerid, gBRUI[playerid][index], boxColor);
    PlayerTextDrawSetOutline(playerid, gBRUI[playerid][index], 0);
    PlayerTextDrawSetShadow(playerid, gBRUI[playerid][index], 1);
    PlayerTextDrawSetProportional(playerid, gBRUI[playerid][index], 1);
    PlayerTextDrawSetSelectable(playerid, gBRUI[playerid][index], 1);
    return 1;
}

stock BR_UIShowRange(playerid, E_BR_UI_TD:first, E_BR_UI_TD:last)
{
    for (new E_BR_UI_TD:index = first; index <= last; index++)
        PlayerTextDrawShow(playerid, gBRUI[playerid][index]);
    return 1;
}

stock BR_UIHideRange(playerid, E_BR_UI_TD:first, E_BR_UI_TD:last)
{
    for (new E_BR_UI_TD:index = first; index <= last; index++)
        PlayerTextDrawHide(playerid, gBRUI[playerid][index]);
    return 1;
}

stock BR_UIHidePanel(playerid)
{
    if (!gBRUIReady[playerid]) return 0;
    switch (gBRUIScreen[playerid])
    {
        case BR_SCREEN_PHONE: BR_UIHideRange(playerid, BRUI_PHONE_BG, BRUI_PHONE_FOOTER);
        case BR_SCREEN_BANK: BR_UIHideRange(playerid, BRUI_BANK_BG, BRUI_BANK_FOOTER);
        case BR_SCREEN_ID: BR_UIHideRange(playerid, BRUI_ID_BG, BRUI_ID_CLOSE);
        case BR_SCREEN_VEHICLE: BR_UIHideRange(playerid, BRUI_CAR_BG, BRUI_CAR_FOOTER);
        case BR_SCREEN_JOBS: BR_UIHideRange(playerid, BRUI_JOB_BG, BRUI_JOB_FOOTER);
        case BR_SCREEN_FACTION: BR_UIHideRange(playerid, BRUI_FACTION_BG, BRUI_FACTION_FOOTER);
        case BR_SCREEN_ADMIN: BR_UIHideRange(playerid, BRUI_ADMIN_BG, BRUI_ADMIN_FOOTER);
        case BR_SCREEN_PROPERTY: BR_UIHideRange(playerid, BRUI_PROPERTY_BG, BRUI_PROPERTY_FOOTER);
    }
    if (gBRUIScreen[playerid] != BR_SCREEN_NONE)
        CancelSelectTextDraw(playerid);
    gBRUIScreen[playerid] = BR_SCREEN_NONE;
    return 1;
}

stock BR_UIShowPanel(playerid, screenid, first, last)
{
    if (!IsValidLoggedPlayer(playerid) || !gBRUIReady[playerid]) return 0;
    BR_UIHidePanel(playerid);
    gBRUIScreen[playerid] = screenid;
    BR_UIShowRange(playerid, first, last);
    SelectTextDraw(playerid, BR_UI_COLOR_ACCENT);
    return 1;
}

stock BR_UICreatePlayer(playerid)
{
    if (gBRUIReady[playerid]) return 1;

    // Persistent HUD: compact, non-obstructive information strip.
    BR_UIBox(playerid, BRUI_HUD_BG, 8.0, 8.0, 244.0, 75.0, BR_UI_COLOR_BG);
    BR_UIBox(playerid, BRUI_HUD_ACCENT, 8.0, 8.0, 3.0, 75.0, BR_UI_COLOR_ACCENT);
    BR_UILabel(playerid, BRUI_HUD_BRAND, 19.0, 12.0, "B/R  BLINK RUSSIA", 2, 0.20, 1.00, BR_UI_COLOR_TEXT);
    BR_UILabel(playerid, BRUI_HUD_NAME, 19.0, 30.0, "PLAYER", 1, 0.16, 0.78, BR_UI_COLOR_MUTED);
    BR_UILabel(playerid, BRUI_HUD_CASH, 19.0, 45.0, "$0 CASH", 1, 0.17, 0.82, BR_UI_COLOR_GREEN);
    BR_UILabel(playerid, BRUI_HUD_BANK, 124.0, 45.0, "$0 BANK", 1, 0.17, 0.82, BR_UI_COLOR_TEXT);
    BR_UILabel(playerid, BRUI_HUD_LEVEL, 19.0, 62.0, "LEVEL 1  /  0 XP", 1, 0.14, 0.72, BR_UI_COLOR_GOLD);
    BR_UILabel(playerid, BRUI_HUD_FACTION, 124.0, 62.0, "NO FACTION", 1, 0.14, 0.72, BR_UI_COLOR_MUTED);
    BR_UILabel(playerid, BRUI_HUD_JOB, 19.0, 78.0, "NO JOB", 1, 0.14, 0.72, BR_UI_COLOR_MUTED);
    BR_UILabel(playerid, BRUI_HUD_NEEDS, 124.0, 78.0, "H 100  /  T 100", 1, 0.14, 0.72, BR_UI_COLOR_TEXT);
    BR_UILabel(playerid, BRUI_HUD_CLOCK, 520.0, 10.0, "00:00", 2, 0.24, 1.10, BR_UI_COLOR_TEXT);
    BR_UILabel(playerid, BRUI_HUD_SERVER, 500.0, 28.0, "BLINK RUSSIA", 1, 0.13, 0.65, BR_UI_COLOR_MUTED);

    // Smartphone main screen.
    BR_UIBox(playerid, BRUI_PHONE_BG, 166.0, 52.0, 308.0, 344.0, BR_UI_COLOR_BG);
    BR_UIBox(playerid, BRUI_PHONE_TOP, 166.0, 52.0, 308.0, 4.0, BR_UI_COLOR_ACCENT);
    BR_UILabel(playerid, BRUI_PHONE_BRAND, 185.0, 68.0, "BLINK MOBILE", 2, 0.28, 1.25, BR_UI_COLOR_TEXT);
    BR_UILabel(playerid, BRUI_PHONE_CLOCK, 407.0, 71.0, "00:00", 1, 0.17, 0.80, BR_UI_COLOR_MUTED);
    BR_UIButton(playerid, BRUI_PHONE_BANK, 186.0, 110.0, "BANK  /  ACCOUNT", 324.0, 143.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_PHONE_INVENTORY, 338.0, 110.0, "INVENTORY", 456.0, 143.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_PHONE_ID, 186.0, 157.0, "IDENTITY", 324.0, 190.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_PHONE_JOBS, 338.0, 157.0, "WORK / JOBS", 456.0, 190.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_PHONE_FACTION, 186.0, 204.0, "FACTION", 324.0, 237.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_PHONE_VEHICLE, 338.0, 204.0, "MY VEHICLE", 456.0, 237.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_PHONE_PROPERTY, 186.0, 251.0, "PROPERTY", 324.0, 284.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_PHONE_ADMIN, 338.0, 251.0, "ADMIN TOOLS", 456.0, 284.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_PHONE_CLOSE, 186.0, 311.0, "CLOSE PHONE", 456.0, 342.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL);
    BR_UILabel(playerid, BRUI_PHONE_FOOTER, 186.0, 365.0, "PERSONAL SERVICES  /  BLINK NETWORK", 1, 0.12, 0.60, BR_UI_COLOR_MUTED);

    // Bank terminal.
    BR_UIBox(playerid, BRUI_BANK_BG, 120.0, 68.0, 400.0, 312.0, BR_UI_COLOR_BG);
    BR_UIBox(playerid, BRUI_BANK_TOP, 120.0, 68.0, 400.0, 4.0, BR_UI_COLOR_ACCENT);
    BR_UILabel(playerid, BRUI_BANK_TITLE, 145.0, 86.0, "BLINK BANK", 2, 0.30, 1.30, BR_UI_COLOR_TEXT);
    BR_UILabel(playerid, BRUI_BANK_SUBTITLE, 145.0, 111.0, "PERSONAL ACCOUNT  /  OPERATIONS", 1, 0.14, 0.70, BR_UI_COLOR_MUTED);
    BR_UILabel(playerid, BRUI_BANK_BALANCE_LABEL, 145.0, 151.0, "AVAILABLE BALANCE", 1, 0.14, 0.72, BR_UI_COLOR_MUTED);
    BR_UILabel(playerid, BRUI_BANK_BALANCE, 145.0, 173.0, "$0", 2, 0.36, 1.45, BR_UI_COLOR_GREEN);
    BR_UILabel(playerid, BRUI_BANK_CASH_LABEL, 145.0, 211.0, "CASH ON HAND", 1, 0.14, 0.72, BR_UI_COLOR_MUTED);
    BR_UILabel(playerid, BRUI_BANK_CASH, 145.0, 231.0, "$0", 2, 0.24, 1.05, BR_UI_COLOR_TEXT);
    BR_UIButton(playerid, BRUI_BANK_DEPOSIT, 145.0, 278.0, "DEPOSIT", 253.0, 309.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_BANK_WITHDRAW, 264.0, 278.0, "WITHDRAW", 372.0, 309.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_BANK_TRANSFER, 383.0, 278.0, "TRANSFER", 495.0, 309.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_BANK_HISTORY, 145.0, 320.0, "ACCOUNT DETAILS", 495.0, 348.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL);
    BR_UIButton(playerid, BRUI_BANK_CLOSE, 474.0, 84.0, "X", 500.0, 109.0, BR_UI_COLOR_TEXT, 0x55303AFF);
    BR_UILabel(playerid, BRUI_BANK_FOOTER, 145.0, 357.0, "OPERATIONS ARE RECORDED IN YOUR ACCOUNT", 1, 0.11, 0.58, BR_UI_COLOR_MUTED);

    // Digital identity card.
    BR_UIBox(playerid, BRUI_ID_BG, 142.0, 84.0, 356.0, 268.0, BR_UI_COLOR_BG);
    BR_UIBox(playerid, BRUI_ID_TOP, 142.0, 84.0, 356.0, 4.0, BR_UI_COLOR_ACCENT);
    BR_UILabel(playerid, BRUI_ID_TITLE, 164.0, 103.0, "CITIZEN IDENTITY", 2, 0.28, 1.15, BR_UI_COLOR_TEXT);
    BR_UILabel(playerid, BRUI_ID_NAME, 164.0, 151.0, "NAME: --", 1, 0.18, 0.88, BR_UI_COLOR_TEXT);
    BR_UILabel(playerid, BRUI_ID_NUMBER, 164.0, 180.0, "PERSONAL ID: --", 1, 0.16, 0.80, BR_UI_COLOR_MUTED);
    BR_UILabel(playerid, BRUI_ID_LEVEL, 164.0, 207.0, "LEVEL: 1", 1, 0.16, 0.80, BR_UI_COLOR_TEXT);
    BR_UILabel(playerid, BRUI_ID_FACTION, 164.0, 234.0, "FACTION: NONE", 1, 0.16, 0.80, BR_UI_COLOR_TEXT);
    BR_UILabel(playerid, BRUI_ID_JOB, 164.0, 261.0, "OCCUPATION: NONE", 1, 0.16, 0.80, BR_UI_COLOR_TEXT);
    BR_UILabel(playerid, BRUI_ID_LICENSES, 164.0, 288.0, "LICENSES: NONE", 1, 0.15, 0.76, BR_UI_COLOR_MUTED);
    BR_UILabel(playerid, BRUI_ID_ISSUED, 164.0, 316.0, "BLINK RUSSIA  /  CIVIL REGISTRY", 1, 0.12, 0.60, BR_UI_COLOR_MUTED);
    BR_UIButton(playerid, BRUI_ID_CLOSE, 435.0, 102.0, "CLOSE", 478.0, 128.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL);

    // Vehicle control panel. All actions are verified again by the server.
    BR_UIBox(playerid, BRUI_CAR_BG, 84.0, 50.0, 472.0, 348.0, BR_UI_COLOR_BG);
    BR_UIBox(playerid, BRUI_CAR_TOP, 84.0, 50.0, 472.0, 4.0, BR_UI_COLOR_ACCENT);
    BR_UILabel(playerid, BRUI_CAR_TITLE, 108.0, 68.0, "VEHICLE CONTROL CENTER", 2, 0.25, 1.10, BR_UI_COLOR_TEXT);
    BR_UILabel(playerid, BRUI_CAR_MODEL, 108.0, 96.0, "VEHICLE: --", 1, 0.16, 0.75, BR_UI_COLOR_MUTED);
    BR_UILabel(playerid, BRUI_CAR_SPEED, 108.0, 126.0, "SPEED: 0 KM/H", 2, 0.30, 1.20, BR_UI_COLOR_TEXT);
    BR_UILabel(playerid, BRUI_CAR_FUEL, 280.0, 126.0, "FUEL: --", 1, 0.18, 0.90, BR_UI_COLOR_GOLD);
    BR_UIButton(playerid, BRUI_CAR_ENGINE, 108.0, 174.0, "ENGINE", 212.0, 207.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_CAR_LIGHTS, 225.0, 174.0, "LIGHTS", 329.0, 207.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_CAR_LOCK, 342.0, 174.0, "LOCKS", 446.0, 207.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_CAR_LEFT, 108.0, 220.0, "LEFT SIGNAL", 212.0, 253.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_CAR_RIGHT, 225.0, 220.0, "RIGHT SIGNAL", 329.0, 253.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_CAR_HAZARD, 342.0, 220.0, "HAZARD", 446.0, 253.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_CAR_SIGNAL_OFF, 108.0, 266.0, "SIGNALS OFF", 212.0, 299.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL);
    BR_UIButton(playerid, BRUI_CAR_RADIO, 225.0, 266.0, "RADIO", 329.0, 299.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL);
    BR_UIButton(playerid, BRUI_CAR_NITRO, 342.0, 266.0, "NITRO", 446.0, 299.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL);
    BR_UIButton(playerid, BRUI_CAR_CLOSE, 468.0, 66.0, "X", 530.0, 92.0, BR_UI_COLOR_TEXT, 0x55303AFF);
    BR_UILabel(playerid, BRUI_CAR_FOOTER, 108.0, 342.0, "DRIVER ONLY  /  ALL ACTIONS ARE SERVER VALIDATED", 1, 0.12, 0.60, BR_UI_COLOR_MUTED);
    BR_UILabel(playerid, BRUI_CAR_ENGINE_STATUS, 108.0, 310.0, "ENGINE STATUS: SERVER CONTROLLED", 1, 0.13, 0.64, BR_UI_COLOR_MUTED);

    // Job center.
    BR_UIBox(playerid, BRUI_JOB_BG, 112.0, 66.0, 416.0, 316.0, BR_UI_COLOR_BG);
    BR_UIBox(playerid, BRUI_JOB_TOP, 112.0, 66.0, 416.0, 4.0, BR_UI_COLOR_ACCENT);
    BR_UILabel(playerid, BRUI_JOB_TITLE, 136.0, 84.0, "EMPLOYMENT CENTER", 2, 0.27, 1.15, BR_UI_COLOR_TEXT);
    BR_UILabel(playerid, BRUI_JOB_STATUS, 136.0, 113.0, "SELECT A PROFESSION TO VIEW DETAILS", 1, 0.14, 0.70, BR_UI_COLOR_MUTED);
    BR_UIButton(playerid, BRUI_JOB_COURIER, 136.0, 151.0, "COURIER", 320.0, 182.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_JOB_TAXI, 336.0, 151.0, "TAXI DRIVER", 504.0, 182.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_JOB_TRUCKER, 136.0, 195.0, "TRUCKER", 320.0, 226.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_JOB_BUS, 336.0, 195.0, "BUS DRIVER", 504.0, 226.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_JOB_FARMER, 136.0, 239.0, "FARMER", 320.0, 270.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_JOB_START, 136.0, 291.0, "START ROUTE", 320.0, 322.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_ACCENT);
    BR_UIButton(playerid, BRUI_JOB_STOP, 336.0, 291.0, "STOP ROUTE", 504.0, 322.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL);
    BR_UIButton(playerid, BRUI_JOB_CLOSE, 473.0, 82.0, "X", 508.0, 108.0, BR_UI_COLOR_TEXT, 0x55303AFF);
    BR_UILabel(playerid, BRUI_JOB_FOOTER, 136.0, 352.0, "ROUTE COORDINATES ARE CONFIGURED FOR YOUR CRMP MAP", 1, 0.11, 0.58, BR_UI_COLOR_MUTED);

    // Faction terminal.
    BR_UIBox(playerid, BRUI_FACTION_BG, 120.0, 74.0, 400.0, 292.0, BR_UI_COLOR_BG);
    BR_UIBox(playerid, BRUI_FACTION_TOP, 120.0, 74.0, 400.0, 4.0, BR_UI_COLOR_ACCENT);
    BR_UILabel(playerid, BRUI_FACTION_TITLE, 144.0, 92.0, "ORGANIZATION", 2, 0.27, 1.15, BR_UI_COLOR_TEXT);
    BR_UILabel(playerid, BRUI_FACTION_NAME, 144.0, 137.0, "FACTION: NONE", 1, 0.17, 0.85, BR_UI_COLOR_TEXT);
    BR_UILabel(playerid, BRUI_FACTION_RANK, 144.0, 164.0, "RANK: NONE", 1, 0.15, 0.74, BR_UI_COLOR_MUTED);
    BR_UILabel(playerid, BRUI_FACTION_DUTY, 144.0, 193.0, "STATUS: OFF DUTY", 1, 0.15, 0.74, BR_UI_COLOR_GOLD);
    BR_UIButton(playerid, BRUI_FACTION_CHAT, 144.0, 230.0, "FACTION CHAT", 264.0, 261.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_FACTION_INVITE, 276.0, 230.0, "INVITE PLAYER", 396.0, 261.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_FACTION_MEMBERS, 144.0, 271.0, "MEMBERS", 264.0, 302.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL);
    BR_UIButton(playerid, BRUI_FACTION_LEAVE, 276.0, 271.0, "LEAVE", 396.0, 302.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL);
    BR_UIButton(playerid, BRUI_FACTION_DUTY_BUTTON, 408.0, 230.0, "DUTY", 492.0, 261.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_ACCENT);
    BR_UIButton(playerid, BRUI_FACTION_CLOSE, 464.0, 92.0, "X", 500.0, 117.0, BR_UI_COLOR_TEXT, 0x55303AFF);
    BR_UILabel(playerid, BRUI_FACTION_FOOTER, 144.0, 334.0, "ORGANIZATION ACCESS IS SERVER CONTROLLED", 1, 0.11, 0.58, BR_UI_COLOR_MUTED);

    // Administrator control desk.
    BR_UIBox(playerid, BRUI_ADMIN_BG, 100.0, 58.0, 440.0, 330.0, BR_UI_COLOR_BG);
    BR_UIBox(playerid, BRUI_ADMIN_TOP, 100.0, 58.0, 440.0, 4.0, BR_UI_COLOR_ACCENT);
    BR_UILabel(playerid, BRUI_ADMIN_TITLE, 124.0, 76.0, "ADMIN CONTROL DESK", 2, 0.27, 1.15, BR_UI_COLOR_TEXT);
    BR_UIButton(playerid, BRUI_ADMIN_REPORTS, 124.0, 132.0, "REPORT QUEUE", 316.0, 164.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_ADMIN_GOTO, 332.0, 132.0, "GOTO PLAYER", 516.0, 164.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_ADMIN_GETHERE, 124.0, 180.0, "GET PLAYER", 316.0, 212.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_ADMIN_KICK, 332.0, 180.0, "KICK PLAYER", 516.0, 212.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_ADMIN_MUTE, 124.0, 228.0, "MUTE PLAYER", 316.0, 260.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_ADMIN_BAN, 332.0, 228.0, "BAN PLAYER", 516.0, 260.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_ADMIN_VEHICLE, 124.0, 276.0, "CREATE VEHICLE", 516.0, 308.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL);
    BR_UIButton(playerid, BRUI_ADMIN_CLOSE, 484.0, 75.0, "X", 520.0, 102.0, BR_UI_COLOR_TEXT, 0x55303AFF);
    BR_UILabel(playerid, BRUI_ADMIN_FOOTER, 124.0, 346.0, "ALL ADMIN ACTIONS ARE WRITTEN TO SERVER LOGS", 1, 0.11, 0.58, BR_UI_COLOR_MUTED);

    // House/business interaction.
    BR_UIBox(playerid, BRUI_PROPERTY_BG, 120.0, 76.0, 400.0, 290.0, BR_UI_COLOR_BG);
    BR_UIBox(playerid, BRUI_PROPERTY_TOP, 120.0, 76.0, 400.0, 4.0, BR_UI_COLOR_ACCENT);
    BR_UILabel(playerid, BRUI_PROPERTY_TITLE, 144.0, 94.0, "PROPERTY MANAGEMENT", 2, 0.25, 1.10, BR_UI_COLOR_TEXT);
    BR_UILabel(playerid, BRUI_PROPERTY_NAME, 144.0, 143.0, "PROPERTY: --", 1, 0.16, 0.80, BR_UI_COLOR_TEXT);
    BR_UILabel(playerid, BRUI_PROPERTY_OWNER, 144.0, 173.0, "OWNER: --", 1, 0.15, 0.75, BR_UI_COLOR_MUTED);
    BR_UILabel(playerid, BRUI_PROPERTY_PRICE, 144.0, 202.0, "PRICE: --", 1, 0.15, 0.75, BR_UI_COLOR_GOLD);
    BR_UIButton(playerid, BRUI_PROPERTY_BUY, 144.0, 245.0, "BUY", 250.0, 278.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_ACCENT);
    BR_UIButton(playerid, BRUI_PROPERTY_ENTER, 264.0, 245.0, "ENTER", 370.0, 278.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_PROPERTY_LOCK, 384.0, 245.0, "LOCK", 490.0, 278.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_PROPERTY_COLLECT, 144.0, 289.0, "COLLECT", 250.0, 322.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_UIButton(playerid, BRUI_PROPERTY_CLOSE, 464.0, 94.0, "X", 500.0, 120.0, BR_UI_COLOR_TEXT, 0x55303AFF);
    BR_UILabel(playerid, BRUI_PROPERTY_FOOTER, 144.0, 339.0, "PROPERTY ACTIONS REQUIRE PROXIMITY AND OWNERSHIP", 1, 0.10, 0.54, BR_UI_COLOR_MUTED);

    // Notification toast sits above all other screens.
    BR_UIBox(playerid, BRUI_TOAST_BG, 340.0, 48.0, 285.0, 42.0, BR_UI_COLOR_BG);
    BR_UILabel(playerid, BRUI_TOAST_TEXT, 352.0, 61.0, "", 1, 0.16, 0.78, BR_UI_COLOR_TEXT);

    gBRUIReady[playerid] = true;
    gBRUIScreen[playerid] = BR_SCREEN_NONE;
    gBRHUDVisible[playerid] = false;
    return 1;
}

stock BR_UIShowHUD(playerid)
{
    if (!gBRUIReady[playerid]) BR_UICreatePlayer(playerid);
    if (gBRHUDVisible[playerid]) return 1;
    BR_UIShowRange(playerid, BRUI_HUD_BG, BRUI_HUD_SERVER);
    gBRHUDVisible[playerid] = true;
    return 1;
}

stock BR_UIHideHUD(playerid)
{
    if (!gBRUIReady[playerid] || !gBRHUDVisible[playerid]) return 0;
    BR_UIHideRange(playerid, BRUI_HUD_BG, BRUI_HUD_SERVER);
    gBRHUDVisible[playerid] = false;
    return 1;
}

stock BR_UIRefreshHUD(playerid)
{
    if (!IsValidLoggedPlayer(playerid) || !gBRUIReady[playerid]) return 0;
    new name[MAX_PLAYER_NAME], text[96], hours, minutes, seconds, factionName[32], jobName[32];
    GetPlayerName(playerid, name, sizeof(name));
    format(text, sizeof(text), "%s  /  ID %d", name, playerid);
    PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_HUD_NAME], text);
    format(text, sizeof(text), "$%d CASH", GetPlayerMoney(playerid));
    PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_HUD_CASH], text);
    format(text, sizeof(text), "$%d BANK", gBank[playerid]);
    PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_HUD_BANK], text);
    format(text, sizeof(text), "LEVEL %d  /  %d XP", gLevel[playerid], gExperience[playerid]);
    PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_HUD_LEVEL], text);
    BR_GetFactionName(gFaction[playerid], factionName, sizeof(factionName));
    format(text, sizeof(text), "%s", factionName);
    PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_HUD_FACTION], text);
    BR_GetJobName(gJob[playerid], jobName, sizeof(jobName));
    format(text, sizeof(text), "%s", jobName);
    PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_HUD_JOB], text);
    format(text, sizeof(text), "H %d  /  T %d", gHunger[playerid], gThirst[playerid]);
    PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_HUD_NEEDS], text);
    gettime(hours, minutes, seconds);
    format(text, sizeof(text), "%02d:%02d", hours, minutes);
    PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_HUD_CLOCK], text);
    return 1;
}

stock BR_UIRefreshBank(playerid)
{
    if (!gBRUIReady[playerid]) return 0;
    new text[64];
    format(text, sizeof(text), "$%d", gBank[playerid]);
    PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_BANK_BALANCE], text);
    format(text, sizeof(text), "$%d", GetPlayerMoney(playerid));
    PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_BANK_CASH], text);
    return 1;
}

stock BR_UIRefreshIdentity(playerid)
{
    if (!gBRUIReady[playerid]) return 0;
    new name[MAX_PLAYER_NAME], text[96], factionName[32], jobName[32];
    GetPlayerName(playerid, name, sizeof(name));
    format(text, sizeof(text), "NAME: %s", name);
    PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_ID_NAME], text);
    format(text, sizeof(text), "PERSONAL ID: %d", gAccountID[playerid]);
    PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_ID_NUMBER], text);
    format(text, sizeof(text), "LEVEL: %d  /  EXPERIENCE: %d", gLevel[playerid], gExperience[playerid]);
    PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_ID_LEVEL], text);
    BR_GetFactionName(gFaction[playerid], factionName, sizeof(factionName));
    format(text, sizeof(text), "FACTION: %s  /  RANK %d", factionName, gFactionRank[playerid]);
    PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_ID_FACTION], text);
    BR_GetJobName(gJob[playerid], jobName, sizeof(jobName));
    format(text, sizeof(text), "OCCUPATION: %s", jobName);
    PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_ID_JOB], text);
    format(text, sizeof(text), "LICENSES: CAR %s  /  WEAPON %s", gCarLicense[playerid] ? "YES" : "NO", gWeaponLicense[playerid] ? "YES" : "NO");
    PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_ID_LICENSES], text);
    return 1;
}

stock BR_UIRefreshVehicle(playerid)
{
    if (!gBRUIReady[playerid] || !IsPlayerInAnyVehicle(playerid)) return 0;
    new vehicleid = GetPlayerVehicleID(playerid), model = GetVehicleModel(vehicleid), text[96];
    new Float:health, Float:velocityX, Float:velocityY, Float:velocityZ;
    GetVehicleHealth(vehicleid, health);
    GetVehicleVelocity(vehicleid, velocityX, velocityY, velocityZ);
    new speed = floatround(floatsqroot(velocityX * velocityX + velocityY * velocityY + velocityZ * velocityZ) * 181.5);
    format(text, sizeof(text), "MODEL %d  /  HEALTH %.0f%%", model, health / 10.0);
    PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_CAR_MODEL], text);
    format(text, sizeof(text), "SPEED: %d KM/H", speed);
    PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_CAR_SPEED], text);
    format(text, sizeof(text), "FUEL: %.0f%%", gVehicleFuel[vehicleid]);
    PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_CAR_FUEL], text);
    return 1;
}

stock BR_UINotify(playerid, const message[], color = BR_UI_COLOR_TEXT)
{
    if (!IsPlayerConnected(playerid)) return 0;
    if (!gBRUIReady[playerid]) BR_UICreatePlayer(playerid);
    format(gBRNotifyText[playerid], 144, "%s", message);
    gBRNotifyColor[playerid] = color;
    PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_TOAST_TEXT], gBRNotifyText[playerid]);
    PlayerTextDrawColor(playerid, gBRUI[playerid][BRUI_TOAST_TEXT], color);
    PlayerTextDrawShow(playerid, gBRUI[playerid][BRUI_TOAST_BG]);
    PlayerTextDrawShow(playerid, gBRUI[playerid][BRUI_TOAST_TEXT]);
    if (gBRNotifyTimer[playerid]) KillTimer(gBRNotifyTimer[playerid]);
    gBRNotifyTimer[playerid] = SetTimerEx("BR_UINotifyHide", BR_UI_NOTIFY_TIME, false, "i", playerid);
    return 1;
}

public BR_UINotifyHide(playerid)
{
    gBRNotifyTimer[playerid] = 0;
    if (IsPlayerConnected(playerid) && gBRUIReady[playerid])
    {
        PlayerTextDrawHide(playerid, gBRUI[playerid][BRUI_TOAST_BG]);
        PlayerTextDrawHide(playerid, gBRUI[playerid][BRUI_TOAST_TEXT]);
    }
    return 1;
}

stock BR_UIOpenPhone(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new hours, minutes, seconds, text[32];
    gettime(hours, minutes, seconds);
    format(text, sizeof(text), "%02d:%02d", hours, minutes);
    PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_PHONE_CLOCK], text);
    return BR_UIShowPanel(playerid, BR_SCREEN_PHONE, BRUI_PHONE_BG, BRUI_PHONE_FOOTER);
}

stock BR_UIOpenBank(playerid)
{
    BR_UIRefreshBank(playerid);
    return BR_UIShowPanel(playerid, BR_SCREEN_BANK, BRUI_BANK_BG, BRUI_BANK_FOOTER);
}

stock BR_UIOpenIdentity(playerid)
{
    BR_UIRefreshIdentity(playerid);
    return BR_UIShowPanel(playerid, BR_SCREEN_ID, BRUI_ID_BG, BRUI_ID_CLOSE);
}

stock BR_UIOpenVehicle(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
        return SendClientMessage(playerid, COLOR_RED, "Only the driver can open the vehicle control center."), 0;
    BR_UIRefreshVehicle(playerid);
    return BR_UIShowPanel(playerid, BR_SCREEN_VEHICLE, BRUI_CAR_BG, BRUI_CAR_FOOTER);
}

stock BR_UIOpenJobs(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new text[96], jobName[32];
    BR_GetJobName(gJob[playerid], jobName, sizeof(jobName));
    format(text, sizeof(text), "CURRENT PROFESSION: %s", jobName);
    PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_JOB_STATUS], text);
    return BR_UIShowPanel(playerid, BR_SCREEN_JOBS, BRUI_JOB_BG, BRUI_JOB_FOOTER);
}

stock BR_UIOpenFaction(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new name[32], text[96];
    BR_GetFactionName(gFaction[playerid], name, sizeof(name));
    format(text, sizeof(text), "FACTION: %s", name);
    PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_FACTION_NAME], text);
    format(text, sizeof(text), "RANK: %d", gFactionRank[playerid]);
    PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_FACTION_RANK], text);
    PlayerTextDrawSetString(playerid, gBRUI[playerid][BRUI_FACTION_DUTY], "STATUS: DUTY IS SERVER CONTROLLED");
    return BR_UIShowPanel(playerid, BR_SCREEN_FACTION, BRUI_FACTION_BG, BRUI_FACTION_FOOTER);
}

stock BR_UIOpenAdmin(playerid)
{
    if (!IsValidLoggedPlayer(playerid) || gAdmin[playerid] < 1)
        return SendClientMessage(playerid, COLOR_RED, "Administrator access required."), 0;
    return BR_UIShowPanel(playerid, BR_SCREEN_ADMIN, BRUI_ADMIN_BG, BRUI_ADMIN_FOOTER);
}

stock BR_UIOpenProperty(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    return BR_UIShowPanel(playerid, BR_SCREEN_PROPERTY, BRUI_PROPERTY_BG, BRUI_PROPERTY_FOOTER);
}

stock BR_UIOnConnect(playerid)
{
    gBRUIReady[playerid] = false;
    gBRHUDVisible[playerid] = false;
    gBRUIScreen[playerid] = BR_SCREEN_NONE;
    gBRNotifyTimer[playerid] = 0;
    gBRLastHudUpdate[playerid] = 0;
    gBRNotifyText[playerid][0] = EOS;
    return 1;
}

stock BR_UIOnLoggedIn(playerid)
{
    BR_UICreatePlayer(playerid);
    BR_UIShowHUD(playerid);
    BR_UIRefreshHUD(playerid);
    BR_UINotify(playerid, "Добро пожаловать в Blink Russia", BR_UI_COLOR_GREEN);
    return 1;
}

stock BR_UIDestroyPlayer(playerid)
{
    if (gBRNotifyTimer[playerid]) KillTimer(gBRNotifyTimer[playerid]);
    gBRNotifyTimer[playerid] = 0;
    if (!gBRUIReady[playerid]) return 1;
    if (gBRUIScreen[playerid] != BR_SCREEN_NONE) CancelSelectTextDraw(playerid);
    for (new i = 0; i < BRUI_TD_COUNT; i++)
        PlayerTextDrawDestroy(playerid, gBRUI[playerid][i]);
    gBRUIReady[playerid] = false;
    gBRHUDVisible[playerid] = false;
    gBRUIScreen[playerid] = BR_SCREEN_NONE;
    return 1;
}

public BR_OnUISecond()
{
    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
    {
        if (!IsValidLoggedPlayer(playerid) || !gBRUIReady[playerid]) continue;
        BR_UIRefreshHUD(playerid);
        if (gBRUIScreen[playerid] == BR_SCREEN_VEHICLE)
            BR_UIRefreshVehicle(playerid);
    }
    return 1;
}

stock BR_UIOnClick(playerid, PlayerText:clicked)
{
    if (!gBRUIReady[playerid] || gBRUIScreen[playerid] == BR_SCREEN_NONE) return 0;

    if (gBRUIScreen[playerid] == BR_SCREEN_PHONE)
    {
        if (clicked == gBRUI[playerid][BRUI_PHONE_BANK]) return BR_UIOpenBank(playerid);
        if (clicked == gBRUI[playerid][BRUI_PHONE_INVENTORY]) { BR_UIHidePanel(playerid); return ShowInventory(playerid); }
        if (clicked == gBRUI[playerid][BRUI_PHONE_ID]) return BR_UIOpenIdentity(playerid);
        if (clicked == gBRUI[playerid][BRUI_PHONE_JOBS]) return BR_UIOpenJobs(playerid);
        if (clicked == gBRUI[playerid][BRUI_PHONE_FACTION]) return BR_UIOpenFaction(playerid);
        if (clicked == gBRUI[playerid][BRUI_PHONE_VEHICLE]) return BR_UIOpenVehicle(playerid);
        if (clicked == gBRUI[playerid][BRUI_PHONE_PROPERTY]) return BR_UIOpenProperty(playerid);
        if (clicked == gBRUI[playerid][BRUI_PHONE_ADMIN]) return BR_UIOpenAdmin(playerid);
        if (clicked == gBRUI[playerid][BRUI_PHONE_CLOSE]) return BR_UIHidePanel(playerid);
        return 0;
    }
    if (gBRUIScreen[playerid] == BR_SCREEN_BANK)
    {
        if (clicked == gBRUI[playerid][BRUI_BANK_DEPOSIT]) return BR_BankRequest(playerid, 1);
        if (clicked == gBRUI[playerid][BRUI_BANK_WITHDRAW]) return BR_BankRequest(playerid, 2);
        if (clicked == gBRUI[playerid][BRUI_BANK_TRANSFER]) return BR_BankRequest(playerid, 3);
        if (clicked == gBRUI[playerid][BRUI_BANK_HISTORY])
            return BR_UINotify(playerid, "История операций доступна в банковском журнале.", BR_UI_COLOR_GOLD);
        if (clicked == gBRUI[playerid][BRUI_BANK_CLOSE]) return BR_UIHidePanel(playerid);
        return 0;
    }
    if (gBRUIScreen[playerid] == BR_SCREEN_ID)
    {
        if (clicked == gBRUI[playerid][BRUI_ID_CLOSE]) return BR_UIHidePanel(playerid);
        return 0;
    }
    if (gBRUIScreen[playerid] == BR_SCREEN_VEHICLE)
    {
        if (clicked == gBRUI[playerid][BRUI_CAR_CLOSE]) return BR_UIHidePanel(playerid);
        if (clicked == gBRUI[playerid][BRUI_CAR_ENGINE]) return BR_VehicleAction(playerid, 1);
        if (clicked == gBRUI[playerid][BRUI_CAR_LIGHTS]) return BR_VehicleAction(playerid, 2);
        if (clicked == gBRUI[playerid][BRUI_CAR_LOCK]) return BR_VehicleAction(playerid, 3);
        if (clicked == gBRUI[playerid][BRUI_CAR_LEFT]) return BR_VehicleAction(playerid, 4);
        if (clicked == gBRUI[playerid][BRUI_CAR_RIGHT]) return BR_VehicleAction(playerid, 5);
        if (clicked == gBRUI[playerid][BRUI_CAR_HAZARD]) return BR_VehicleAction(playerid, 6);
        if (clicked == gBRUI[playerid][BRUI_CAR_SIGNAL_OFF]) return BR_VehicleAction(playerid, 7);
        if (clicked == gBRUI[playerid][BRUI_CAR_RADIO]) { BR_UIHidePanel(playerid); return ShowRadioTablet(playerid); }
        if (clicked == gBRUI[playerid][BRUI_CAR_NITRO]) return BR_VehicleAction(playerid, 8);
        return 0;
    }
    if (gBRUIScreen[playerid] == BR_SCREEN_JOBS)
    {
        if (clicked == gBRUI[playerid][BRUI_JOB_COURIER]) return BR_JobSelect(playerid, 1);
        if (clicked == gBRUI[playerid][BRUI_JOB_TAXI]) return BR_JobSelect(playerid, 2);
        if (clicked == gBRUI[playerid][BRUI_JOB_TRUCKER]) return BR_JobSelect(playerid, 3);
        if (clicked == gBRUI[playerid][BRUI_JOB_BUS]) return BR_JobSelect(playerid, 4);
        if (clicked == gBRUI[playerid][BRUI_JOB_FARMER]) return BR_JobSelect(playerid, 5);
        if (clicked == gBRUI[playerid][BRUI_JOB_START]) return BR_JobSelect(playerid, 100);
        if (clicked == gBRUI[playerid][BRUI_JOB_STOP]) return BR_JobSelect(playerid, 101);
        if (clicked == gBRUI[playerid][BRUI_JOB_CLOSE]) return BR_UIHidePanel(playerid);
        return 0;
    }
    if (gBRUIScreen[playerid] == BR_SCREEN_FACTION)
    {
        if (clicked == gBRUI[playerid][BRUI_FACTION_CHAT]) return BR_FactionUIAction(playerid, 1);
        if (clicked == gBRUI[playerid][BRUI_FACTION_INVITE]) return BR_FactionUIAction(playerid, 2);
        if (clicked == gBRUI[playerid][BRUI_FACTION_MEMBERS]) return BR_FactionUIAction(playerid, 3);
        if (clicked == gBRUI[playerid][BRUI_FACTION_LEAVE]) return BR_FactionUIAction(playerid, 4);
        if (clicked == gBRUI[playerid][BRUI_FACTION_DUTY_BUTTON]) return BR_FactionUIAction(playerid, 5);
        if (clicked == gBRUI[playerid][BRUI_FACTION_CLOSE]) return BR_UIHidePanel(playerid);
        return 0;
    }
    if (gBRUIScreen[playerid] == BR_SCREEN_ADMIN)
    {
        if (clicked == gBRUI[playerid][BRUI_ADMIN_REPORTS]) return BR_AdminUIAction(playerid, 1);
        if (clicked == gBRUI[playerid][BRUI_ADMIN_GOTO]) return BR_AdminUIAction(playerid, 2);
        if (clicked == gBRUI[playerid][BRUI_ADMIN_GETHERE]) return BR_AdminUIAction(playerid, 3);
        if (clicked == gBRUI[playerid][BRUI_ADMIN_KICK]) return BR_AdminUIAction(playerid, 4);
        if (clicked == gBRUI[playerid][BRUI_ADMIN_MUTE]) return BR_AdminUIAction(playerid, 5);
        if (clicked == gBRUI[playerid][BRUI_ADMIN_BAN]) return BR_AdminUIAction(playerid, 6);
        if (clicked == gBRUI[playerid][BRUI_ADMIN_VEHICLE]) return BR_AdminUIAction(playerid, 7);
        if (clicked == gBRUI[playerid][BRUI_ADMIN_CLOSE]) return BR_UIHidePanel(playerid);
        return 0;
    }
    if (gBRUIScreen[playerid] == BR_SCREEN_PROPERTY)
    {
        if (clicked == gBRUI[playerid][BRUI_PROPERTY_BUY]) return BR_PropertyUIAction(playerid, 1);
        if (clicked == gBRUI[playerid][BRUI_PROPERTY_ENTER]) return BR_PropertyUIAction(playerid, 2);
        if (clicked == gBRUI[playerid][BRUI_PROPERTY_LOCK]) return BR_PropertyUIAction(playerid, 3);
        if (clicked == gBRUI[playerid][BRUI_PROPERTY_COLLECT]) return BR_PropertyUIAction(playerid, 4);
        if (clicked == gBRUI[playerid][BRUI_PROPERTY_CLOSE]) return BR_UIHidePanel(playerid);
        return 0;
    }
    return 0;
}

stock BR_UIOnClickTextDraw(playerid, Text:clickedid)
{
    if (clickedid == Text:INVALID_TEXT_DRAW && gBRUIScreen[playerid] != BR_SCREEN_NONE)
    {
        BR_UIHidePanel(playerid);
        return 1;
    }
    return 0;
}

stock BR_UICommand(playerid, const cmd[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (!strcmp(cmd, "/phone", true) || !strcmp(cmd, "/mobile", true)) return BR_UIOpenPhone(playerid);
    if (!strcmp(cmd, "/bankui", true)) return BR_UIOpenBank(playerid);
    if (!strcmp(cmd, "/idcard", true) || !strcmp(cmd, "/passport", true)) return BR_UIOpenIdentity(playerid);
    if (!strcmp(cmd, "/carui", true) || !strcmp(cmd, "/vpanel", true)) return BR_UIOpenVehicle(playerid);
    if (!strcmp(cmd, "/jobmenu", true)) return BR_UIOpenJobs(playerid);
    if (!strcmp(cmd, "/factionmenu", true)) return BR_UIOpenFaction(playerid);
    if (!strcmp(cmd, "/adminui", true)) return BR_UIOpenAdmin(playerid);
    if (!strcmp(cmd, "/propertyui", true)) return BR_UIOpenProperty(playerid);
    if (!strcmp(cmd, "/uiclose", true)) return BR_UIHidePanel(playerid);
    return 0;
}

