#if defined LEGACY_COMMANDS_INCLUDED
    #endinput
#endif
#define LEGACY_COMMANDS_INCLUDED

stock Legacy_ShowHelpDialog(playerid)
{
    new text[1024];
    format(text, sizeof(text),
        "{FFFFFF}\206\209\205\206\194\205\219\197 \202\206\204\192\205\196\219\n\n{D71920}/me [text] {FFFFFF}- RP-\228\229\233\241\242\226\232\229\n{D71920}/do [text] {FFFFFF}- RP-\238\239\232\241\224\237\232\229\n{D71920}/b [text] {FFFFFF}- OOC-\247\224\242\n{D71920}/low [text] {FFFFFF}- \242\232\245\232\233 \247\224\242\n{D71920}/s [text] {FFFFFF}- \234\240\232\234\n{D71920}/w [id] [text] {FFFFFF}- \248\184\239\238\242\n{D71920}/stats {FFFFFF}- \241\242\224\242\232\241\242\232\234\224\n{D71920}/spawn {FFFFFF}- \236\229\241\242\238 \239\238\255\226\235\229\237\232\255\n{D71920}/balance {FFFFFF}- \225\224\235\224\237\241\n{D71920}/deposit [sum] {FFFFFF}- \239\238\239\238\235\237\232\242\252 \225\224\237\234\n{D71920}/withdraw [sum] {FFFFFF}- \241\237\255\242\252 \241\238 \241\247\184\242\224\n{D71920}/pay [id] [sum] {FFFFFF}- \239\229\240\229\226\238\228\n{D71920}/job {FFFFFF}- \232\237\244\238 \238 \240\224\225\238\242\229\n{D71920}/job start|stop {FFFFFF}- \243\239\240\224\226\235\229\237\232\229 \240\224\225\238\242\238\233\n{D71920}/work {FFFFFF}- \242\229\234\243\249\232\233 \236\224\240\248\240\243\242\n{D71920}/help, /mm {FFFFFF}- \241\239\240\224\226\234\224\n\n{AFAFAF}\192\228\236\232\237-\234\238\236\224\237\228\251: /a, /setmoney, /setadmin, /goto, /gethere");
    ShowPlayerDialog(playerid, DIALOG_HELP, DIALOG_STYLE_MSGBOX,
        "{D71920}Legacy RP | \209\239\240\224\226\234\224", text, "\199\224\234\240\238\242\252", "");
    return 1;
}

