#if defined LEGACY_COMMANDS_INCLUDED
    #endinput
#endif
#define LEGACY_COMMANDS_INCLUDED

stock Legacy_IsCommandPlayerReady(playerid)
{
    if (!gPlayerLoggedIn[playerid])
    {
        SendClientMessage(playerid, COLOR_RED, "Сначала авторизуйтесь.");
        return 0;
    }
    return 1;
}

cmd:help(playerid, params[])
{
    #pragma unused params
    if (!Legacy_IsCommandPlayerReady(playerid)) return 1;

    SendClientMessage(playerid, COLOR_RED, "========== LEGACY RP | COMMANDS ==========");
    SendClientMessage(playerid, COLOR_WHITE, "/help /stats /spawn /me /do /b");
    SendClientMessage(playerid, COLOR_GREY, "Обычный чат локальный, радиус 25 метров.");
    return 1;
}

cmd:stats(playerid, params[])
{
    #pragma unused params
    if (!Legacy_IsCommandPlayerReady(playerid)) return 1;

    new message[128], name[MAX_PLAYER_NAME + 1];
    GetPlayerName(playerid, name, sizeof(name));
    format(message, sizeof(message), "ID: %d | Nick: %s | Level: %d | Cash: $%d | Deaths: %d",
        playerid, name, gPlayerLevel[playerid], GetPlayerMoney(playerid), gPlayerDeaths[playerid]);
    SendClientMessage(playerid, COLOR_WHITE, message);
    return 1;
}

cmd:spawn(playerid, params[])
{
    #pragma unused params
    if (!Legacy_IsCommandPlayerReady(playerid)) return 1;

    SpawnPlayer(playerid);
    return 1;
}

cmd:me(playerid, params[])
{
    if (!Legacy_IsCommandPlayerReady(playerid)) return 1;
    if (isnull(params))
    {
        SendClientMessage(playerid, COLOR_GREY, "Использование: /me [действие]");
        return 1;
    }

    SendNearbyAction(playerid, params, COLOR_GREY);
    return 1;
}

cmd:do(playerid, params[])
{
    if (!Legacy_IsCommandPlayerReady(playerid)) return 1;
    if (isnull(params))
    {
        SendClientMessage(playerid, COLOR_GREY, "Использование: /do [описание ситуации]");
        return 1;
    }

    new name[MAX_PLAYER_NAME + 1], message[144];
    GetPlayerName(playerid, name, sizeof(name));
    format(message, sizeof(message), "%s (( %s ))", params, name);
    SendLocalMessage(playerid, message, COLOR_GREEN, LEGACY_CHAT_DISTANCE);
    return 1;
}

cmd:b(playerid, params[])
{
    if (!Legacy_IsCommandPlayerReady(playerid)) return 1;
    if (isnull(params))
    {
        SendClientMessage(playerid, COLOR_GREY, "Использование: /b [сообщение]");
        return 1;
    }

    new name[MAX_PLAYER_NAME + 1], message[144];
    GetPlayerName(playerid, name, sizeof(name));
    format(message, sizeof(message), "(( %s: %s ))", name, params);
    SendLocalMessage(playerid, message, COLOR_GREY, LEGACY_CHAT_DISTANCE);
    return 1;
}
