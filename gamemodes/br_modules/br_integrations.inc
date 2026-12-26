#if defined _BLINK_BR_INTEGRATIONS_INC
    #endinput
#endif
#define _BLINK_BR_INTEGRATIONS_INC

/* -------------------------------------------------------------------------
 * Blink Russia integration layer.
 * This file binds the feature modules to the SA-MP lifecycle callbacks,
 * command parser, dialog router, PlayerTextDraw callbacks and server timers.
 * Keep feature code in the dedicated modules; keep callback ownership here.
 * ------------------------------------------------------------------------- */

#define BR_INTEGRATED_UI_INTERVAL          (1000)
#define BR_INTEGRATED_LAW_INTERVAL         (1000)
#define BR_INTEGRATED_MILEAGE_INTERVAL     (10000)
#define BR_INTEGRATED_SECURITY_INTERVAL    (15000)
#define BR_INTEGRATED_SALARY_INTERVAL      (60000)

new gBRIntegratedLastDriveTick[MAX_PLAYERS];

forward BR_IntegratedSecond();
forward BR_IntegratedMileage();
forward BR_IntegratedSecurity();
forward BR_IntegratedSalary();
forward BR_IntegratedExamSecond();
forward BR_IntegratedDispatchSecond();

stock BR_IntegratedInit()
{
    BR_WorldInit();
    BR_JobInit();
    BR_LawInit();
    BR_BusinessManagerInit();
    BR_DrivingExamInit();

    SetTimer("BR_OnUISecond", BR_INTEGRATED_UI_INTERVAL, true);
    SetTimer("BR_IntegratedExamSecond", 1000, true);
    SetTimer("BR_IntegratedDispatchSecond", 1000, true);
    SetTimer("BR_IntegratedSecond", BR_INTEGRATED_LAW_INTERVAL, true);
    SetTimer("BR_IntegratedMileage", BR_INTEGRATED_MILEAGE_INTERVAL, true);
    SetTimer("BR_IntegratedSecurity", BR_INTEGRATED_SECURITY_INTERVAL, true);
    SetTimer("BR_IntegratedSalary", BR_INTEGRATED_SALARY_INTERVAL, true);

    print("[Blink Russia] Integrated gameplay modules initialized.");
    return 1;
}

public BR_IntegratedSecond()
{
    BR_LawOnSecond();
    return 1;
}

public BR_IntegratedMileage()
{
    BR_GarageRecordMileage();
    return 1;
}

public BR_IntegratedSecurity()
{
    BR_SecurityAuditAll();
    return 1;
}

public BR_IntegratedSalary()
{
    BR_FactionSalaryTick();
    return 1;
}

public BR_IntegratedExamSecond()
{
    BR_DrivingExamOnSecond();
    return 1;
}

public BR_IntegratedDispatchSecond()
{
    BR_DispatchOnSecond();
    return 1;
}

stock BR_IntegratedConnect(playerid)
{
    gBRIntegratedLastDriveTick[playerid] = 0;
    BR_UIOnConnect(playerid);
    BR_DashboardOnConnect(playerid);
    BR_ShopOnConnect(playerid);
    BR_SkillOnConnect(playerid);
    BR_AdminInitPlayer(playerid);
    BR_BankInitPlayer(playerid);
    BR_PhoneInitPlayer(playerid);
    BR_TradeInitPlayer(playerid);
    BR_CharacterOnConnect(playerid);
    BR_QuestInitPlayer(playerid);
    BR_GarageOnConnect(playerid);
    BR_InsuranceOnConnect(playerid);
    BR_WorldConnect(playerid);
    BR_JobOnConnect(playerid);
    BR_FactionInitPlayer(playerid);
    BR_LawOnConnect(playerid);
    BR_PropertyOnConnect(playerid);
    BR_HouseStorageOnConnect(playerid);
    BR_MarketOnConnect(playerid);
    BR_CraftOnConnect(playerid);
    BR_DrivingExamOnConnect(playerid);
    BR_DispatchOnConnect(playerid);
    BR_FishingOnConnect(playerid);
    BR_SecurityOnConnect(playerid);
    return 1;
}

