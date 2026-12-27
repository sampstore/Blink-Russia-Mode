#if defined LEGACY_COMMANDS_INCLUDED
    #endinput
#endif
#define LEGACY_COMMANDS_INCLUDED

stock Legacy_ShowHelpDialog(playerid)
{
    ShowPlayerDialog(playerid, DIALOG_HELP, DIALOG_STYLE_MSGBOX,
        "{D71920}Legacy RP | \209\239\240\224\226\234\224",
        "{FFFFFF}\206\209\205\206\194\205\219\197 \202\206\204\192\205\196\219\n\n{D71920}/me [\228\229\233\241\242\226\232\229] {FFFFFF}- \238\239\232\241\224\242\252 \228\229\233\241\242\226\232\229 \239\229\240\241\238\237\224\230\224\n{D71920}/do [\238\239\232\241\224\237\232\229] {FFFFFF}- \238\239\232\241\224\242\252 \241\232\242\243\224\246\232\254 \226\238\234\240\243\227\n{D71920}/b [\241\238\238\225\249\229\237\232\229] {FFFFFF}- OOC-\247\224\242 \239\238\225\235\232\231\238\241\242\232\n{D71920}/stats {FFFFFF}- \241\242\224\242\232\241\242\232\234\224 \239\229\240\241\238\237\224\230\224\n{D71920}/spawn {FFFFFF}- \226\238\231\240\238\228\232\242\252\241\255\n{D71920}/help {FFFFFF}- \238\242\234\240\251\242\252 \253\242\243 \241\239\240\224\226\234\243\n\n{AFAFAF}\205\229\232\231\226\229\241\242\237\251\229 \234\238\236\224\237\228\251 \237\229 \238\242\239\240\224\226\235\255\254\242\241\255 \226 \238\225\249\232\233 \247\224\242.",
        "\199\224\234\240\251\242\252", "");
    return 1;
}

stock Legacy_IsCommandPlayerReady(playerid)
{
    if (!gPlayerLoggedIn[playerid])
    {
        ShowPlayerDialog(playerid, DIALOG_LOGIN, DIALOG_STYLE_PASSWORD,
            "{D71920}Legacy RP | \192\226\242\238\240\232\231\224\246\232\255",
            "\196\235\255 \232\241\239\238\235\252\231\238\226\224\237\232\255 \234\238\236\224\237\228 \241\237\224\247\224\235\224 \226\238\233\228\232\242\229 \226 \224\234\234\224\243\237\242:",
            "\194\238\233\242\232", "\194\251\245\238\228");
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
        "{FFFFFF}\200\227\240\238\234: {D71920}%s\n{FFFFFF}ID: %d\n\211\240\238\226\229\237\252: %d\n\196\229\237\252\227\232: $%d\n\209\236\229\240\242\232: %d",
        name, playerid, gPlayerLevel[playerid], GetPlayerMoney(playerid), gPlayerDeaths[playerid]);
    ShowPlayerDialog(playerid, DIALOG_HELP, DIALOG_STYLE_MSGBOX,
        "{D71920}Legacy RP | \209\242\224\242\232\241\242\232\234\224", message, "\199\224\234\240\251\242\252", "");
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
            "{D71920}Legacy RP | \200\241\239\238\235\252\231\238\226\224\237\232\229 \234\238\236\224\237\228\251",
            "\212\238\240\236\224\242: /me [\228\229\233\241\242\226\232\229 \239\229\240\241\238\237\224\230\224]",
            "\199\224\234\240\251\242\252", "");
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
            "{D71920}Legacy RP | \200\241\239\238\235\252\231\238\226\224\237\232\229 \234\238\236\224\237\228\251",
            "\212\238\240\236\224\242: /do [\238\239\232\241\224\237\232\229 \241\232\242\243\224\246\232\232]",
            "\199\224\234\240\251\242\252", "");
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
            "{D71920}Legacy RP | \200\241\239\238\235\252\231\238\226\224\237\232\229 \234\238\236\224\237\228\251",
            "\212\238\240\236\224\242: /b [\241\238\238\225\249\229\237\232\229]",
            "\199\224\234\240\251\242\252", "");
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
            "{D71920}Legacy RP | \202\238\236\224\237\228\224 \237\229 \237\224\233\228\229\237\224",
            "\210\224\234\238\233 \234\238\236\224\237\228\251 \237\229 \241\243\249\229\241\242\226\243\229\242.\n\n\206\242\234\240\238\233\242\229 \241\239\240\224\226\238\247\237\232\234, \247\242\238\225\251 \239\238\241\236\238\242\240\229\242\252 \228\238\241\242\243\239\237\251\229 \234\238\236\224\237\228\251.",
            "\209\239\232\241\238\234 \234\238\236\224\237\228", "\199\224\234\240\251\242\252");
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