stock Legacy_IsCommandPlayerReady(playerid)
{
    if (!gPlayerLoggedIn[playerid])
    {
        if (gPlayerMenuMode[playerid] == MENU_MODE_NONE)
            Auth_ShowCheckingMenu(playerid);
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

cmd:mm(playerid, params[])
{
    #pragma unused params
    if (!Legacy_IsCommandPlayerReady(playerid)) return 1;
    return Legacy_ShowHelpDialog(playerid);
}

cmd:stats(playerid, params[])
{
    #pragma unused params
    if (!Legacy_IsCommandPlayerReady(playerid)) return 1;

    new message[256], name[MAX_PLAYER_NAME + 1];
    GetPlayerName(playerid, name, sizeof(name));
    format(message, sizeof(message),
        "{FFFFFF}\200\227\240\238\234: {D71920}%s\n{FFFFFF}ID: %d\n\211\240\238\226\229\237\252: %d\n\196\229\237\252\227\232: $%d\n\193\224\237\234: $%d\n\209\236\229\240\242\232: %d\n\208\224\225\238\242\224: %d | \208\224\237\227: %d | XP: %d\n\192\228\236\232\237-\243\240\238\226\229\237\252: %d",
        name, playerid, gPlayerLevel[playerid], GetPlayerMoney(playerid),
        gPlayerBankMoney[playerid], gPlayerDeaths[playerid], gPlayerJob[playerid],
        gPlayerJobRank[playerid], gPlayerJobXP[playerid], gPlayerAdmin[playerid]);
    ShowPlayerDialog(playerid, DIALOG_HELP, DIALOG_STYLE_MSGBOX,
        "{D71920}Legacy RP | \209\242\224\242\232\241\242\232\234\224", message, "\199\224\234\240\238\242\252", "");
    return 1;
}

cmd:spawn(playerid, params[])
{
    #pragma unused params
    if (!Legacy_IsCommandPlayerReady(playerid)) return 1;
    Auth_ShowSpawnMenu(playerid);
    return 1;
}

cmd:me(playerid, params[])
{
    if (!Legacy_IsCommandPlayerReady(playerid)) return 1;
    if (isnull(params))
    {
        SendClientMessage(playerid, COLOR_YELLOW, "Use: /me [action]");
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
        SendClientMessage(playerid, COLOR_YELLOW, "Use: /do [description]");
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
        SendClientMessage(playerid, COLOR_YELLOW, "Use: /b [message]");
        return 1;
    }
    new name[MAX_PLAYER_NAME + 1], message[144];
    GetPlayerName(playerid, name, sizeof(name));
    format(message, sizeof(message), "(( %s: %s ))", name, params);
    SendLocalMessage(playerid, message, COLOR_GREY, LEGACY_CHAT_DISTANCE);
    return 1;
}

cmd:low(playerid, params[])
{
    if (!Legacy_IsCommandPlayerReady(playerid)) return 1;
    if (isnull(params))
    {
        SendClientMessage(playerid, COLOR_YELLOW, "Use: /low [message]");
        return 1;
    }
    new name[MAX_PLAYER_NAME + 1], message[144];
    GetPlayerName(playerid, name, sizeof(name));
    format(message, sizeof(message), "%s whispers: %s", name, params);
    SendLocalMessage(playerid, message, COLOR_CHAT, 5.0);
    return 1;
}

cmd:s(playerid, params[])
{
    if (!Legacy_IsCommandPlayerReady(playerid)) return 1;
    if (isnull(params))
    {
        SendClientMessage(playerid, COLOR_YELLOW, "Use: /s [message]");
        return 1;
    }
    new name[MAX_PLAYER_NAME + 1], message[144];
    GetPlayerName(playerid, name, sizeof(name));
    format(message, sizeof(message), "%s shouts: %s!", name, params);
    SendLocalMessage(playerid, message, COLOR_CHAT, 60.0);
    return 1;
}

cmd:w(playerid, params[])
{
    if (!Legacy_IsCommandPlayerReady(playerid)) return 1;
    new targetid, messageText[96];
    if (sscanf(params, "us[96]", targetid, messageText)
        || !IsPlayerConnected(targetid) || !gPlayerLoggedIn[targetid]
        || GetPlayerInterior(targetid) != GetPlayerInterior(playerid)
        || GetPlayerVirtualWorld(targetid) != GetPlayerVirtualWorld(playerid))
    {
        SendClientMessage(playerid, COLOR_YELLOW, "Use: /w [playerid] [message]");
        return 1;
    }

    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    if (!IsPlayerInRangeOfPoint(targetid, 5.0, x, y, z))
    {
        SendClientMessage(playerid, COLOR_RED, "Player is too far away.");
        return 1;
    }

    new senderName[MAX_PLAYER_NAME + 1], targetName[MAX_PLAYER_NAME + 1], output[144];
    GetPlayerName(playerid, senderName, sizeof(senderName));
    GetPlayerName(targetid, targetName, sizeof(targetName));
    format(output, sizeof(output), "You whisper to %s: %s", targetName, messageText);
    SendClientMessage(playerid, COLOR_GREY, output);
    format(output, sizeof(output), "%s whispers: %s", senderName, messageText);
    SendClientMessage(targetid, COLOR_GREY, output);
    return 1;
}

cmd:balance(playerid, params[])
{
    #pragma unused params
    if (!Legacy_IsCommandPlayerReady(playerid)) return 1;
    return Economy_ShowBalance(playerid);
}

cmd:deposit(playerid, params[])
{
    if (!Legacy_IsCommandPlayerReady(playerid)) return 1;
    new amount;
    if (sscanf(params, "i", amount) || amount <= 0 || amount > LEGACY_MAX_MONEY)
    {
        SendClientMessage(playerid, COLOR_YELLOW, "Use: /deposit [amount]");
        return 1;
    }
    new cash = GetPlayerMoney(playerid);
    if (amount > cash || gPlayerBankMoney[playerid] > LEGACY_MAX_MONEY - amount)
    {
        SendClientMessage(playerid, COLOR_RED, "Not enough cash or bank balance limit reached.");
        return 1;
    }
    ResetPlayerMoney(playerid);
    GivePlayerMoney(playerid, cash - amount);
    gPlayerBankMoney[playerid] += amount;
    SavePlayerCharacter(playerid);
    UpdatePlayerHud(playerid);
    SendClientMessage(playerid, COLOR_GREEN, "Deposit completed.");
    return 1;
}

cmd:withdraw(playerid, params[])
{
    if (!Legacy_IsCommandPlayerReady(playerid)) return 1;
    new amount;
    if (sscanf(params, "i", amount) || amount <= 0 || amount > LEGACY_MAX_MONEY)
    {
        SendClientMessage(playerid, COLOR_YELLOW, "Use: /withdraw [amount]");
        return 1;
    }
    if (amount > gPlayerBankMoney[playerid]
        || GetPlayerMoney(playerid) > LEGACY_MAX_MONEY - amount)
    {
        SendClientMessage(playerid, COLOR_RED, "Not enough bank funds or cash limit reached.");
        return 1;
    }
    gPlayerBankMoney[playerid] -= amount;
    GivePlayerMoney(playerid, amount);
    SavePlayerCharacter(playerid);
    UpdatePlayerHud(playerid);
    SendClientMessage(playerid, COLOR_GREEN, "Withdrawal completed.");
    return 1;
}

cmd:pay(playerid, params[])
{
    if (!Legacy_IsCommandPlayerReady(playerid)) return 1;
    new targetid, amount;
    if (sscanf(params, "ui", targetid, amount)
        || !IsPlayerConnected(targetid) || !gPlayerLoggedIn[targetid]
        || targetid == playerid || amount <= 0 || amount > LEGACY_MAX_MONEY)
    {
        SendClientMessage(playerid, COLOR_YELLOW, "Use: /pay [playerid] [amount]");
        return 1;
    }
    if (GetPlayerInterior(targetid) != GetPlayerInterior(playerid)
        || GetPlayerVirtualWorld(targetid) != GetPlayerVirtualWorld(playerid))
    {
        SendClientMessage(playerid, COLOR_RED, "Player is not nearby.");
        return 1;
    }

    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    if (!IsPlayerInRangeOfPoint(targetid, 5.0, x, y, z))
    {
        SendClientMessage(playerid, COLOR_RED, "Player is too far away.");
        return 1;
    }
    if (amount > GetPlayerMoney(playerid)
        || GetPlayerMoney(targetid) > LEGACY_MAX_MONEY - amount)
    {
        SendClientMessage(playerid, COLOR_RED, "Not enough cash or recipient limit reached.");
        return 1;
    }

    new senderCash = GetPlayerMoney(playerid) - amount;
    ResetPlayerMoney(playerid);
    GivePlayerMoney(playerid, senderCash);
    GivePlayerMoney(targetid, amount);
    SavePlayerCharacter(playerid);
    SavePlayerCharacter(targetid);

    new senderName[MAX_PLAYER_NAME + 1], targetName[MAX_PLAYER_NAME + 1], message[144];
    GetPlayerName(playerid, senderName, sizeof(senderName));
    GetPlayerName(targetid, targetName, sizeof(targetName));
    format(message, sizeof(message), "You gave $%d to %s.", amount, targetName);
    SendClientMessage(playerid, COLOR_GREEN, message);
    format(message, sizeof(message), "%s gave you $%d.", senderName, amount);
    SendClientMessage(targetid, COLOR_GREEN, message);
    UpdatePlayerHud(playerid);
    UpdatePlayerHud(targetid);
    return 1;
}

cmd:job(playerid, params[])
{
    if (!Legacy_IsCommandPlayerReady(playerid)) return 1;
    if (isnull(params))
    {
        Jobs_ShowInfo(playerid);
        return 1;
    }
    if (!strcmp(params, "start", true))
    {
        Jobs_StartCourier(playerid);
        return 1;
    }
    if (!strcmp(params, "stop", true))
    {
        Jobs_Stop(playerid);
        return 1;
    }
    if (!strcmp(params, "info", true))
    {
        Jobs_ShowInfo(playerid);
        return 1;
    }
    SendClientMessage(playerid, COLOR_YELLOW, "Use: /job [start/stop/info]");
    return 1;
}

cmd:work(playerid, params[])
{
    #pragma unused params
    if (!Legacy_IsCommandPlayerReady(playerid)) return 1;
    if (gPlayerJobWorking[playerid])
    {
        Jobs_SetNextCheckpoint(playerid);
        SendClientMessage(playerid, COLOR_YELLOW, "Your current delivery checkpoint has been marked.");
    }
    else SendClientMessage(playerid, COLOR_RED, "You are not on a job. Use /job start at the job center.");
    return 1;
}

public OnPlayerCommandPerformed(playerid, cmd[], params[], result, flags)
{
    #pragma unused cmd, params, flags
    if (!gPlayerLoggedIn[playerid]) return 0;
    if (result == -1)
    {
        ShowPlayerDialog(playerid, DIALOG_UNKNOWN_COMMAND, DIALOG_STYLE_MSGBOX,
            "{D71920}Legacy RP | \202\238\236\224\237\228\224 \237\229 \237\224\233\228\229\237\224",
            "\210\224\234\238\233 \234\238\236\224\237\228\251 \237\229 \241\243\249\229\241\242\226\243\229\242. \207\238\241\236\238\242\240\232 /mm>2",
            "\209\239\232\241\238\234 \234\238\236\224\237\228", "\199\224\234\240\238\242\252");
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
    if (dialogid == DIALOG_JOB_INFO) return 1;
    return 0;
}