stock BR_IntegratedLogin(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;

    BR_UIOnLoggedIn(playerid);
    BR_CharacterOnLogin(playerid);
    BR_SkillOnLogin(playerid);
    BR_GarageOnLogin(playerid);
    BR_PhoneOnLogin(playerid);
    BR_QuestLoad(playerid);
    BR_LawLoadPlayer(playerid);
    BR_BusinessConnect(playerid);
    BR_UIRefreshHUD(playerid);
    BR_UIRefreshIdentity(playerid);
    return 1;
}

stock BR_IntegratedDisconnect(playerid)
{
    if (playerid < 0 || playerid >= MAX_PLAYERS) return 0;
    gBRIntegratedLastDriveTick[playerid] = 0;

    if (IsValidLoggedPlayer(playerid))
    {
        BR_CharacterPersist(playerid);
        BR_QuestSave(playerid);
        BR_SecurityLog(playerid, "PLAYER_DISCONNECT", "Character session ended normally.");
    }

    BR_PhoneOnDisconnect(playerid);
    BR_DrivingExamOnDisconnect(playerid);
    BR_DispatchOnDisconnect(playerid);
    BR_TradeOnDisconnect(playerid);
    BR_GarageOnDisconnect(playerid);
    BR_InsuranceOnDisconnect(playerid);
    BR_HouseStorageOnDisconnect(playerid);
    BR_MarketOnDisconnect(playerid);
    BR_FishingOnDisconnect(playerid);
    BR_FactionDisconnect(playerid);
    BR_LawOnDisconnect(playerid);
    BR_JobOnDisconnect(playerid);
    BR_SecurityOnDisconnect(playerid);
    BR_DashboardOnDisconnect(playerid);
    BR_ShopDestroy(playerid);
    BR_SkillOnDisconnect(playerid);
    BR_UIDestroyPlayer(playerid);
    return 1;
}

stock BR_IntegratedExit()
{
    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
    {
        if (IsPlayerConnected(playerid))
        {
            if (IsValidLoggedPlayer(playerid))
            {
                BR_CharacterPersist(playerid);
                BR_QuestSave(playerid);
            }
            BR_PhoneOnDisconnect(playerid);
            BR_DrivingExamOnDisconnect(playerid);
            BR_DispatchOnDisconnect(playerid);
            BR_TradeOnDisconnect(playerid);
            BR_GarageOnDisconnect(playerid);
            BR_InsuranceOnDisconnect(playerid);
            BR_HouseStorageOnDisconnect(playerid);
            BR_MarketOnDisconnect(playerid);
            BR_FishingOnDisconnect(playerid);
            BR_DashboardOnDisconnect(playerid);
            BR_ShopDestroy(playerid);
            BR_SkillOnDisconnect(playerid);
            BR_UIDestroyPlayer(playerid);
        }
    }
    BR_WorldExit();
    return 1;
}

stock BR_IntegratedSpawn(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    BR_MedicalSpawn(playerid);
    BR_UIRefreshHUD(playerid);
    BR_UIRefreshIdentity(playerid);
    return 1;
}

stock BR_IntegratedVehicleSpawn(vehicleid)
{
    if (vehicleid <= 0 || vehicleid >= MAX_VEHICLES) return 0;
    BR_GarageOnVehicleSpawn(vehicleid);
    BR_VehicleClearState(vehicleid);
    return 1;
}

stock BR_IntegratedVehicleStateChange(playerid, newstate, oldstate)
{
    if (IsValidLoggedPlayer(playerid))
    {
        BR_VehicleOnPlayerStateChange(playerid, newstate, oldstate);
        if (newstate == PLAYER_STATE_DRIVER || newstate == PLAYER_STATE_PASSENGER)
        {
            new vehicleid = GetPlayerVehicleID(playerid);
            if (vehicleid > 0 && vehicleid < MAX_VEHICLES)
            {
                BR_GarageOnEnter(playerid, vehicleid);
                BR_UIRefreshVehicle(playerid);
            }
        }
    }
    return 1;
}

