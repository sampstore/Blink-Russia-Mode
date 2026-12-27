#if defined LEGACY_JOBS_INCLUDED
    #endinput
#endif
#define LEGACY_JOBS_INCLUDED

static const Float:gCourierRoutes[][3] =
{
    {1555.4, -1675.6, 16.2},
    {1812.6, -1738.5, 13.5},
    {1154.2, -1460.8, 15.8}
};

stock Jobs_ShowInfo(playerid)
{
    ShowPlayerDialog(playerid, DIALOG_JOB_INFO, DIALOG_STYLE_MSGBOX,
        "{D71920}Legacy RP | \208\192\193\206\210\192",
        "{FFFFFF}\202\211\208\220\197\208\209\202\192\223 \209\203\211\198\193\192\n\n\207\229\240\229\228\232\242\229 \234\238\236\239\235\229\234\242\251 \239\238 \243\234\224\231\224\237\237\251\236 \242\238\247\234\224\236.\n\199\224 \234\224\230\228\243\254 \228\238\241\242\224\226\234\243 \226\251 \239\238\235\243\247\224\229\242\229 \228\229\237\229\230\237\243\254 \226\251\239\235\224\242\243 \232 \238\239\251\242.\n\n{D71920}/job start {FFFFFF}- \237\224\247\224\242\252 \240\224\225\238\242\243.\n{D71920}/job stop {FFFFFF}- \231\224\226\229\240\248\232\242\252 \240\224\225\238\242\243.\n{D71920}/work {FFFFFF}- \239\238\234\224\231\224\242\252 \242\229\234\243\249\232\233 \236\224\240\248\240\243\242.",
        "\206\202", "");
    return 1;
}

stock Jobs_SetNextCheckpoint(playerid)
{
    if (gPlayerJobRoute[playerid] < 0 || gPlayerJobRoute[playerid] >= sizeof(gCourierRoutes))
        gPlayerJobRoute[playerid] = 0;

    SetPlayerCheckpoint(playerid,
        gCourierRoutes[gPlayerJobRoute[playerid]][0],
        gCourierRoutes[gPlayerJobRoute[playerid]][1],
        gCourierRoutes[gPlayerJobRoute[playerid]][2], 4.0);
    return 1;
}

stock Jobs_StartCourier(playerid)
{
    if (gPlayerJobWorking[playerid])
    {
        SendClientMessage(playerid, COLOR_YELLOW, "\194\251 \243\230\229 \226\251\239\238\235\237\255\229\242\229 \231\224\228\224\237\232\229.");
        return 0;
    }

    if (!IsPlayerInRangeOfPoint(playerid, 8.0, JOB_CENTER_X, JOB_CENTER_Y, JOB_CENTER_Z))
    {
        SendClientMessage(playerid, COLOR_RED, "\207\238\228\238\233\228\232\242\229 \234 \246\229\237\242\240\243 \240\224\225\238\242\251.");
        return 0;
    }

    gPlayerJob[playerid] = JOB_COURIER;
    gPlayerJobWorking[playerid] = 1;
    gPlayerJobRoute[playerid] = 0;
    Jobs_SetNextCheckpoint(playerid);
    SavePlayerCharacter(playerid);
    SendClientMessage(playerid, COLOR_GREEN, "\194\251 \237\224\247\224\235\232 \240\224\225\238\242\243 \234\243\240\252\229\240\238\236.");
    return 1;
}

stock Jobs_Stop(playerid)
{
    if (!gPlayerJobWorking[playerid])
    {
        SendClientMessage(playerid, COLOR_YELLOW, "\194\251 \241\229\233\247\224\241 \237\229 \240\224\225\238\242\224\229\242\229.");
        return 0;
    }

    gPlayerJobWorking[playerid] = 0;
    DisablePlayerCheckpoint(playerid);
    SavePlayerCharacter(playerid);
    SendClientMessage(playerid, COLOR_YELLOW, "\194\251 \231\224\226\229\240\248\232\235\232 \240\224\225\238\247\243\254 \241\236\229\237\243.");
    return 1;
}

stock Jobs_OnPlayerEnterCheckpoint(playerid)
{
    if (!gPlayerLoggedIn[playerid] || !gPlayerJobWorking[playerid]
        || gPlayerJob[playerid] != JOB_COURIER)
        return 0;

    DisablePlayerCheckpoint(playerid);
    new reward = 250 + (gPlayerJobRank[playerid] * 25);

    if (GetPlayerMoney(playerid) <= LEGACY_MAX_MONEY - reward)
    {
        GivePlayerMoney(playerid, reward);
        gPlayerJobXP[playerid]++;
        if (gPlayerJobXP[playerid] >= (gPlayerJobRank[playerid] * 5))
        {
            gPlayerJobXP[playerid] = 0;
            gPlayerJobRank[playerid]++;
            SendClientMessage(playerid, COLOR_GREEN, "\194\251 \239\238\226\251\241\232\235\232 \240\229\233\242\232\237\227 \234\243\240\252\229\240\224!");
        }
    }

    gPlayerJobRoute[playerid]++;
    if (gPlayerJobRoute[playerid] >= sizeof(gCourierRoutes))
        gPlayerJobRoute[playerid] = 0;

    Jobs_SetNextCheckpoint(playerid);
    UpdatePlayerHud(playerid);
    SavePlayerCharacter(playerid);
    SendClientMessage(playerid, COLOR_GREEN, "\196\238\241\242\224\226\234\224 \231\224\226\229\240\248\229\237\224. \194\251 \239\238\235\243\247\232\235\232 \226\251\239\235\224\242\243.");
    return 1;
}
