#include <a_samp>
#include <a_mysql>
#include <sscanf2>
#include <bcrypt>
#include <streamer>
#include <Pawn.CMD>

#define LEGACY_VERSION "0.3.0"
#define LEGACY_CHAT_DISTANCE (25.0)

#include "legacy/config.inc"
#include "legacy/player.inc"
#include "legacy/database.inc"
#include "legacy/ui.inc"
#include "legacy/chat.inc"
#include "legacy/auth.inc"
#include "legacy/commands.inc"

main() {}

public OnGameModeInit()
{
    SetGameModeText("Legacy RP " LEGACY_VERSION);
    ShowNameTags(1);
    ShowPlayerMarkers(PLAYER_MARKERS_MODE_OFF);
    SetWorldTime(12);
    SetWeather(10);
    UsePlayerPedAnims();

    AddPlayerClass(0, LEGACY_SPAWN_X, LEGACY_SPAWN_Y, LEGACY_SPAWN_Z, LEGACY_SPAWN_A,
        0, 0, 0, 0, 0, 0);

    CreateLegacyHud();
    Database_Connect();

    print("-----------------------------------------");
    print(" Legacy RP 2.0 | SA-MP 0.3.7 R2");
    print(" Core version: " LEGACY_VERSION);
    print(" Command processor: Pawn.CMD");
    print("-----------------------------------------");
    return 1;
}

public OnGameModeExit()
{
    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
    {
        if (IsPlayerConnected(playerid) && gPlayerLoggedIn[playerid])
            SavePlayerCharacter(playerid);
        DestroyPlayerHud(playerid);
    }
    DestroyLegacyHud();
    if (g_SQL != MYSQL_INVALID_HANDLE) mysql_close(g_SQL);
    return 1;
}

public OnPlayerConnect(playerid)
{
    gPlayerSession[playerid]++;
    ResetPlayerData(playerid);
    ResetPlayerMoney(playerid);
    TogglePlayerSpectating(playerid, true);
    CreatePlayerHud(playerid);

    // Give immediate feedback while the account lookup runs asynchronously.
    Auth_ShowCheckingMenu(playerid);
    Auth_CheckAccount(playerid);
    return 1;
}

public OnPlayerDisconnect(playerid, reason)
{
    #pragma unused reason
    if (gPlayerLoggedIn[playerid]) SavePlayerCharacter(playerid);
    gPlayerSession[playerid]++;
    DestroyPlayerHud(playerid);
    ResetPlayerData(playerid);
    return 1;
}

public OnPlayerSpawn(playerid)
{
    if (!gPlayerLoggedIn[playerid])
    {
        TogglePlayerSpectating(playerid, true);
        return 1;
    }
    SetPlayerColor(playerid, COLOR_PLAYER);
    SetPlayerInterior(playerid, 0);
    SetPlayerVirtualWorld(playerid, 0);
    UpdatePlayerHud(playerid);
    return 1;
}

public OnPlayerDeath(playerid, killerid, reason)
{
    #pragma unused killerid, reason
    if (gPlayerLoggedIn[playerid]) gPlayerDeaths[playerid]++;
    return 1;
}

public OnPlayerText(playerid, text[])
{
    if (!gPlayerLoggedIn[playerid]) return 0;
    new name[MAX_PLAYER_NAME + 1], message[144];
    GetPlayerName(playerid, name, sizeof(name));
    format(message, sizeof(message), "%s \227\238\226\238\240\232\242: %s", name, text);
    SendLocalMessage(playerid, message, COLOR_CHAT, LEGACY_CHAT_DISTANCE);
    return 0;
}

public OnPlayerClickPlayerTextDraw(playerid, PlayerText:playertextid)
{
    return Auth_OnPlayerClickMenu(playerid, playertextid);
}

public OnPlayerClickTextDraw(playerid, Text:clickedid)
{
    if (clickedid == INVALID_TEXT_DRAW && gPlayerMenuMode[playerid] != MENU_MODE_NONE)
    {
        SelectTextDraw(playerid, COLOR_RED);
        return 1;
    }
    return 0;
}

public OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
    #pragma unused listitem
    if (Legacy_OnDialogResponse(playerid, dialogid, response)) return 1;
    return Auth_OnDialogResponse(playerid, dialogid, response, inputtext);
}