stock BR_IntegratedCommand(playerid, const cmdtext[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;

    new index, cmd[32], args[160];
    index = 0;
    GetToken(cmdtext, index, cmd, sizeof(cmd));
    GetRemaining(cmdtext, index, args, sizeof(args));
    if (!strlen(cmd)) return 0;

    if (BR_DashboardCommand(playerid, cmd)) return 1;
    if (BR_UICommand(playerid, cmd)) return 1;
    if (BR_CharacterCommand(playerid, cmd, args)) return 1;
    if (BR_SkillCommand(playerid, cmd)) return 1;
    if (BR_QuestCommand(playerid, cmd, args)) return 1;
    if (BR_WorldCommand(playerid, cmd, args)) return 1;
    if (BR_BusinessCommand(playerid, cmd, args)) return 1;
    if (BR_JobCommand(playerid, cmd, args)) return 1;
    if (BR_FactionCommand(playerid, cmd, args)) return 1;
    if (BR_LawCommand(playerid, cmd, args)) return 1;
    if (BR_AdminCommand(playerid, cmd, args)) return 1;
    if (BR_GarageCommand(playerid, cmd, args)) return 1;
    if (BR_InsuranceCommand(playerid, cmd)) return 1;
    if (BR_VehicleCommand(playerid, cmd, args)) return 1;
    if (BR_PropertyCommand(playerid, cmd)) return 1;
    if (BR_HouseStorageCommand(playerid, cmd, args)) return 1;
    if (BR_MarketCommand(playerid, cmd, args)) return 1;
    if (BR_PhoneCommand(playerid, cmd, args)) return 1;
    if (BR_TradeCommand(playerid, cmd, args)) return 1;
    if (BR_FishingCommand(playerid, cmd, args)) return 1;
    if (BR_CraftCommand(playerid, cmd)) return 1;
    if (BR_ShopCommand(playerid, cmd)) return 1;
    if (BR_SecurityCommand(playerid, cmd, args)) return 1;
    if (BR_DrivingExamCommand(playerid, cmd, args)) return 1;
    if (BR_DispatchCommand(playerid, cmd, args)) return 1;

    return 0;
}

stock BR_IntegratedDialog(playerid, dialogid, response, listitem, inputtext[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;

    if (BR_BankDialogResponse(playerid, dialogid, response, inputtext)) return 1;
    if (BR_FactionDialogResponse(playerid, dialogid, response, inputtext)) return 1;
    if (BR_LawDialogResponse(playerid, dialogid, response, inputtext)) return 1;
    if (BR_AdminDialogResponse(playerid, dialogid, response, inputtext)) return 1;
    if (BR_PhoneDialogResponse(playerid, dialogid, response, listitem)) return 1;
    if (BR_MarketDialogResponse(playerid, dialogid, response, listitem)) return 1;
    if (BR_CraftDialogResponse(playerid, dialogid, response, listitem)) return 1;
    if (BR_ShopDialogResponse(playerid, dialogid, response, listitem)) return 1;

    if (dialogid == 5903 || dialogid == BR_QUEST_DAILY_DIALOG ||
        dialogid == BR_ACHIEVEMENT_DIALOG || dialogid == BR_SECURITY_REPORT_DIALOG ||
        dialogid == BR_EXAM_DIALOG_INFO ||
        dialogid == BR_HOUSE_STORAGE_DIALOG || dialogid == BR_GARAGE_LIST_DIALOG ||
        dialogid == BR_GARAGE_ACCESS_DIALOG || dialogid == BR_SKILL_DIALOG_INFO)
        return 1;

    return 0;
}

stock BR_IntegratedPlayerTextClick(playerid, PlayerText:clicked)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (BR_DashboardOnClick(playerid, clicked)) return 1;
    if (BR_DrivingExamOnClick(playerid, clicked)) return 1;
    if (BR_DispatchOnClick(playerid, clicked)) return 1;
    if (BR_InsuranceOnClick(playerid, clicked)) return 1;
    if (BR_SkillOnClick(playerid, clicked)) return 1;
    if (BR_ShopOnClick(playerid, clicked)) return 1;
    if (BR_UIOnClick(playerid, clicked)) return 1;
    return 0;
}

stock BR_IntegratedTextDrawEscape(playerid, Text:clickedid)
{
    if (BR_DashboardOnEscape(playerid, clickedid)) return 1;
    if (BR_DrivingExamOnEscape(playerid, clickedid)) return 1;
    if (BR_DispatchOnEscape(playerid, clickedid)) return 1;
    if (BR_InsuranceOnEscape(playerid, clickedid)) return 1;
    if (BR_SkillOnEscape(playerid, clickedid)) return 1;
    if (BR_ShopOnEscape(playerid, clickedid)) return 1;
    if (BR_UIOnClickTextDraw(playerid, clickedid)) return 1;
    return 0;
}

stock BR_IntegratedCheckpoint(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (BR_DrivingExamCheckpoint(playerid)) return 2;
    return BR_JobCheckpoint(playerid) ? 1 : 0;
}

stock BR_IntegratedRecordChat(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    BR_QuestProgress(playerid, BR_QUEST_EVENT_CHAT, 1);
    return 1;
}

stock BR_IntegratedRecordDriving(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    BR_QuestProgress(playerid, BR_QUEST_EVENT_DRIVE, 1);
    if (gBRIntegratedLastDriveTick[playerid] == 0 ||
        GetTickCount() - gBRIntegratedLastDriveTick[playerid] >= 60000)
    {
        gBRIntegratedLastDriveTick[playerid] = GetTickCount();
        BR_SkillAwardXP(playerid, BR_SKILL_DRIVING, 2);
    }
    return 1;
}

stock BR_IntegratedRecordWork(playerid, amount)
{
    if (!IsValidLoggedPlayer(playerid) || amount <= 0) return 0;
    BR_QuestProgress(playerid, BR_QUEST_EVENT_JOB, amount);
    BR_SkillAwardXP(playerid, BR_SKILL_WORK, 5 * amount);
    return 1;
}

stock BR_IntegratedRefreshPlayer(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    BR_UIRefreshHUD(playerid);
    BR_UIRefreshIdentity(playerid);
    BR_UIRefreshBank(playerid);
    if (gBRDashboardOpen[playerid]) BR_DashboardRefresh(playerid);
    if (gBRSkillTDAOpen[playerid]) BR_SkillRefresh(playerid);
    if (gInventoryOpen[playerid]) RefreshInventoryTextDraw(playerid);
    return 1;
}

stock BR_IntegratedSetPlayerDuty(playerid, bool:dutyEnabled)
{
    if (!IsValidLoggedPlayer(playerid) || gFaction[playerid] <= 0) return 0;
    gBRFactionDuty[playerid] = dutyEnabled;
    BR_UIRefreshHUD(playerid);
    return 1;
}

stock BR_IntegratedSavePlayer(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    SaveCharacter(playerid);
    BR_CharacterPersist(playerid);
    BR_QuestSave(playerid);
    BR_BankPersist(playerid);
    return 1;
}

stock BR_IntegratedAdminCheck(playerid, minimumLevel)
{
    if (!IsValidLoggedPlayer(playerid) || gAdmin[playerid] < minimumLevel)
    {
        if (IsPlayerConnected(playerid))
            BR_UINotify(playerid, "Недостаточно прав для этого действия.", BR_UI_COLOR_RED);
        return 0;
    }
    return 1;
}

stock BR_IntegratedFindOnlineAccount(accountid)
{
    if (accountid <= 0) return INVALID_PLAYER_ID;
    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
        if (IsValidLoggedPlayer(playerid) && gAccountID[playerid] == accountid)
            return playerid;
    return INVALID_PLAYER_ID;
}

stock BR_IntegratedCountOnline()
{
    new count = 0;
    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
        if (IsValidLoggedPlayer(playerid)) count++;
    return count;
}

stock BR_IntegratedServerStatus(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new message[160];
    format(message, sizeof(message), "Blink Russia | Online: %d | Ваш аккаунт: %d | Уровень: %d | Фракция: %d",
        BR_IntegratedCountOnline(), gAccountID[playerid], gLevel[playerid], gFaction[playerid]);
    return BR_UINotify(playerid, message, BR_UI_COLOR_TEXT);
}
