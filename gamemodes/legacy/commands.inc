#if defined LEGACY_COMMANDS_INCLUDED
    #endinput
#endif
#define LEGACY_COMMANDS_INCLUDED

stock Legacy_OnPlayerCommandText(playerid, cmdtext[])
{
    if (!gPlayerLoggedIn[playerid])
    {
        SendClientMessage(playerid, COLOR_RED, "Сначала авторизуйтесь.");
        return 1;
    }

    if (!strcmp(cmdtext, "/help", true))
    {
        SendClientMessage(playerid, COLOR_RED, "========== LEGACY RP | COMMANDS ==========");
        SendClientMessage(playerid, COLOR_WHITE, "/help /stats /spawn /me /do /b");
        SendClientMessage(playerid, COLOR_GREY, "Обычный чат локальный, радиус 25 метров.");
        return 1;
    }

    if (!strcmp(cmdtext, "/stats", true))
    {
        new message[128], name[MAX_PLAYER_NAME + 1];
        GetPlayerName(playerid, name, sizeof(name));
        format(message, sizeof(message), "ID: %d | Nick: %s | Level: %d | Cash: $%d | Deaths: %d",
            playerid, name, gPlayerLevel[playerid], GetPlayerMoney(playerid), gPlayerDeaths[playerid]);
        SendClientMessage(playerid, COLOR_WHITE, message);
        return 1;
    }

    if (!strcmp(cmdtext, "/spawn", true))
    {
        SpawnPlayer(playerid);
        return 1;
    }

    if (!strcmp(cmdtext, "/me", true) || !strcmp(cmdtext, "/do", true) || !strcmp(cmdtext, "/b", true))
    {
        SendClientMessage(playerid, COLOR_GREY, "Использование: /me [текст], /do [текст], /b [текст]");
        return 1;
    }

    if (!strncmp(cmdtext, "/me ", 4, true))
    {
        if (strlen(cmdtext) <= 4) return 1;
        SendNearbyAction(playerid, cmdtext[4], COLOR_GREY);
        return 1;
    }

    if (!strncmp(cmdtext, "/do ", 4, true))
    {
        if (strlen(cmdtext) <= 4) return 1;
        new message[144];
        format(message, sizeof(message), "%s (( %s ))", cmdtext[4], GetPlayerNameSafe(playerid));
        SendLocalMessage(playerid, message, COLOR_GREEN, LEGACY_CHAT_DISTANCE);
        return 1;
    }

    if (!strncmp(cmdtext, "/b ", 3, true))
    {
        if (strlen(cmdtext) <= 3) return 1;
        new name[MAX_PLAYER_NAME + 1], message[144];
        GetPlayerName(playerid, name, sizeof(name));
        format(message, sizeof(message), "(( %s: %s ))", name, cmdtext[3]);
        SendLocalMessage(playerid, message, COLOR_GREY, LEGACY_CHAT_DISTANCE);
        return 1;
    }

    return 0;
}

stock GetPlayerNameSafe(playerid)
{
    new name[MAX_PLAYER_NAME + 1];
    GetPlayerName(playerid, name, sizeof(name));
    return name;
}
