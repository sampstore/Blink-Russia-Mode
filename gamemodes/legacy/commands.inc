#if defined LEGACY_COMMANDS_INCLUDED
    #endinput
#endif
#define LEGACY_COMMANDS_INCLUDED

stock Legacy_ShowHelpDialog(playerid)
{
    ShowPlayerDialog(playerid, DIALOG_HELP, DIALOG_STYLE_MSGBOX,
        "{D71920}Legacy RP | Справка",
        "{FFFFFF}ОСНОВНЫЕ КОМАНДЫ\n\n"
        "{D71920}/me [действие] {FFFFFF}- описать действие персонажа\n"
        "{D71920}/do [описание] {FFFFFF}- описать ситуацию вокруг\n"
        "{D71920}/b [сообщение] {FFFFFF}- OOC-чат поблизости\n"
        "{D71920}/stats {FFFFFF}- статистика персонажа\n"
        "{D71920}/spawn {FFFFFF}- возродиться\n"
        "{D71920}/help {FFFFFF}- открыть эту справку\n\n"
        "{AFAFAF}Неизвестные команды не отправляются в общий чат.",
        "Закрыть", "");
    return 1;
}

stock Legacy_IsCommandPlayerReady(playerid)
{
    if (!gPlayerLoggedIn[playerid])
    {
        ShowPlayerDialog(playerid, DIALOG_LOGIN, DIALOG_STYLE_PASSWORD,
            "{D71920}Legacy RP | Авторизация",
            "Для использования команд сначала войдите в аккаунт:",
            "Войти", "Выход");
        return 0;
    }
    return 1;
}

cmd:help(playerid, params[])
{
    #pragma unused params
    if (!Legacy_IsCommandPlayerReady(playerid)) return 1;
    return Legacy_ShowHelpDialog(playerid);
}

cmd:stats(playerid, params[])
{
    #pragma unused params
    if (!Legacy_IsCommandPlayerReady(playerid)) return 1;

    new message[192], name[MAX_PLAYER_NAME + 1];
    GetPlayerName(playerid, name, sizeof(name));
    format(message, sizeof(message),
        "{FFFFFF}Игрок: {D71920}%s\n{FFFFFF}ID: %d\nУровень: %d\nДеньги: $%d\nСмерти: %d",
        name, playerid, gPlayerLevel[playerid], GetPlayerMoney(playerid), gPlayerDeaths[playerid]);
    ShowPlayerDialog(playerid, DIALOG_HELP, DIALOG_STYLE_MSGBOX,
        "{D71920}Legacy RP | Статистика", message, "Закрыть", "");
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
        ShowPlayerDialog(playerid, DIALOG_HELP, DIALOG_STYLE_MSGBOX,
            "{D71920}Legacy RP | Использование команды",
            "Формат: /me [действие персонажа]",
            "Закрыть", "");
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
        ShowPlayerDialog(playerid, DIALOG_HELP, DIALOG_STYLE_MSGBOX,
            "{D71920}Legacy RP | Использование команды",
            "Формат: /do [описание ситуации]",
            "Закрыть", "");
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
        ShowPlayerDialog(playerid, DIALOG_HELP, DIALOG_STYLE_MSGBOX,
            "{D71920}Legacy RP | Использование команды",
            "Формат: /b [сообщение]",
            "Закрыть", "");
        return 1;
    }

    new name[MAX_PLAYER_NAME + 1], message[144];
    GetPlayerName(playerid, name, sizeof(name));
    format(message, sizeof(message), "(( %s: %s ))", name, params);
    SendLocalMessage(playerid, message, COLOR_GREY, LEGACY_CHAT_DISTANCE);
    return 1;
}

public OnPlayerCommandPerformed(playerid, cmd[], params[], result, flags)
{
    #pragma unused cmd, params, flags
    if (result == -1)
    {
        ShowPlayerDialog(playerid, DIALOG_UNKNOWN_COMMAND, DIALOG_STYLE_MSGBOX,
            "{D71920}Legacy RP | Команда не найдена",
            "Такой команды не существует.\n\nОткройте справочник, чтобы посмотреть доступные команды.",
            "Список команд", "Закрыть");
        return 0;
    }
    return 1;
}

stock Legacy_OnDialogResponse(playerid, dialogid, response)
{
    if (dialogid == DIALOG_UNKNOWN_COMMAND)
    {
        if (response) Legacy_ShowHelpDialog(playerid);
        return 1;
    }
    return 0;
}
