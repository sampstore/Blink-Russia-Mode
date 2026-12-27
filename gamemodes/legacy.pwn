#include <a_samp>

#define LEGACY_VERSION       "0.1.0"
#define LEGACY_MAX_NAME      (MAX_PLAYER_NAME + 1)
#define LEGACY_START_MONEY   (5000)
#define LEGACY_CHAT_DISTANCE (25.0)

#include "legacy/config.inc"
#include "legacy/player.inc"
#include "legacy/ui.inc"
#include "legacy/chat.inc"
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

    AddPlayerClass(0, LEGACY_SPAWN_X, LEGACY_SPAWN_Y, LEGACY_SPAWN_Z, 0.0,
        0, 0, 0, 0, 0, 0);

    CreateLegacyHud();
    SetTimer("RefreshPlayerHud", 1000, true);

    print("-----------------------------------------");
    print(" Legacy RP 2.0 | SA-MP 0.3.7 R2");
    print(" Core version: " LEGACY_VERSION);
    print(" New gamemode foundation loaded.");
    print("-----------------------------------------");
    return 1;
}

public OnGameModeExit()
{
    DestroyLegacyHud();
    return 1;
}

public OnPlayerConnect(playerid)
{
    ResetPlayerData(playerid);
    ResetPlayerMoney(playerid);
    GivePlayerMoney(playerid, LEGACY_START_MONEY);
    CreatePlayerHud(playerid);

    SendClientMessage(playerid, COLOR_WHITE, "Добро пожаловать на {D71920}Legacy RP{FFFFFF}.");
    SendClientMessage(playerid, COLOR_GREY, "Используйте /help, чтобы посмотреть доступные команды.");
    return 1;
}

public OnPlayerDisconnect(playerid, reason)
{
    DestroyPlayerHud(playerid);
    ResetPlayerData(playerid);
    return 1;
}

public OnPlayerSpawn(playerid)
{
    SetPlayerColor(playerid, COLOR_PLAYER);
    SetPlayerInterior(playerid, 0);
    SetPlayerVirtualWorld(playerid, 0);
    UpdatePlayerHud(playerid);
    return 1;
}

public OnPlayerDeath(playerid, killerid, reason)
{
    return 1;
}

public OnPlayerText(playerid, text[])
{
    new name[LEGACY_MAX_NAME];
    new message[144];
    GetPlayerName(playerid, name, sizeof(name));

    format(message, sizeof(message), "%s говорит: %s", name, text);
    SendLocalMessage(playerid, message, COLOR_CHAT, LEGACY_CHAT_DISTANCE);
    return 0;
}

public OnPlayerCommandText(playerid, cmdtext[])
{
    return Legacy_OnPlayerCommandText(playerid, cmdtext);
}

forward RefreshPlayerHud();
public RefreshPlayerHud()
{
    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
    {
        if (IsPlayerConnected(playerid))
        {
            UpdatePlayerHud(playerid);
        }
    }
    return 1;
}
