#if defined LEGACY_ADMIN_INCLUDED
    #endinput
#endif
#define LEGACY_ADMIN_INCLUDED

stock Admin_IsReady(playerid, requiredLevel)
{
    if (!gPlayerLoggedIn[playerid]) return 0;
    if (gPlayerAdmin[playerid] < requiredLevel)
    {
        SendClientMessage(playerid, COLOR_RED, "\211 \226\224\241 \237\229\228\238\241\242\224\242\238\247\237\238 \239\240\224\226.");
        return 0;
    }
    return 1;
}

cmd:a(playerid, params[])
{
    if (!Admin_IsReady(playerid, 1)) return 1;
    if (isnull(params))
    {
        SendClientMessage(playerid, COLOR_YELLOW, "Use: /a [message]");
        return 1;
    }
    new name[MAX_PLAYER_NAME + 1], message[144];
    GetPlayerName(playerid, name, sizeof(name));
    format(message, sizeof(message), "[ADMIN %d] %s: %s", gPlayerAdmin[playerid], name, params);
    SendAdminMessage(message, COLOR_ADMIN);
    return 1;
}

cmd:setmoney(playerid, params[])
{
    if (!Admin_IsReady(playerid, 3)) return 1;
    new targetid, amount;
    if (sscanf(params, "ui", targetid, amount))
    {
        SendClientMessage(playerid, COLOR_YELLOW, "Use: /setmoney [playerid] [amount]");
        return 1;
    }
    if (!IsPlayerConnected(targetid) || !gPlayerLoggedIn[targetid]
        || amount < 0 || amount > LEGACY_MAX_MONEY)
    {
        SendClientMessage(playerid, COLOR_RED, "Invalid player or money amount.");
        return 1;
    }

    ResetPlayerMoney(targetid);
    GivePlayerMoney(targetid, amount);
    SavePlayerCharacter(targetid);

    new targetName[MAX_PLAYER_NAME + 1], message[128];
    GetPlayerName(targetid, targetName, sizeof(targetName));
    format(message, sizeof(message), "Admin set %s's cash to $%d.", targetName, amount);
    SendAdminMessage(message, COLOR_ADMIN);
    UpdatePlayerHud(targetid);
    return 1;
}

cmd:setadmin(playerid, params[])
{
    if (!Admin_IsReady(playerid, 5)) return 1;
    new targetid, level;
    if (sscanf(params, "ui", targetid, level))
    {
        SendClientMessage(playerid, COLOR_YELLOW, "Use: /setadmin [playerid] [0-5]");
        return 1;
    }
    if (!IsPlayerConnected(targetid) || !gPlayerLoggedIn[targetid]
        || gPlayerAccountId[targetid] <= 0 || level < 0 || level > 5)
    {
        SendClientMessage(playerid, COLOR_RED, "Invalid player or admin level.");
        return 1;
    }

    gPlayerAdmin[targetid] = level;
    new query[128];
    mysql_format(g_SQL, query, sizeof(query),
        "UPDATE accounts SET admin_level=%d WHERE id=%d", level, gPlayerAccountId[targetid]);
    mysql_tquery(g_SQL, query);

    new message[128];
    format(message, sizeof(message), "Admin level for player ID %d changed to %d.", targetid, level);
    SendAdminMessage(message, COLOR_ADMIN);
    return 1;
}

cmd:goto(playerid, params[])
{
    if (!Admin_IsReady(playerid, 2)) return 1;
    new targetid;
    if (sscanf(params, "u", targetid) || !IsPlayerConnected(targetid) || !gPlayerLoggedIn[targetid])
    {
        SendClientMessage(playerid, COLOR_YELLOW, "Use: /goto [playerid]");
        return 1;
    }
    new Float:x, Float:y, Float:z;
    GetPlayerPos(targetid, x, y, z);
    SetPlayerInterior(playerid, GetPlayerInterior(targetid));
    SetPlayerVirtualWorld(playerid, GetPlayerVirtualWorld(targetid));
    SetPlayerPos(playerid, x + 1.0, y, z);
    return 1;
}

cmd:gethere(playerid, params[])
{
    if (!Admin_IsReady(playerid, 2)) return 1;
    new targetid;
    if (sscanf(params, "u", targetid) || !IsPlayerConnected(targetid) || !gPlayerLoggedIn[targetid])
    {
        SendClientMessage(playerid, COLOR_YELLOW, "Use: /gethere [playerid]");
        return 1;
    }
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    SetPlayerInterior(targetid, GetPlayerInterior(playerid));
    SetPlayerVirtualWorld(targetid, GetPlayerVirtualWorld(playerid));
    SetPlayerPos(targetid, x + 1.0, y, z);
    return 1;
}
