#if defined LEGACY_UI_INCLUDED
    #endinput
#endif
#define LEGACY_UI_INCLUDED

enum E_MENU_TEXTDRAWS
{
    MENU_BG,
    MENU_TITLE,
    MENU_DESCRIPTION,
    MENU_BUTTON_1,
    MENU_BUTTON_2,
    MENU_BUTTON_3,
    MENU_BUTTON_4,
    MENU_FOOTER,
    MENU_TD_COUNT
};

new Text:gLegacyHudTitle;
new PlayerText:gPlayerHud[MAX_PLAYERS];
new PlayerText:gPlayerMenuTD[MAX_PLAYERS][MENU_TD_COUNT];

stock CreateLegacyHud()
{
    gLegacyHudTitle = TextDrawCreate(20.0, 20.0, "LEGACY RP");
    TextDrawAlignment(gLegacyHudTitle, 1);
    TextDrawBackgroundColor(gLegacyHudTitle, 255);
    TextDrawFont(gLegacyHudTitle, 2);
    TextDrawLetterSize(gLegacyHudTitle, 0.32, 1.35);
    TextDrawColor(gLegacyHudTitle, COLOR_RED);
    TextDrawSetOutline(gLegacyHudTitle, 1);
    TextDrawSetProportional(gLegacyHudTitle, 1);
    TextDrawShowForAll(gLegacyHudTitle);
    return 1;
}

stock DestroyLegacyHud()
{
    TextDrawDestroy(gLegacyHudTitle);
    return 1;
}

stock CreatePlayerMenuUI(playerid)
{
    gPlayerMenuTD[playerid][MENU_BG] = CreatePlayerTextDraw(playerid, 140.0, 105.0, " ");
    PlayerTextDrawFont(playerid, gPlayerMenuTD[playerid][MENU_BG], 1);
    PlayerTextDrawLetterSize(playerid, gPlayerMenuTD[playerid][MENU_BG], 0.0, 1.0);
    PlayerTextDrawTextSize(playerid, gPlayerMenuTD[playerid][MENU_BG], 500.0, 0.0);
    PlayerTextDrawUseBox(playerid, gPlayerMenuTD[playerid][MENU_BG], 1);
    PlayerTextDrawBoxColor(playerid, gPlayerMenuTD[playerid][MENU_BG], 0x10141FF0);
    PlayerTextDrawSetOutline(playerid, gPlayerMenuTD[playerid][MENU_BG], 0);
    PlayerTextDrawSetShadow(playerid, gPlayerMenuTD[playerid][MENU_BG], 0);

    gPlayerMenuTD[playerid][MENU_TITLE] = CreatePlayerTextDraw(playerid, 170.0, 128.0, "LEGACY RP");
    PlayerTextDrawFont(playerid, gPlayerMenuTD[playerid][MENU_TITLE], 2);
    PlayerTextDrawLetterSize(playerid, gPlayerMenuTD[playerid][MENU_TITLE], 0.34, 1.5);
    PlayerTextDrawColor(playerid, gPlayerMenuTD[playerid][MENU_TITLE], COLOR_RED);
    PlayerTextDrawSetOutline(playerid, gPlayerMenuTD[playerid][MENU_TITLE], 1);

    gPlayerMenuTD[playerid][MENU_DESCRIPTION] = CreatePlayerTextDraw(playerid, 170.0, 166.0, " ");
    PlayerTextDrawFont(playerid, gPlayerMenuTD[playerid][MENU_DESCRIPTION], 1);
    PlayerTextDrawLetterSize(playerid, gPlayerMenuTD[playerid][MENU_DESCRIPTION], 0.22, 1.15);
    PlayerTextDrawColor(playerid, gPlayerMenuTD[playerid][MENU_DESCRIPTION], COLOR_WHITE);
    PlayerTextDrawSetOutline(playerid, gPlayerMenuTD[playerid][MENU_DESCRIPTION], 1);
    PlayerTextDrawSetProportional(playerid, gPlayerMenuTD[playerid][MENU_DESCRIPTION], 1);

    gPlayerMenuTD[playerid][MENU_BUTTON_1] = CreatePlayerTextDraw(playerid, 180.0, 220.0, " ");
    gPlayerMenuTD[playerid][MENU_BUTTON_2] = CreatePlayerTextDraw(playerid, 180.0, 255.0, " ");
    gPlayerMenuTD[playerid][MENU_BUTTON_3] = CreatePlayerTextDraw(playerid, 180.0, 290.0, " ");
    gPlayerMenuTD[playerid][MENU_BUTTON_4] = CreatePlayerTextDraw(playerid, 180.0, 325.0, " ");

    for (new i = MENU_BUTTON_1; i <= MENU_BUTTON_4; i++)
    {
        PlayerTextDrawFont(playerid, gPlayerMenuTD[playerid][i], 1);
        PlayerTextDrawLetterSize(playerid, gPlayerMenuTD[playerid][i], 0.24, 1.1);
        PlayerTextDrawColor(playerid, gPlayerMenuTD[playerid][i], COLOR_WHITE);
        PlayerTextDrawUseBox(playerid, gPlayerMenuTD[playerid][i], 1);
        PlayerTextDrawBoxColor(playerid, gPlayerMenuTD[playerid][i], 0xD71920DD);
        PlayerTextDrawTextSize(playerid, gPlayerMenuTD[playerid][i], 460.0, 18.0);
        PlayerTextDrawSetSelectable(playerid, gPlayerMenuTD[playerid][i], 1);
        PlayerTextDrawSetOutline(playerid, gPlayerMenuTD[playerid][i], 1);
    }

    gPlayerMenuTD[playerid][MENU_FOOTER] = CreatePlayerTextDraw(playerid, 170.0, 365.0, " ");
    PlayerTextDrawFont(playerid, gPlayerMenuTD[playerid][MENU_FOOTER], 1);
    PlayerTextDrawLetterSize(playerid, gPlayerMenuTD[playerid][MENU_FOOTER], 0.18, 0.9);
    PlayerTextDrawColor(playerid, gPlayerMenuTD[playerid][MENU_FOOTER], COLOR_GREY);
    PlayerTextDrawSetOutline(playerid, gPlayerMenuTD[playerid][MENU_FOOTER], 1);
    return 1;
}

