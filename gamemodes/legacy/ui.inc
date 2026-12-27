#if defined LEGACY_UI_INCLUDED
    #endinput
#endif
#define LEGACY_UI_INCLUDED

enum E_MENU_TEXTDRAWS
{
    MENU_SHADOW,
    MENU_BG,
    MENU_ACCENT,
    MENU_TITLE,
    MENU_SUBTITLE,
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
    // Layered modal panel. All box TextDraws use a real, non-zero height.
    gPlayerMenuTD[playerid][MENU_SHADOW] = CreatePlayerTextDraw(playerid, 106.0, 76.0, " ");
    PlayerTextDrawFont(playerid, gPlayerMenuTD[playerid][MENU_SHADOW], 1);
    PlayerTextDrawLetterSize(playerid, gPlayerMenuTD[playerid][MENU_SHADOW], 0.0, 1.0);
    PlayerTextDrawAlignment(playerid, gPlayerMenuTD[playerid][MENU_SHADOW], 1);
    PlayerTextDrawTextSize(playerid, gPlayerMenuTD[playerid][MENU_SHADOW], 546.0, 426.0);
    PlayerTextDrawUseBox(playerid, gPlayerMenuTD[playerid][MENU_SHADOW], 1);
    PlayerTextDrawBoxColor(playerid, gPlayerMenuTD[playerid][MENU_SHADOW], 0x000000C8);
    PlayerTextDrawSetOutline(playerid, gPlayerMenuTD[playerid][MENU_SHADOW], 0);
    PlayerTextDrawSetShadow(playerid, gPlayerMenuTD[playerid][MENU_SHADOW], 0);

    gPlayerMenuTD[playerid][MENU_BG] = CreatePlayerTextDraw(playerid, 100.0, 70.0, " ");
    PlayerTextDrawFont(playerid, gPlayerMenuTD[playerid][MENU_BG], 1);
    PlayerTextDrawLetterSize(playerid, gPlayerMenuTD[playerid][MENU_BG], 0.0, 1.0);
    PlayerTextDrawAlignment(playerid, gPlayerMenuTD[playerid][MENU_BG], 1);
    PlayerTextDrawTextSize(playerid, gPlayerMenuTD[playerid][MENU_BG], 540.0, 420.0);
    PlayerTextDrawUseBox(playerid, gPlayerMenuTD[playerid][MENU_BG], 1);
    PlayerTextDrawBoxColor(playerid, gPlayerMenuTD[playerid][MENU_BG], 0x101725F5);
    PlayerTextDrawSetOutline(playerid, gPlayerMenuTD[playerid][MENU_BG], 0);
    PlayerTextDrawSetShadow(playerid, gPlayerMenuTD[playerid][MENU_BG], 0);

    gPlayerMenuTD[playerid][MENU_ACCENT] = CreatePlayerTextDraw(playerid, 100.0, 70.0, " ");
    PlayerTextDrawFont(playerid, gPlayerMenuTD[playerid][MENU_ACCENT], 1);
    PlayerTextDrawLetterSize(playerid, gPlayerMenuTD[playerid][MENU_ACCENT], 0.0, 1.0);
    PlayerTextDrawAlignment(playerid, gPlayerMenuTD[playerid][MENU_ACCENT], 1);
    PlayerTextDrawTextSize(playerid, gPlayerMenuTD[playerid][MENU_ACCENT], 105.0, 420.0);
    PlayerTextDrawUseBox(playerid, gPlayerMenuTD[playerid][MENU_ACCENT], 1);
    PlayerTextDrawBoxColor(playerid, gPlayerMenuTD[playerid][MENU_ACCENT], COLOR_RED);
    PlayerTextDrawSetOutline(playerid, gPlayerMenuTD[playerid][MENU_ACCENT], 0);
    PlayerTextDrawSetShadow(playerid, gPlayerMenuTD[playerid][MENU_ACCENT], 0);

    gPlayerMenuTD[playerid][MENU_TITLE] = CreatePlayerTextDraw(playerid, 130.0, 96.0, "LEGACY RP");
    PlayerTextDrawFont(playerid, gPlayerMenuTD[playerid][MENU_TITLE], 2);
    PlayerTextDrawLetterSize(playerid, gPlayerMenuTD[playerid][MENU_TITLE], 0.34, 1.45);
    PlayerTextDrawColor(playerid, gPlayerMenuTD[playerid][MENU_TITLE], COLOR_RED);
    PlayerTextDrawSetOutline(playerid, gPlayerMenuTD[playerid][MENU_TITLE], 1);
    PlayerTextDrawSetProportional(playerid, gPlayerMenuTD[playerid][MENU_TITLE], 1);

    gPlayerMenuTD[playerid][MENU_SUBTITLE] = CreatePlayerTextDraw(playerid, 132.0, 137.0, "ROLEPLAY | SA-MP 0.3.7 R2");
    PlayerTextDrawFont(playerid, gPlayerMenuTD[playerid][MENU_SUBTITLE], 1);
    PlayerTextDrawLetterSize(playerid, gPlayerMenuTD[playerid][MENU_SUBTITLE], 0.20, 0.95);
    PlayerTextDrawColor(playerid, gPlayerMenuTD[playerid][MENU_SUBTITLE], 0xC7CFDDFF);
    PlayerTextDrawSetOutline(playerid, gPlayerMenuTD[playerid][MENU_SUBTITLE], 1);
    PlayerTextDrawSetProportional(playerid, gPlayerMenuTD[playerid][MENU_SUBTITLE], 1);

