#if defined LEGACY_CHAT_INCLUDED
    #endinput
#endif
#define LEGACY_CHAT_INCLUDED

stock SendLocalMessage(playerid, const message[], color, Float:distance)
{
    new Float:x, Float:y, Float:z;
    new playerInterior = GetPlayerInterior(playerid);
    new playerWorld = GetPlayerVirtualWorld(playerid);
    GetPlayerPos(playerid, x, y, z);
    for (new targetid = 0; targetid < MAX_PLAYERS; targetid++)
    {
        if (!IsPlayerConnected(targetid) || !gPlayerLoggedIn[targetid]) continue;
        if (GetPlayerInterior(targetid) != playerInterior) continue;
        if (GetPlayerVirtualWorld(targetid) != playerWorld) continue;
        if (IsPlayerInRangeOfPoint(targetid, distance, x, y, z))
            SendClientMessage(targetid, color, message);
    }
    return 1;
}

stock SendNearbyAction(playerid, const action[], color)
{
    new name[MAX_PLAYER_NAME + 1], message[144];
    GetPlayerName(playerid, name, sizeof(name));
    format(message, sizeof(message), "* %s %s", name, action);
    SendLocalMessage(playerid, message, color, LEGACY_CHAT_DISTANCE);
    return 1;
}

stock SendAdminMessage(const message[], color)
{
    for (new targetid = 0; targetid < MAX_PLAYERS; targetid++)
    {
        if (IsPlayerConnected(targetid) && gPlayerLoggedIn[targetid] && gPlayerAdmin[targetid] > 0)
            SendClientMessage(targetid, color, message);
    }
    return 1;
}
