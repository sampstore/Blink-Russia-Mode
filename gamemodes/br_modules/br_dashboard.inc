#if defined _BLINK_BR_DASHBOARD_INC
    #endinput
#endif
#define _BLINK_BR_DASHBOARD_INC

/* Unified Blink Mobile application launcher. All buttons open real modules. */
#define BR_DASHBOARD_TD_COUNT   (24)
#define BR_DASHBOARD_NONE       (0)

enum E_BR_DASHBOARD_TD
{
    BRD_BG,
    BRD_TOP,
    BRD_ACCENT,
    BRD_TITLE,
    BRD_PLAYER,
    BRD_CASH,
    BRD_BANK,
    BRD_BANK_BUTTON,
    BRD_INVENTORY_BUTTON,
    BRD_ID_BUTTON,
    BRD_JOBS_BUTTON,
    BRD_FACTION_BUTTON,
    BRD_VEHICLE_BUTTON,
    BRD_PROPERTY_BUTTON,
    BRD_QUEST_BUTTON,
    BRD_MARKET_BUTTON,
    BRD_SKILL_BUTTON,
    BRD_GARAGE_BUTTON,
    BRD_PHONE_BUTTON,
    BRD_ADMIN_BUTTON,
    BRD_CLOSE,
    BRD_FOOTER,
    BRD_LINE,
    BRD_VERSION
};

new PlayerText:gBRDashboardTD[MAX_PLAYERS][BR_DASHBOARD_TD_COUNT];
new bool:gBRDashboardReady[MAX_PLAYERS];
new bool:gBRDashboardOpen[MAX_PLAYERS];
new gBRDashboardLastOpen[MAX_PLAYERS];

stock BR_DashboardBox(playerid, index, Float:x, Float:y, Float:w, Float:h, color)
{
    gBRDashboardTD[playerid][index] = CreatePlayerTextDraw(playerid, x, y, " ");
    PlayerTextDrawFont(playerid, gBRDashboardTD[playerid][index], 1);
    PlayerTextDrawLetterSize(playerid, gBRDashboardTD[playerid][index], 0.0, 1.0);
    PlayerTextDrawTextSize(playerid, gBRDashboardTD[playerid][index], x + w, y + h);
    PlayerTextDrawUseBox(playerid, gBRDashboardTD[playerid][index], 1);
    PlayerTextDrawBoxColor(playerid, gBRDashboardTD[playerid][index], color);
    PlayerTextDrawSetShadow(playerid, gBRDashboardTD[playerid][index], 0);
    PlayerTextDrawSetOutline(playerid, gBRDashboardTD[playerid][index], 0);
    return 1;
}

stock BR_DashboardLabel(playerid, index, Float:x, Float:y, const label[], color, Float:sx = 0.16, Float:sy = 0.76)
{
    gBRDashboardTD[playerid][index] = CreatePlayerTextDraw(playerid, x, y, label);
    PlayerTextDrawFont(playerid, gBRDashboardTD[playerid][index], 1);
    PlayerTextDrawLetterSize(playerid, gBRDashboardTD[playerid][index], sx, sy);
    PlayerTextDrawColor(playerid, gBRDashboardTD[playerid][index], color);
    PlayerTextDrawSetShadow(playerid, gBRDashboardTD[playerid][index], 1);
    PlayerTextDrawSetOutline(playerid, gBRDashboardTD[playerid][index], 0);
    PlayerTextDrawSetProportional(playerid, gBRDashboardTD[playerid][index], 1);
    return 1;
}

stock BR_DashboardButton(playerid, index, Float:x, Float:y, const label[], Float:right, Float:bottom, color, boxColor)
{
    BR_DashboardLabel(playerid, index, x, y, label, color, 0.16, 0.80);
    PlayerTextDrawUseBox(playerid, gBRDashboardTD[playerid][index], 1);
    PlayerTextDrawBoxColor(playerid, gBRDashboardTD[playerid][index], boxColor);
    PlayerTextDrawTextSize(playerid, gBRDashboardTD[playerid][index], right, bottom);
    PlayerTextDrawSetSelectable(playerid, gBRDashboardTD[playerid][index], 1);
    return 1;
}

