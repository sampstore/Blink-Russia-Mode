#if defined LEGACY_COMMANDS_INCLUDED
    #endinput
#endif
#define LEGACY_COMMANDS_INCLUDED

stock Legacy_OnPlayerCommandText(playerid, cmdtext[])
{
    if (!strcmp(cmdtext, "/help", true))
    {
        SendClientMessage(playerid, COLOR_RED, "========== LEGACY RP | COMMANDS ==========");
        SendClientMessage(playerid, COLOR_WHITE, "/help /stats /spawn /me /do /b");
        SendClientMessage(playerid, COLOR_GREY, "Локальный чат: обычное сообщение (радиус 25 метров).");
        return 1;
    }

    if (!strcmp(cmdtext, "/stats", true))
    {
        new message[128];
        new name[MAX_PLAYER_NAME + 1];
        GetPlayerName(playerid, name, sizeof(name));
        format(message, sizeof(message), "ID: %d | Nick: %s | Level: %d | Cash: $%d",
            playerid, name, gPlayerLevel[playerid], GetPlayerMoney(playerid));
        SendClientMessage(playerid, COLOR_WHITE, message);
        return 1;
    }

    if (!strcmp(cmdtext, "/spawn", true))
    {
        SpawnPlayer(playerid);
        return 1;
    }

    if (!strcmp(cmdtext, "/me", true))
    {
        SendClientMessage(playerid, COLOR_GREY, "Использование: /me [действие]");
        return 1;
    }
    if (!strcmp(cmdtext, "/do", true))
    {
        SendClientMessage(playerid, COLOR_GREY, "Использование: /do [описание]");
        return 1;
    }
    if (!strcmp(cmdtext, "/b", true))
    {
        SendClientMessage(playerid, COLOR_GREY, "Использование: /b [сообщение]");
        return 1;
    }

    if (!strcmp(cmdtext, "/me ", true, 4))
    {
        if (!cmdtext[4]) return SendClientMessage(playerid, COLOR_GREY, "Использование: /me [действие]");
        SendNearbyAction(playerid, cmdtext[4], COLOR_GREY);
        return 1;
    }

    if (!strcmp(cmdtext, "/do ", true, 4))
    {
        if (!cmdtext[4]) return SendClientMessage(playerid, COLOR_GREY, "Использование: /do [описание]");
        new message[144];
        format(message, sizeof(message), "%s (( %s ))", cmdtext[4], GetPlayerNameEx(playerid));
        SendLocalMessage(playerid, message, COLOR_GREEN, LEGACY_CHAT_DISTANCE);
        return 1;
    }

    if (!strcmp(cmdtext, "/b ", true, 3))
    {
        if (!cmdtext[3]) return SendClientMessage(playerid, COLOR_GREY, "Использование: /b [сообщение]");
        new name[MAX_PLAYER_NAME + 1];
        new message[144];
        GetPlayerName(playerid, name, sizeof(name));
        format(message, sizeof(message), "(( %s: %s ))", name, cmdtext[3]);
        SendLocalMessage(playerid, message, COLOR_GREY, LEGACY_CHAT_DISTANCE);
        return 1;
    }

    return 0;
}

stock GetPlayerNameEx(playerid)
{
    new name[MAX_PLAYER_NAME + 1];
    GetPlayerName(playerid, name, sizeof(name));
    return name;
}
