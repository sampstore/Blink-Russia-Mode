#if defined LEGACY_ECONOMY_INCLUDED
    #endinput
#endif
#define LEGACY_ECONOMY_INCLUDED

new gEconomyPaydayTimer = -1;

forward Economy_PaydayTick();

stock Economy_ShowBalance(playerid)
{
    new text[192];
    format(text, sizeof(text),
        "{FFFFFF}\205\224\235\232\247\237\251\229: {55CC55}$%d\n{FFFFFF}\193\224\237\234: {55CC55}$%d\n\n{AFAFAF}\204\229\237\254 \226\251\239\235\224\242\251: $%d",
        GetPlayerMoney(playerid), gPlayerBankMoney[playerid], PAYDAY_BASE_SALARY);
    ShowPlayerDialog(playerid, DIALOG_HELP, DIALOG_STYLE_MSGBOX,
        "{D71920}Legacy RP | \212\200\205\192\205\209\219", text, "\206\202", "");
    return 1;
}

public Economy_PaydayTick()
{
    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
    {
        if (!IsPlayerConnected(playerid) || !gPlayerLoggedIn[playerid]) continue;

        new salary = PAYDAY_BASE_SALARY;
        if (gPlayerJob[playerid] == JOB_COURIER)
            salary += (gPlayerJobRank[playerid] * 50);

        if (GetPlayerMoney(playerid) <= LEGACY_MAX_MONEY - salary)
        {
            GivePlayerMoney(playerid, salary);
            SendClientMessage(playerid, COLOR_GREEN, "\194\251 \239\238\235\243\247\232\235\232 \231\224\240\239\235\224\242\243.");
        }
        else
        {
            SendClientMessage(playerid, COLOR_RED, "\207\240\229\228\229\235 \237\224\235\232\247\237\251\245 \228\229\237\229\227 \228\238\241\242\232\227\237\243.");
        }

        UpdatePlayerHud(playerid);
        SavePlayerCharacter(playerid);
    }
    return 1;
}