stock BR_DashboardCreate(playerid)
{
    if (gBRDashboardReady[playerid]) return 1;
    BR_DashboardBox(playerid, BRD_BG, 88.0, 46.0, 464.0, 354.0, BR_UI_COLOR_BG);
    BR_DashboardBox(playerid, BRD_TOP, 88.0, 46.0, 464.0, 4.0, BR_UI_COLOR_ACCENT);
    BR_DashboardBox(playerid, BRD_ACCENT, 88.0, 46.0, 3.0, 354.0, BR_UI_COLOR_ACCENT);
    BR_DashboardLabel(playerid, BRD_TITLE, 112.0, 64.0, "BLINK MOBILE  /  CITY SERVICES", BR_UI_COLOR_TEXT, 0.25, 1.08);
    BR_DashboardLabel(playerid, BRD_PLAYER, 112.0, 92.0, "PLAYER PROFILE", BR_UI_COLOR_MUTED);
    BR_DashboardLabel(playerid, BRD_CASH, 112.0, 112.0, "CASH: $0", BR_UI_COLOR_GREEN);
    BR_DashboardLabel(playerid, BRD_BANK, 275.0, 112.0, "BANK: $0", BR_UI_COLOR_TEXT);
    BR_DashboardBox(playerid, BRD_LINE, 112.0, 135.0, 416.0, 1.0, 0x586579FF);

    BR_DashboardButton(playerid, BRD_BANK_BUTTON, 112.0, 153.0, "BANK / TRANSFERS", 244.0, 185.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_DashboardButton(playerid, BRD_INVENTORY_BUTTON, 254.0, 153.0, "INVENTORY", 386.0, 185.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_DashboardButton(playerid, BRD_ID_BUTTON, 396.0, 153.0, "IDENTITY", 528.0, 185.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);

    BR_DashboardButton(playerid, BRD_JOBS_BUTTON, 112.0, 198.0, "JOBS / ROUTES", 244.0, 230.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_DashboardButton(playerid, BRD_FACTION_BUTTON, 254.0, 198.0, "ORGANIZATION", 386.0, 230.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_DashboardButton(playerid, BRD_VEHICLE_BUTTON, 396.0, 198.0, "VEHICLE CONTROL", 528.0, 230.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);

    BR_DashboardButton(playerid, BRD_PROPERTY_BUTTON, 112.0, 243.0, "PROPERTY", 244.0, 275.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_DashboardButton(playerid, BRD_QUEST_BUTTON, 254.0, 243.0, "DAILY QUESTS", 386.0, 275.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_DashboardButton(playerid, BRD_MARKET_BUTTON, 396.0, 243.0, "CITY MARKET", 528.0, 275.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);

    BR_DashboardButton(playerid, BRD_SKILL_BUTTON, 112.0, 288.0, "SKILL TREE", 244.0, 320.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_DashboardButton(playerid, BRD_GARAGE_BUTTON, 254.0, 288.0, "MY GARAGE", 386.0, 320.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_DashboardButton(playerid, BRD_PHONE_BUTTON, 396.0, 288.0, "MESSAGES", 528.0, 320.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);

    BR_DashboardButton(playerid, BRD_ADMIN_BUTTON, 112.0, 333.0, "ADMIN CONTROL", 315.0, 365.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL);
    BR_DashboardButton(playerid, BRD_CLOSE, 466.0, 64.0, "X", 528.0, 91.0, BR_UI_COLOR_TEXT, 0x55303AFF);
    BR_DashboardLabel(playerid, BRD_FOOTER, 112.0, 377.0, "BLINK NETWORK  /  YOUR CITY IN ONE PLACE", BR_UI_COLOR_MUTED, 0.12, 0.58);
    BR_DashboardLabel(playerid, BRD_VERSION, 405.0, 377.0, "B/R RP 0.3.7", BR_UI_COLOR_MUTED, 0.11, 0.58);
    gBRDashboardReady[playerid] = true;
    return 1;
}

stock BR_DashboardRefresh(playerid)
{
    if (!IsValidLoggedPlayer(playerid) || !gBRDashboardReady[playerid]) return 0;
    new name[MAX_PLAYER_NAME], text[96];
    GetPlayerName(playerid, name, sizeof(name));
    format(text, sizeof(text), "%s  /  ID %d  /  LVL %d", name, playerid, gLevel[playerid]);
    PlayerTextDrawSetString(playerid, gBRDashboardTD[playerid][BRD_PLAYER], text);
    format(text, sizeof(text), "CASH: $%d", GetPlayerMoney(playerid));
    PlayerTextDrawSetString(playerid, gBRDashboardTD[playerid][BRD_CASH], text);
    format(text, sizeof(text), "BANK: $%d", gBank[playerid]);
    PlayerTextDrawSetString(playerid, gBRDashboardTD[playerid][BRD_BANK], text);
    return 1;
}

stock BR_DashboardOpen(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (gBRDashboardOpen[playerid]) return BR_DashboardHide(playerid);
    if (gBRDashboardLastOpen[playerid] != 0 && GetTickCount() - gBRDashboardLastOpen[playerid] < 250)
        return 0;
    gBRDashboardLastOpen[playerid] = GetTickCount();
    BR_DashboardCreate(playerid);
    BR_UIHidePanel(playerid);
    if (gInventoryOpen[playerid]) HideInventory(playerid);
    if (gRadioOpen[playerid])
    {
        gRadioOpen[playerid] = false;
        for (new i = 0; i < RADIO_COUNT; i++) PlayerTextDrawHide(playerid, gRadioTD[playerid][i]);
    }
    BR_DashboardRefresh(playerid);
    gBRDashboardOpen[playerid] = true;
    for (new i = 0; i < BR_DASHBOARD_TD_COUNT; i++) PlayerTextDrawShow(playerid, gBRDashboardTD[playerid][i]);
    SelectTextDraw(playerid, BR_UI_COLOR_ACCENT);
    return 1;
}

stock BR_DashboardHide(playerid)
{
    if (!gBRDashboardReady[playerid] || !gBRDashboardOpen[playerid]) return 0;
    for (new i = 0; i < BR_DASHBOARD_TD_COUNT; i++) PlayerTextDrawHide(playerid, gBRDashboardTD[playerid][i]);
    gBRDashboardOpen[playerid] = false;
    CancelSelectTextDraw(playerid);
    return 1;
}

stock BR_DashboardDestroy(playerid)
{
    if (!gBRDashboardReady[playerid]) return 0;
    if (gBRDashboardOpen[playerid]) BR_DashboardHide(playerid);
    for (new i = 0; i < BR_DASHBOARD_TD_COUNT; i++) PlayerTextDrawDestroy(playerid, gBRDashboardTD[playerid][i]);
    gBRDashboardReady[playerid] = false;
    return 1;
}

stock BR_DashboardOnClick(playerid, PlayerText:clicked)
{
    if (!gBRDashboardOpen[playerid]) return 0;
    if (clicked == gBRDashboardTD[playerid][BRD_CLOSE]) return BR_DashboardHide(playerid);
    if (clicked == gBRDashboardTD[playerid][BRD_BANK_BUTTON]) { BR_DashboardHide(playerid); return BR_UIOpenBank(playerid); }
    if (clicked == gBRDashboardTD[playerid][BRD_INVENTORY_BUTTON]) { BR_DashboardHide(playerid); return ShowInventory(playerid); }
    if (clicked == gBRDashboardTD[playerid][BRD_ID_BUTTON]) { BR_DashboardHide(playerid); return BR_CharacterShowSelf(playerid); }
    if (clicked == gBRDashboardTD[playerid][BRD_JOBS_BUTTON]) { BR_DashboardHide(playerid); return BR_UIOpenJobs(playerid); }
    if (clicked == gBRDashboardTD[playerid][BRD_FACTION_BUTTON]) { BR_DashboardHide(playerid); return BR_UIOpenFaction(playerid); }
    if (clicked == gBRDashboardTD[playerid][BRD_VEHICLE_BUTTON]) { BR_DashboardHide(playerid); return BR_UIOpenVehicle(playerid); }
    if (clicked == gBRDashboardTD[playerid][BRD_PROPERTY_BUTTON]) { BR_DashboardHide(playerid); return BR_UIOpenProperty(playerid); }
    if (clicked == gBRDashboardTD[playerid][BRD_QUEST_BUTTON]) { BR_DashboardHide(playerid); return BR_QuestShow(playerid); }
    if (clicked == gBRDashboardTD[playerid][BRD_MARKET_BUTTON]) { BR_DashboardHide(playerid); return BR_MarketShow(playerid); }
    if (clicked == gBRDashboardTD[playerid][BRD_SKILL_BUTTON]) { BR_DashboardHide(playerid); return BR_SkillShow(playerid); }
    if (clicked == gBRDashboardTD[playerid][BRD_GARAGE_BUTTON]) { BR_DashboardHide(playerid); return BR_GarageShowOwned(playerid); }
    if (clicked == gBRDashboardTD[playerid][BRD_PHONE_BUTTON]) { BR_DashboardHide(playerid); return BR_PhoneShowInbox(playerid); }
    if (clicked == gBRDashboardTD[playerid][BRD_ADMIN_BUTTON]) { BR_DashboardHide(playerid); return BR_UIOpenAdmin(playerid); }
    return 0;
}

stock BR_DashboardOnEscape(playerid, Text:clickedid)
{
    if (clickedid == Text:INVALID_TEXT_DRAW && gBRDashboardOpen[playerid])
        return BR_DashboardHide(playerid);
    return 0;
}

stock BR_DashboardCommand(playerid, const cmd[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (!strcmp(cmd, "/menu", true) || !strcmp(cmd, "/dashboard", true) || !strcmp(cmd, "/apps", true))
        return BR_DashboardOpen(playerid);
    return 0;
}

stock BR_DashboardOnConnect(playerid)
{
    gBRDashboardReady[playerid] = false;
    gBRDashboardOpen[playerid] = false;
    gBRDashboardLastOpen[playerid] = 0;
    return 1;
}

stock BR_DashboardOnDisconnect(playerid)
{
    return BR_DashboardDestroy(playerid);
}