stock HidePlayerMenuUI(playerid)
{
    for (new i = 0; i < MENU_TD_COUNT; i++)
        PlayerTextDrawHide(playerid, gPlayerMenuTD[playerid][i]);
    gPlayerMenuMode[playerid] = MENU_MODE_NONE;
    CancelSelectTextDraw(playerid);
    return 1;
}

stock ShowPlayerMenuUI(playerid, mode, const title[], const description[],
    const button1[], const button2[], const button3[], const button4[], const footer[])
{
    HidePlayerMenuUI(playerid);
    gPlayerMenuMode[playerid] = mode;

    PlayerTextDrawSetString(playerid, gPlayerMenuTD[playerid][MENU_TITLE], title);
    PlayerTextDrawSetString(playerid, gPlayerMenuTD[playerid][MENU_DESCRIPTION], description);
    PlayerTextDrawSetString(playerid, gPlayerMenuTD[playerid][MENU_BUTTON_1], button1);
    PlayerTextDrawSetString(playerid, gPlayerMenuTD[playerid][MENU_BUTTON_2], button2);
    PlayerTextDrawSetString(playerid, gPlayerMenuTD[playerid][MENU_BUTTON_3], button3);
    PlayerTextDrawSetString(playerid, gPlayerMenuTD[playerid][MENU_BUTTON_4], button4);
    PlayerTextDrawSetString(playerid, gPlayerMenuTD[playerid][MENU_FOOTER], footer);

    PlayerTextDrawShow(playerid, gPlayerMenuTD[playerid][MENU_BG]);
    PlayerTextDrawShow(playerid, gPlayerMenuTD[playerid][MENU_TITLE]);
    PlayerTextDrawShow(playerid, gPlayerMenuTD[playerid][MENU_DESCRIPTION]);
    PlayerTextDrawShow(playerid, gPlayerMenuTD[playerid][MENU_FOOTER]);

    if (button1[0] != EOS) PlayerTextDrawShow(playerid, gPlayerMenuTD[playerid][MENU_BUTTON_1]);
    if (button2[0] != EOS) PlayerTextDrawShow(playerid, gPlayerMenuTD[playerid][MENU_BUTTON_2]);
    if (button3[0] != EOS) PlayerTextDrawShow(playerid, gPlayerMenuTD[playerid][MENU_BUTTON_3]);
    if (button4[0] != EOS) PlayerTextDrawShow(playerid, gPlayerMenuTD[playerid][MENU_BUTTON_4]);

    SelectTextDraw(playerid, COLOR_RED);
    return 1;
}

stock CreatePlayerHud(playerid)
{
    gPlayerHud[playerid] = CreatePlayerTextDraw(playerid, 20.0, 39.0, "LEVEL 1 | CASH $0");
    PlayerTextDrawAlignment(playerid, gPlayerHud[playerid], 1);
    PlayerTextDrawBackgroundColor(playerid, gPlayerHud[playerid], 255);
    PlayerTextDrawFont(playerid, gPlayerHud[playerid], 1);
    PlayerTextDrawLetterSize(playerid, gPlayerHud[playerid], 0.22, 1.0);
    PlayerTextDrawColor(playerid, gPlayerHud[playerid], COLOR_WHITE);
    PlayerTextDrawSetOutline(playerid, gPlayerHud[playerid], 1);
    PlayerTextDrawSetProportional(playerid, gPlayerHud[playerid], 1);
    PlayerTextDrawShow(playerid, gPlayerHud[playerid]);
    CreatePlayerMenuUI(playerid);
    return 1;
}

stock DestroyPlayerHud(playerid)
{
    HidePlayerMenuUI(playerid);
    PlayerTextDrawDestroy(playerid, gPlayerHud[playerid]);
    for (new i = 0; i < MENU_TD_COUNT; i++)
        PlayerTextDrawDestroy(playerid, gPlayerMenuTD[playerid][i]);
    return 1;
}

stock UpdatePlayerHud(playerid)
{
    if (!gPlayerLoggedIn[playerid]) return 0;
    new string[64];
    format(string, sizeof(string), "LEVEL %d  |  CASH $%d",
        gPlayerLevel[playerid], GetPlayerMoney(playerid));
    PlayerTextDrawSetString(playerid, gPlayerHud[playerid], string);
    return 1;
}