    gPlayerMenuTD[playerid][MENU_DESCRIPTION] = CreatePlayerTextDraw(playerid, 132.0, 170.0, " ");
    PlayerTextDrawFont(playerid, gPlayerMenuTD[playerid][MENU_DESCRIPTION], 1);
    PlayerTextDrawLetterSize(playerid, gPlayerMenuTD[playerid][MENU_DESCRIPTION], 0.23, 1.15);
    PlayerTextDrawColor(playerid, gPlayerMenuTD[playerid][MENU_DESCRIPTION], COLOR_WHITE);
    PlayerTextDrawSetOutline(playerid, gPlayerMenuTD[playerid][MENU_DESCRIPTION], 1);
    PlayerTextDrawSetProportional(playerid, gPlayerMenuTD[playerid][MENU_DESCRIPTION], 1);

    gPlayerMenuTD[playerid][MENU_BUTTON_1] = CreatePlayerTextDraw(playerid, 132.0, 245.0, " ");
    gPlayerMenuTD[playerid][MENU_BUTTON_2] = CreatePlayerTextDraw(playerid, 132.0, 278.0, " ");
    gPlayerMenuTD[playerid][MENU_BUTTON_3] = CreatePlayerTextDraw(playerid, 132.0, 311.0, " ");
    gPlayerMenuTD[playerid][MENU_BUTTON_4] = CreatePlayerTextDraw(playerid, 132.0, 344.0, " ");

    for (new i = MENU_BUTTON_1; i <= MENU_BUTTON_4; i++)
    {
        PlayerTextDrawFont(playerid, gPlayerMenuTD[playerid][i], 1);
        PlayerTextDrawLetterSize(playerid, gPlayerMenuTD[playerid][i], 0.23, 1.05);
        PlayerTextDrawColor(playerid, gPlayerMenuTD[playerid][i], COLOR_WHITE);
        PlayerTextDrawUseBox(playerid, gPlayerMenuTD[playerid][i], 1);
        PlayerTextDrawBoxColor(playerid, gPlayerMenuTD[playerid][i], 0xB71922EE);
        PlayerTextDrawAlignment(playerid, gPlayerMenuTD[playerid][i], 1);
        switch (i)
        {
            case MENU_BUTTON_1: PlayerTextDrawTextSize(playerid, gPlayerMenuTD[playerid][i], 508.0, 270.0);
            case MENU_BUTTON_2: PlayerTextDrawTextSize(playerid, gPlayerMenuTD[playerid][i], 508.0, 303.0);
            case MENU_BUTTON_3: PlayerTextDrawTextSize(playerid, gPlayerMenuTD[playerid][i], 508.0, 336.0);
            case MENU_BUTTON_4: PlayerTextDrawTextSize(playerid, gPlayerMenuTD[playerid][i], 508.0, 369.0);
        }
        PlayerTextDrawSetSelectable(playerid, gPlayerMenuTD[playerid][i], 1);
        PlayerTextDrawSetOutline(playerid, gPlayerMenuTD[playerid][i], 1);
        PlayerTextDrawSetProportional(playerid, gPlayerMenuTD[playerid][i], 1);
    }

    gPlayerMenuTD[playerid][MENU_FOOTER] = CreatePlayerTextDraw(playerid, 132.0, 390.0, "LEGACY RP | OFFICIAL ROLEPLAY");
    PlayerTextDrawFont(playerid, gPlayerMenuTD[playerid][MENU_FOOTER], 1);
    PlayerTextDrawLetterSize(playerid, gPlayerMenuTD[playerid][MENU_FOOTER], 0.17, 0.85);
    PlayerTextDrawColor(playerid, gPlayerMenuTD[playerid][MENU_FOOTER], COLOR_GREY);
    PlayerTextDrawSetOutline(playerid, gPlayerMenuTD[playerid][MENU_FOOTER], 1);
    PlayerTextDrawSetProportional(playerid, gPlayerMenuTD[playerid][MENU_FOOTER], 1);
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

    PlayerTextDrawShow(playerid, gPlayerMenuTD[playerid][MENU_SHADOW]);
    PlayerTextDrawShow(playerid, gPlayerMenuTD[playerid][MENU_BG]);
    PlayerTextDrawShow(playerid, gPlayerMenuTD[playerid][MENU_ACCENT]);
    PlayerTextDrawShow(playerid, gPlayerMenuTD[playerid][MENU_TITLE]);
    PlayerTextDrawShow(playerid, gPlayerMenuTD[playerid][MENU_SUBTITLE]);
    PlayerTextDrawShow(playerid, gPlayerMenuTD[playerid][MENU_DESCRIPTION]);
    PlayerTextDrawShow(playerid, gPlayerMenuTD[playerid][MENU_FOOTER]);

    new selectable = 0;
    if (button1[0] != EOS)
    {
        PlayerTextDrawShow(playerid, gPlayerMenuTD[playerid][MENU_BUTTON_1]);
        selectable = 1;
    }
    if (button2[0] != EOS)
    {
        PlayerTextDrawShow(playerid, gPlayerMenuTD[playerid][MENU_BUTTON_2]);
        selectable = 1;
    }
    if (button3[0] != EOS)
    {
        PlayerTextDrawShow(playerid, gPlayerMenuTD[playerid][MENU_BUTTON_3]);
        selectable = 1;
    }
    if (button4[0] != EOS)
    {
        PlayerTextDrawShow(playerid, gPlayerMenuTD[playerid][MENU_BUTTON_4]);
        selectable = 1;
    }

    if (selectable) SelectTextDraw(playerid, COLOR_RED);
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
    PlayerTextDrawShow(playerid, gPlayerHud[playerid]);
    return 1;
}
