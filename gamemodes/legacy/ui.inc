#if defined LEGACY_UI_INCLUDED
    #endinput
#endif
#define LEGACY_UI_INCLUDED

new Text:gLegacyHudTitle;
new PlayerText:gPlayerHud[MAX_PLAYERS];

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
    return 1;
}

stock DestroyPlayerHud(playerid)
{
    PlayerTextDrawDestroy(playerid, gPlayerHud[playerid]);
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
