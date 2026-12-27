#include <a_samp>
#include <a_mysql>
#include <sscanf2>
#include <bcrypt>
#include <streamer>
#include <Pawn.CMD>

#define LEGACY_VERSION "0.4.0"
#define LEGACY_CHAT_DISTANCE (25.0)

#include "legacy/config.inc"
#include "legacy/player.inc"
#include "legacy/database.inc"
#include "legacy/ui.inc"
#include "legacy/chat.inc"
#include "legacy/economy.inc"
#include "legacy/jobs.inc"
#include "legacy/admin.inc"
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
    gEconomyPaydayTimer = SetTimer("Economy_PaydayTick", PAYDAY_INTERVAL_MS, true);
    gDatabaseAutosaveTimer = SetTimer("Database_AutosaveTick", DATABASE_AUTOSAVE_INTERVAL_MS, true);

    print("-----------------------------------------");
    print(" Legacy RP 2.0 | SA-MP 0.3.7 R2");
    print(" Core version: " LEGACY_VERSION);
    print(" Systems: accounts, characters, economy, courier job, admin");
    print("-----------------------------------------");
    return 1;
}

public OnGameModeExit()
{
    if (gEconomyPaydayTimer != -1)
    {
        KillTimer(gEconomyPaydayTimer);
        gEconomyPaydayTimer = -1;
    }
    if (gDatabaseAutosaveTimer != -1)
    {
        KillTimer(gDatabaseAutosaveTimer);
        gDatabaseAutosaveTimer = -1;
    }

    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
    {
        if (IsPlayerConnected(playerid))
            DestroyPlayerHud(playerid);
    }

    DestroyLegacyHud();
    if (g_SQL != MYSQL_INVALID_HANDLE)
    {
        mysql_close(g_SQL);
        g_SQL = MYSQL_INVALID_HANDLE;
    }
    return 1;
}

public OnPlayerConnect(playerid)
{
    gPlayerSession[playerid]++;
    ResetPlayerData(playerid);
    ResetPlayerMoney(playerid);
    TogglePlayerSpectating(playerid, true);
    CreatePlayerHud(playerid);
    Auth_ShowCheckingMenu(playerid);
    Auth_CheckAccount(playerid);
    return 1;
}

public OnPlayerDisconnect(playerid, reason)
{
    #pragma unused reason
    if (gPlayerLoggedIn[playerid]) SavePlayerCharacter(playerid);
    DisablePlayerCheckpoint(playerid);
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
    if (gPlayerLoggedIn[playerid])
    {
        gPlayerDeaths[playerid]++;
        gPlayerJobWorking[playerid] = 0;
        DisablePlayerCheckpoint(playerid);
        SendClientMessage(playerid, COLOR_RED, "\194\251 \243\236\229\240\235\232. \204\224\240\248\240\243\242 \240\224\225\238\242\251 \238\241\242\224\237\238\226\235\229\237.");
        SavePlayerCharacter(playerid);
    }
    return 1;
}

public OnPlayerEnterCheckpoint(playerid)
{
    return Jobs_OnPlayerEnterCheckpoint(playerid);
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
