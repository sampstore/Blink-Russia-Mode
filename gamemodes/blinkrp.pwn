#include <a_samp>
#include <a_mysql>
#include <cef>

#pragma warning disable 208
#pragma warning disable 213
#pragma warning disable 214

/*
    BLINK RUSSIA RP - SA-MP 0.3.7
    MySQL plugin: BlueG R41-4

    Server-authoritative gamemode. All player-facing systems use standard SA-MP
    functions so desktop and Android clients do not require MoonLoader or Lua.
    Admin levels are loaded from accounts.admin_level; there are no nickname grants.
*/

#define MYSQL_HOST              "127.0.0.1"
#define MYSQL_USER              "gs354125"
#define MYSQL_PASSWORD          ""
#define MYSQL_DATABASE          "gs354125"
#define MYSQL_PORT              (3306)

#define COLOR_WHITE             0xFFFFFFFF
#define COLOR_GREY              0xBFC7D5FF
#define COLOR_ORANGE            0xFF7900FF
#define COLOR_RED               0xE74C3CFF
#define COLOR_GREEN             0x45D483FF
#define COLOR_YELLOW            0xF5D76EFF
#define COLOR_BLUE              0x55A7FFFF
#define COLOR_PURPLE            0xB38CFFFF

#define DIALOG_REGISTER         (2100)
#define DIALOG_LOGIN            (2101)
#define DIALOG_LOGINERR         (2102)
#define DIALOG_RADIO            (2103)
#define DIALOG_DONATE_MAIN      (2120)
#define DIALOG_DONATE_INPUT     (2121)
#define DIALOG_DONATE_CONFIRM   (2122)

// Donate-point prices for custom 3D vehicle numbers. Adjust these values as needed.
#define DONATE_PLATE_PRICE_1    (100) // A111AA11
#define DONATE_PLATE_PRICE_2    (150) // AA1111AA
#define DONATE_PLATE_PRICE_3    (200) // AA1111A1
#define DONATE_PLATE_PRICE_4    (250) // 111AAA11

#define CHAT_RADIUS             (30.0)
#define WHISPER_RADIUS          (5.0)
#define RP_RADIUS               (20.0)
#define SHOUT_RADIUS            (60.0)
#define CHAT_COOLDOWN           (1200)
#define START_CASH              (5000)
#define START_BANK              (10000)
#define MAX_LOGIN_ATTEMPTS      (5)
#define MAX_INVENTORY_ITEMS     (20)
#define MAX_REPORTS             (MAX_PLAYERS)
#define MAX_HOUSES              (200)
#define MAX_BUSINESSES          (100)
#define RADIO_BUTTON_COUNT       (3)
#define MAX_RADIO_STATIONS       (32)

// Station names and direct MP3 URLs are loaded from scriptfiles/music.json.
#define RADIO_URL_BUFFER_SIZE   (1024)
#define VEHICLE_FUEL_TICK       (1000)
#define AUTOSAVE_INTERVAL       (300000)
#define BUSINESS_TICK           (60000)
#define SPAWN_X                 (1153.6)
#define SPAWN_Y                 (-1770.2)
#define SPAWN_Z                 (16.6)
#define SPAWN_A                 (0.0)

// The CRMP server spawn can be configured at runtime with /setspawn.
new Float:gBRServerSpawnX = SPAWN_X;
new Float:gBRServerSpawnY = SPAWN_Y;
new Float:gBRServerSpawnZ = SPAWN_Z;
new Float:gBRServerSpawnA = SPAWN_A;
new gBRServerSpawnInterior = 0;
new gBRServerSpawnWorld = 0;
#define MAX_ADMIN_LEVEL         (13)

#define TURN_SIGNAL_NONE        (0)
#define TURN_SIGNAL_LEFT        (1)
#define TURN_SIGNAL_RIGHT       (2)
#define TURN_SIGNAL_HAZARD      (3)

#define ITEM_WATER              (1)
#define ITEM_FOOD               (2)
#define ITEM_REPAIR_KIT         (3)
#define ITEM_PHONE              (4)

#define HOUSE_WORLD_BASE        (5000)
#define HOUSE_PICKUP_MODEL      (1273)
#define BUSINESS_PICKUP_MODEL   (1274)

new MySQL:g_SQL = MYSQL_INVALID_HANDLE;

new bool:gLoggedIn[MAX_PLAYERS];
new bool:gAuthPending[MAX_PLAYERS];
new gSessionToken[MAX_PLAYERS];
new gLoginAttempts[MAX_PLAYERS];
new gAccountID[MAX_PLAYERS];
new gCash[MAX_PLAYERS];
new gBank[MAX_PLAYERS];
new gDonate[MAX_PLAYERS]; // Premium/donate points. Credited by the payment system or /givedonate.
new gSkin[MAX_PLAYERS];
new gAdmin[MAX_PLAYERS];
new gFaction[MAX_PLAYERS];
new gFactionRank[MAX_PLAYERS];
new gJob[MAX_PLAYERS];
new gLevel[MAX_PLAYERS];
new gExperience[MAX_PLAYERS];
new gHunger[MAX_PLAYERS];
new gThirst[MAX_PLAYERS];
new gCarLicense[MAX_PLAYERS];
new gWeaponLicense[MAX_PLAYERS];
new gMutedUntil[MAX_PLAYERS];
new gBannedUntil[MAX_PLAYERS];
new gPasswordHash[MAX_PLAYERS][65];
new gPasswordSalt[MAX_PLAYERS][33];
new Float:gPosX[MAX_PLAYERS], Float:gPosY[MAX_PLAYERS], Float:gPosZ[MAX_PLAYERS], Float:gPosA[MAX_PLAYERS];
new gLastChatTick[MAX_PLAYERS];
new gLastWorkTick[MAX_PLAYERS];
new gAFKSeconds[MAX_PLAYERS];
new gSurvivalSeconds[MAX_PLAYERS];
new gInsideHouse[MAX_PLAYERS];
new gReportCooldown[MAX_PLAYERS];
new pOfferFrom[MAX_PLAYERS];

new bool:gCefReady[MAX_PLAYERS];

new gItemID[MAX_PLAYERS][MAX_INVENTORY_ITEMS];
new gItemAmount[MAX_PLAYERS][MAX_INVENTORY_ITEMS];

new Text3D:gNameTag[MAX_PLAYERS];
new Text3D:gActionTag[MAX_PLAYERS];
new Text3D:gChatTag[MAX_PLAYERS];
new bool:gNameTagReady[MAX_PLAYERS];
new bool:gActionTagReady[MAX_PLAYERS];
new bool:gChatTagReady[MAX_PLAYERS];
new gActionTimer[MAX_PLAYERS];
new gChatTagTimer[MAX_PLAYERS];

new bool:gSpectating[MAX_PLAYERS];
new gSpectateID[MAX_PLAYERS];
new Float:gAdminOldX[MAX_PLAYERS], Float:gAdminOldY[MAX_PLAYERS], Float:gAdminOldZ[MAX_PLAYERS], Float:gAdminOldA[MAX_PLAYERS];
new gAdminOldInt[MAX_PLAYERS], gAdminOldVW[MAX_PLAYERS];
new gAdminScooter[MAX_PLAYERS];
new gScooterTimer[MAX_PLAYERS];
new gLastAdminVehicle[MAX_PLAYERS];
new gDonatePendingVehicle[MAX_PLAYERS];
new gDonatePendingVehicleDBID[MAX_PLAYERS];
new gDonateSelectedFormat[MAX_PLAYERS];
new gDonateSelectedPrice[MAX_PLAYERS];
new gDonatePendingPlate[MAX_PLAYERS][9];
new bool:gDonatePurchasePending[MAX_PLAYERS];

// Admin vehicle registration is displayed as a floating 3D text label,
// not as the actual GTA vehicle number plate.
new Text3D:gAdminVehiclePlateLabel[MAX_VEHICLES];
new bool:gAdminVehiclePlateReady[MAX_VEHICLES];
new Text3D:gCustomVehiclePlateLabel[MAX_VEHICLES];
new bool:gCustomVehiclePlateReady[MAX_VEHICLES];
new gCustomVehiclePlateText[MAX_VEHICLES][9];

new gReportSender[MAX_REPORTS];
new gReportMessage[MAX_REPORTS][128];
new gTotalReports;

// Vehicle systems: state is server-authoritative.
new gVehicleRadioStation[MAX_VEHICLES];
new gVehicleRadioLastStation[MAX_VEHICLES];
new gVehicleRadioDriver[MAX_VEHICLES];
new gVehicleRadioStartedAt[MAX_VEHICLES];
new gTurnSignalState[MAX_VEHICLES];
new gTurnSignalOwner[MAX_VEHICLES];
new bool:gTurnSignalPhase[MAX_VEHICLES];
new Text3D:gTurnSignalLabel[MAX_VEHICLES];
new bool:gTurnSignalLabelReady[MAX_VEHICLES];

new bool:gVehicleFuelReady[MAX_VEHICLES];
new Float:gVehicleFuel[MAX_VEHICLES];
new gVehicleFuelSeconds[MAX_VEHICLES];
new bool:gVehicleNitro[MAX_VEHICLES];
new gVehicleOwnerAccount[MAX_VEHICLES];
new gVehicleOwnerDBID[MAX_VEHICLES];
new gVehicleOwnerPlayer[MAX_VEHICLES];

// Radio tablet (per-player TextDraws).
enum E_RADIO_TD
{
    RADIO_BG,
    RADIO_TOP,
    RADIO_TITLE,
    RADIO_SUBTITLE,
    RADIO_STATUS,
    RADIO_NOW,
    RADIO_MODE,
    RADIO_1,
    RADIO_2,
    RADIO_3,
    RADIO_PREV,
    RADIO_PLAY,
    RADIO_NEXT,
    RADIO_STOP,
    RADIO_CLOSE,
    RADIO_NOW_BG,
    RADIO_LIST_BG,
    RADIO_CONTROL_BG,
    RADIO_FOOTER,
    RADIO_COUNT
};
new PlayerText:gRadioTD[MAX_PLAYERS][RADIO_COUNT];
new bool:gRadioTDReady[MAX_PLAYERS];
new bool:gRadioOpen[MAX_PLAYERS];

enum E_INVENTORY_TD
{
    INV_BG,
    INV_ACCENT,
    INV_TITLE,
    INV_SUBTITLE,
    INV_SELECTED_INFO,
    INV_SLOT_00,
    INV_SLOT_01,
    INV_SLOT_02,
    INV_SLOT_03,
    INV_SLOT_04,
    INV_SLOT_05,
    INV_SLOT_06,
    INV_SLOT_07,
    INV_SLOT_08,
    INV_SLOT_09,
    INV_SLOT_10,
    INV_SLOT_11,
    INV_SLOT_12,
    INV_SLOT_13,
    INV_SLOT_14,
    INV_SLOT_15,
    INV_SLOT_16,
    INV_SLOT_17,
    INV_SLOT_18,
    INV_SLOT_19,
    INV_USE,
    INV_CLOSE,
    INV_INFO_BG,
    INV_INFO_HEAD,
    INV_INFO_NAME,
    INV_INFO_COUNT,
    INV_INFO_DESC,
    INV_INFO_RULE,
    INV_FOOTER,
    INV_TD_COUNT
};
#define INVENTORY_SLOT_FIRST (5)
#define INVENTORY_SLOT_COUNT (20)
new PlayerText:gInventoryTD[MAX_PLAYERS][INV_TD_COUNT];
new bool:gInventoryTDReady[MAX_PLAYERS];
new bool:gInventoryOpen[MAX_PLAYERS];
new gInventorySelectedSlot[MAX_PLAYERS];

// Persistent world properties loaded from MySQL.
new gHouseCount;
new gHouseDBID[MAX_HOUSES];
new gHouseOwner[MAX_HOUSES];
new gHousePrice[MAX_HOUSES];
new gHouseInterior[MAX_HOUSES];
new gHouseLocked[MAX_HOUSES];
new Float:gHouseX[MAX_HOUSES], Float:gHouseY[MAX_HOUSES], Float:gHouseZ[MAX_HOUSES], Float:gHouseA[MAX_HOUSES];
new Float:gHouseIntX[MAX_HOUSES], Float:gHouseIntY[MAX_HOUSES], Float:gHouseIntZ[MAX_HOUSES], Float:gHouseIntA[MAX_HOUSES];
new gHousePickup[MAX_HOUSES];
new Text3D:gHouseLabel[MAX_HOUSES];

new gBusinessCount;
new gBusinessDBID[MAX_BUSINESSES];
new gBusinessOwner[MAX_BUSINESSES];
new gBusinessPrice[MAX_BUSINESSES];
new gBusinessSafe[MAX_BUSINESSES];
new Float:gBusinessX[MAX_BUSINESSES], Float:gBusinessY[MAX_BUSINESSES], Float:gBusinessZ[MAX_BUSINESSES];
new gBusinessPickup[MAX_BUSINESSES];
new Text3D:gBusinessLabel[MAX_BUSINESSES];

new const SALT_CHARS[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";

forward OnAccountCheck(playerid, sessionToken);
forward OnAccountRegistered(playerid, sessionToken);
forward OnInventoryLoaded(playerid, sessionToken);
forward OnHouseListLoaded();
forward OnBusinessListLoaded();
forward OnVehiclePurchased(playerid, sessionToken, modelid, color1, color2, price, Float:x, Float:y, Float:z, Float:a);
forward OnVehicleSpawnLoaded(playerid, sessionToken);
forward OnDonatePlateCharged(playerid, sessionToken, vehicleid, vehicleDBID, accountid, price, plate[]);
forward OnDonatePlateSaved(playerid, sessionToken, vehicleid, vehicleDBID, accountid, price, plate[]);
forward DelayedKick(playerid);
forward ClearActionTag(playerid);
forward ClearChatTag(playerid);
forward UpdateAllPlayerTags();
forward UpdateVehicleFuel();
forward UpdateTurnSignalLabels();
forward SaveAllPlayers();
forward UpdateBusinesses();
forward DestroyAdminScooter(adminid, vehicleid);

// Blink Russia gameplay modules. Shared UI and item/world registries are included
// before modules that depend on their constants and helper functions.
#include "br_modules/br_ui_core.inc"
#include "br_modules/br_music.inc"
#include "br_modules/br_quests.inc"
#include "br_modules/br_shop_items.inc"
#include "br_modules/br_bank.inc"
#include "br_modules/br_faction.inc"
#include "br_modules/br_jobs.inc"
#include "br_modules/br_garage.inc"
#include "br_modules/br_world_services.inc"
#include "br_modules/br_properties.inc"
#include "br_modules/br_business.inc"
#include "br_modules/br_crafting.inc"
#include "br_modules/br_fishing.inc"
#include "br_modules/br_law_medical.inc"
#include "br_modules/br_admin.inc"
#include "br_modules/br_marketplace.inc"
#include "br_modules/br_dispatch.inc"
#include "br_modules/br_phone_sms.inc"
#include "br_modules/br_character.inc"
#include "br_modules/br_house_storage.inc"
#include "br_modules/br_skills.inc"
#include "br_modules/br_trade.inc"
#include "br_modules/br_vehicle_control.inc"
#include "br_modules/br_vehicle_insurance.inc"
#include "br_modules/br_driving_exam.inc"
#include "br_modules/br_dashboard.inc"
#include "br_modules/br_security.inc"
#include "br_modules/br_integrations.inc"

// ---------------------------------------------------------------------------
// Utility and player-data helpers
// ---------------------------------------------------------------------------

stock bool:IsValidLoggedPlayer(playerid)
{
    return (playerid >= 0 && playerid < MAX_PLAYERS && IsPlayerConnected(playerid) && gLoggedIn[playerid]);
}

// Generates a Russian-style registration and displays it as text above
// the administrator vehicle. This does NOT change the GTA number plate.
// Example: A123BC35 (region 35 = Vologda Oblast).
stock RemoveAdminVehiclePlate(vehicleid)
{
    if (vehicleid <= 0 || vehicleid >= MAX_VEHICLES)
        return 0;

    if (gAdminVehiclePlateReady[vehicleid])
    {
        Delete3DTextLabel(gAdminVehiclePlateLabel[vehicleid]);
        gAdminVehiclePlateReady[vehicleid] = false;
    }
    return 1;
}

stock GenerateAdminVehiclePlate(vehicleid)
{
    if (vehicleid <= 0 || vehicleid >= MAX_VEHICLES || !IsValidVehicle(vehicleid))
        return 0;

    RemoveAdminVehiclePlate(vehicleid);

    static const plateLetters[] = "ABEKMHOPCTYX";
    new plate[9];

    format(plate, sizeof(plate), "%c%03d%c%c35",
        plateLetters[random(sizeof(plateLetters) - 1)],
        random(1000),
        plateLetters[random(sizeof(plateLetters) - 1)],
        plateLetters[random(sizeof(plateLetters) - 1)]);

    gAdminVehiclePlateLabel[vehicleid] = Create3DTextLabel(
        plate, COLOR_WHITE, 0.0, 0.0, 0.0, 30.0,
        GetVehicleVirtualWorld(vehicleid), 0);
    if (gAdminVehiclePlateLabel[vehicleid] == Text3D:INVALID_3DTEXT_ID)
        return 0;

    Attach3DTextLabelToVehicle(gAdminVehiclePlateLabel[vehicleid], vehicleid, 0.0, 0.0, 1.35);
    gAdminVehiclePlateReady[vehicleid] = true;
    return 1;
}

stock RemoveCustomVehiclePlate(vehicleid)
{
    if (vehicleid <= 0 || vehicleid >= MAX_VEHICLES)
        return 0;

    if (gCustomVehiclePlateReady[vehicleid])
    {
        Delete3DTextLabel(gCustomVehiclePlateLabel[vehicleid]);
        gCustomVehiclePlateReady[vehicleid] = false;
    }
    gCustomVehiclePlateText[vehicleid][0] = EOS;
    return 1;
}

stock SetCustomVehiclePlate(vehicleid, const plate[])
{
    if (vehicleid <= 0 || vehicleid >= MAX_VEHICLES || !IsValidVehicle(vehicleid) || strlen(plate) != 8)
        return 0;

    RemoveCustomVehiclePlate(vehicleid);
    format(gCustomVehiclePlateText[vehicleid], 9, "%s", plate);
    gCustomVehiclePlateLabel[vehicleid] = Create3DTextLabel(
        gCustomVehiclePlateText[vehicleid], COLOR_WHITE, 0.0, 0.0, 0.0, 30.0,
        GetVehicleVirtualWorld(vehicleid), 0);
    if (gCustomVehiclePlateLabel[vehicleid] == Text3D:INVALID_3DTEXT_ID)
    {
        gCustomVehiclePlateText[vehicleid][0] = EOS;
        return 0;
    }

    Attach3DTextLabelToVehicle(gCustomVehiclePlateLabel[vehicleid], vehicleid, 0.0, 0.0, 1.35);
    gCustomVehiclePlateReady[vehicleid] = true;
    return 1;
}

stock IsPlateLetter(character)
{
    return (character == 'A' || character == 'B' || character == 'E' || character == 'K' ||
        character == 'M' || character == 'H' || character == 'O' || character == 'P' ||
        character == 'C' || character == 'T' || character == 'Y' || character == 'X');
}

stock IsPlateDigit(character)
{
    return (character >= '0' && character <= '9');
}

stock bool:NormalizeAndValidatePlate(plate[], formatid)
{
    if (strlen(plate) != 8 || formatid < 0 || formatid > 3)
        return false;

    for (new i = 0; i < 8; i++)
    {
        if (plate[i] >= 'a' && plate[i] <= 'z')
            plate[i] -= ('a' - 'A');
    }

    switch (formatid)
    {
        case 0: // A111AA11
        {
            if (!IsPlateLetter(plate[0]) || !IsPlateDigit(plate[1]) || !IsPlateDigit(plate[2]) ||
                !IsPlateDigit(plate[3]) || !IsPlateLetter(plate[4]) || !IsPlateLetter(plate[5]) ||
                !IsPlateDigit(plate[6]) || !IsPlateDigit(plate[7])) return false;
        }
        case 1: // AA1111AA
        {
            if (!IsPlateLetter(plate[0]) || !IsPlateLetter(plate[1]) ||
                !IsPlateDigit(plate[2]) || !IsPlateDigit(plate[3]) || !IsPlateDigit(plate[4]) ||
                !IsPlateDigit(plate[5]) || !IsPlateLetter(plate[6]) || !IsPlateLetter(plate[7])) return false;
        }
        case 2: // AA1111A1
        {
            if (!IsPlateLetter(plate[0]) || !IsPlateLetter(plate[1]) ||
                !IsPlateDigit(plate[2]) || !IsPlateDigit(plate[3]) || !IsPlateDigit(plate[4]) ||
                !IsPlateDigit(plate[5]) || !IsPlateLetter(plate[6]) || !IsPlateDigit(plate[7])) return false;
        }
        case 3: // 111AAA11
        {
            if (!IsPlateDigit(plate[0]) || !IsPlateDigit(plate[1]) || !IsPlateDigit(plate[2]) ||
                !IsPlateLetter(plate[3]) || !IsPlateLetter(plate[4]) || !IsPlateLetter(plate[5]) ||
                !IsPlateDigit(plate[6]) || !IsPlateDigit(plate[7])) return false;
        }
    }
    return true;
}

stock GetDonatePlatePrice(formatid)
{
    switch (formatid)
    {
        case 0: return DONATE_PLATE_PRICE_1;
        case 1: return DONATE_PLATE_PRICE_2;
        case 2: return DONATE_PLATE_PRICE_3;
        case 3: return DONATE_PLATE_PRICE_4;
    }
    return 0;
}

stock GetDonatePlateFormat(formatid, output[], outputSize)
{
    switch (formatid)
    {
        case 0: format(output, outputSize, "A111AA11");
        case 1: format(output, outputSize, "AA1111AA");
        case 2: format(output, outputSize, "AA1111A1");
        case 3: format(output, outputSize, "111AAA11");
        default: format(output, outputSize, "UNKNOWN");
    }
    return 1;
}

stock ResetDonatePlateFlow(playerid)
{
    gDonatePendingVehicle[playerid] = INVALID_VEHICLE_ID;
    gDonatePendingVehicleDBID[playerid] = 0;
    gDonateSelectedFormat[playerid] = -1;
    gDonateSelectedPrice[playerid] = 0;
    gDonatePendingPlate[playerid][0] = EOS;
    return 1;
}

stock bool:IsDonatePlateVehicleValid(playerid)
{
    if (!IsValidLoggedPlayer(playerid) || GetPlayerState(playerid) != PLAYER_STATE_DRIVER || !IsPlayerInAnyVehicle(playerid))
        return false;

    new vehicleid = GetPlayerVehicleID(playerid);
    if (vehicleid != gDonatePendingVehicle[playerid] || vehicleid <= 0 || vehicleid >= MAX_VEHICLES)
        return false;
    if (gDonatePendingVehicleDBID[playerid] <= 0 ||
        gVehicleOwnerAccount[vehicleid] != gAccountID[playerid] ||
        gVehicleOwnerDBID[vehicleid] != gDonatePendingVehicleDBID[playerid])
        return false;
    return true;
}

stock ShowDonatePlateShop(playerid)
{
    new title[96], body[256];
    format(title, sizeof(title), "{FF7900}Blink Russia | \xc4\xee\xed\xe0\xf2\x2d\xec\xe0\xe3\xe0\xe7\xe8\xed | \xc1\xe0\xeb\xe0\xed\xf1: %d", gDonate[playerid]);
    format(body, sizeof(body),
        "\xd4\xee\xf0\xec\xe0\xf2\t\xd6\xe5\xed\xe0\nA111AA11\t%d \xe4\xee\xed\xe0\xf2\xe0\nAA1111AA\t%d \xe4\xee\xed\xe0\xf2\xe0\nAA1111A1\t%d \xe4\xee\xed\xe0\xf2\xe0\n111AAA11\t%d \xe4\xee\xed\xe0\xf2\xe0",
        DONATE_PLATE_PRICE_1, DONATE_PLATE_PRICE_2, DONATE_PLATE_PRICE_3, DONATE_PLATE_PRICE_4);
    ShowPlayerDialog(playerid, DIALOG_DONATE_MAIN, DIALOG_STYLE_TABLIST_HEADERS,
        title, body, "\xc2\xfb\xe1\xf0\xe0\xf2\xfc", "\xc7\xe0\xea\xf0\xfb\xf2\xfc");
    return 1;
}

stock DestroyAdminVehicle(vehicleid)
{
    if (vehicleid <= 0 || vehicleid >= MAX_VEHICLES || !IsValidVehicle(vehicleid))
        return 0;

    RemoveAdminVehiclePlate(vehicleid);
    RemoveCustomVehiclePlate(vehicleid);
    return DestroyVehicle(vehicleid);
}

stock GetToken(const source[], &index, destination[], size)
{
    new length = strlen(source);
    while (index < length && source[index] <= ' ') index++;
    new start = index;
    new count = 0;
    while (index < length && source[index] > ' ')
    {
        if (count < size - 1) destination[count++] = source[index];
        index++;
    }
    destination[count] = EOS;
    return (index - start);
}

stock GetRemaining(const source[], index, destination[], size)
{
    while (source[index] <= ' ' && source[index] != EOS) index++;
    format(destination, size, "%s", source[index]);
    return strlen(destination);
}

stock SendUsage(playerid, const usage[])
{
    SendClientMessage(playerid, COLOR_ORANGE, usage);
    return 1;
}

stock SetPlayerCash(playerid, amount)
{
    if (amount < 0) amount = 0;
    if (amount > 2000000000) amount = 2000000000;
    gCash[playerid] = amount;
    ResetPlayerMoney(playerid);
    GivePlayerMoney(playerid, amount);
    return 1;
}

stock AddPlayerCash(playerid, amount)
{
    if (amount < 0 || gCash[playerid] > 2000000000 - amount) return 0;
    SetPlayerCash(playerid, gCash[playerid] + amount);
    return 1;
}

stock RemovePlayerCash(playerid, amount)
{
    if (amount <= 0 || gCash[playerid] < amount) return 0;
    SetPlayerCash(playerid, gCash[playerid] - amount);
    return 1;
}

stock SetPlayerBank(playerid, amount)
{
    if (amount < 0) amount = 0;
    if (amount > 2000000000) amount = 2000000000;
    gBank[playerid] = amount;
    return 1;
}

stock SaveCharacter(playerid)
{
    if (!IsValidLoggedPlayer(playerid) || gAccountID[playerid] <= 0 || g_SQL == MYSQL_INVALID_HANDLE) return 0;

    new query[768];
    new Float:x, Float:y, Float:z, Float:a;
    if (gSpectating[playerid])
    {
        x = gAdminOldX[playerid];
        y = gAdminOldY[playerid];
        z = gAdminOldZ[playerid];
        a = gAdminOldA[playerid];
    }
    else
    {
        GetPlayerPos(playerid, x, y, z);
        GetPlayerFacingAngle(playerid, a);
    }

    mysql_format(g_SQL, query, sizeof(query),
        "UPDATE `accounts` SET `cash`=%d,`bank`=%d,`skin`=%d,`pos_x`=%f,`pos_y`=%f,`pos_z`=%f,`pos_a`=%f,`admin_level`=%d,`faction_id`=%d,`faction_rank`=%d,`job_id`=%d,`level`=%d,`experience`=%d,`hunger`=%d,`thirst`=%d,`car_license`=%d,`weapon_license`=%d,`muted_until`=%d,`last_login`=CURRENT_TIMESTAMP WHERE `id`=%d",
        GetPlayerMoney(playerid), gBank[playerid], GetPlayerSkin(playerid), x, y, z, a,
        gAdmin[playerid], gFaction[playerid], gFactionRank[playerid], gJob[playerid],
        gLevel[playerid], gExperience[playerid], gHunger[playerid], gThirst[playerid],
        gCarLicense[playerid], gWeaponLicense[playerid], gMutedUntil[playerid], gAccountID[playerid]);
    mysql_tquery(g_SQL, query);
    return 1;
}

public SaveAllPlayers()
{
    new saved = 0;
    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
    {
        if (IsValidLoggedPlayer(playerid) && SaveCharacter(playerid)) saved++;
    }
    printf("[Blink Russia] Autosave queued for %d players.", saved);
    return 1;
}

stock ChatCooldown(playerid)
{
    new tick = GetTickCount();
    if (gLastChatTick[playerid] != 0 && tick - gLastChatTick[playerid] < CHAT_COOLDOWN)
    {
        SendClientMessage(playerid, COLOR_RED, "Не флуди. Подожди немного.");
        return 0;
    }
    gLastChatTick[playerid] = tick;
    return 1;
}

stock SendNearbyMessage(playerid, Float:radius, const message[])
{
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    for (new targetid = 0; targetid < MAX_PLAYERS; targetid++)
    {
        if (!IsValidLoggedPlayer(targetid)) continue;
        if (GetPlayerVirtualWorld(targetid) != GetPlayerVirtualWorld(playerid)) continue;
        if (GetPlayerInterior(targetid) != GetPlayerInterior(playerid)) continue;
        if (GetPlayerDistanceFromPoint(targetid, x, y, z) <= radius)
            SendClientMessage(targetid, COLOR_WHITE, message);
    }
    return 1;
}

stock GetItemName(itemid, output[], outputSize)
{
    switch (itemid)
    {
        case ITEM_WATER: format(output, outputSize, "Бутылка воды");
        case ITEM_FOOD: format(output, outputSize, "Продукты");
        case ITEM_REPAIR_KIT: format(output, outputSize, "Ремкомплект");
        case ITEM_PHONE: format(output, outputSize, "Телефон");
        default: format(output, outputSize, "Неизвестный предмет");
    }
    return 1;
}

stock GetItemSlot(playerid, itemid)
{
    for (new i = 0; i < MAX_INVENTORY_ITEMS; i++)
        if (gItemID[playerid][i] == itemid) return i;
    return -1;
}

stock AddItem(playerid, itemid, amount)
{
    if (!IsValidLoggedPlayer(playerid) || itemid < 1 || itemid > 100 || amount <= 0) return 0;
    new slot = GetItemSlot(playerid, itemid);
    if (slot == -1)
    {
        for (new i = 0; i < MAX_INVENTORY_ITEMS; i++)
        {
            if (gItemID[playerid][i] == 0)
            {
                slot = i;
                gItemID[playerid][i] = itemid;
                break;
            }
        }
    }
    if (slot == -1) return 0;
    if (gItemAmount[playerid][slot] > 999 - amount) return 0;
    gItemAmount[playerid][slot] += amount;

    new query[192];
    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO `player_items` (`account_id`,`item_id`,`amount`) VALUES (%d,%d,%d) ON DUPLICATE KEY UPDATE `amount`=`amount`+VALUES(`amount`)",
        gAccountID[playerid], itemid, amount);
    mysql_tquery(g_SQL, query);
    RefreshInventoryTextDraw(playerid);
    return 1;
}

stock RemoveItem(playerid, itemid, amount)
{
    if (!IsValidLoggedPlayer(playerid) || amount <= 0) return 0;
    new slot = GetItemSlot(playerid, itemid);
    if (slot == -1 || gItemAmount[playerid][slot] < amount) return 0;
    gItemAmount[playerid][slot] -= amount;
    if (gItemAmount[playerid][slot] <= 0)
    {
        gItemAmount[playerid][slot] = 0;
        gItemID[playerid][slot] = 0;
    }
    new query[192];
    mysql_format(g_SQL, query, sizeof(query),
        "UPDATE `player_items` SET `amount`=GREATEST(0,`amount`-%d) WHERE `account_id`=%d AND `item_id`=%d",
        amount, gAccountID[playerid], itemid);
    mysql_tquery(g_SQL, query);
    RefreshInventoryTextDraw(playerid);
    return 1;
}

stock GetItemShortName(itemid, output[], outputSize)
{
    switch (itemid)
    {
        case ITEM_WATER: format(output, outputSize, "WATER");
        case ITEM_FOOD: format(output, outputSize, "FOOD");
        case ITEM_REPAIR_KIT: format(output, outputSize, "REPAIR KIT");
        case ITEM_PHONE: format(output, outputSize, "PHONE");
        default: format(output, outputSize, "ITEM");
    }
    return 1;
}

stock InventoryCreateBox(playerid, index, Float:x, Float:y, Float:w, Float:h, color)
{
    gInventoryTD[playerid][index] = CreatePlayerTextDraw(playerid, x, y, " ");
    PlayerTextDrawFont(playerid, gInventoryTD[playerid][index], 1);
    PlayerTextDrawLetterSize(playerid, gInventoryTD[playerid][index], 0.0, 1.0);
    PlayerTextDrawUseBox(playerid, gInventoryTD[playerid][index], 1);
    PlayerTextDrawBoxColor(playerid, gInventoryTD[playerid][index], color);
    PlayerTextDrawTextSize(playerid, gInventoryTD[playerid][index], x + w, y + h);
    return 1;
}

stock InventoryCreateLabel(playerid, index, Float:x, Float:y, const label[], color)
{
    gInventoryTD[playerid][index] = CreatePlayerTextDraw(playerid, x, y, label);
    PlayerTextDrawFont(playerid, gInventoryTD[playerid][index], 1);
    PlayerTextDrawLetterSize(playerid, gInventoryTD[playerid][index], 0.20, 0.95);
    PlayerTextDrawColor(playerid, gInventoryTD[playerid][index], color);
    PlayerTextDrawSetOutline(playerid, gInventoryTD[playerid][index], 1);
    PlayerTextDrawSetShadow(playerid, gInventoryTD[playerid][index], 1);
    PlayerTextDrawSetProportional(playerid, gInventoryTD[playerid][index], 1);
    return 1;
}

stock InventoryCreateButton(playerid, index, Float:x, Float:y, const label[], Float:right, Float:bottom, color, boxColor)
{
    gInventoryTD[playerid][index] = CreatePlayerTextDraw(playerid, x, y, label);
    PlayerTextDrawFont(playerid, gInventoryTD[playerid][index], 1);
    PlayerTextDrawLetterSize(playerid, gInventoryTD[playerid][index], 0.16, 0.82);
    PlayerTextDrawColor(playerid, gInventoryTD[playerid][index], color);
    PlayerTextDrawSetOutline(playerid, gInventoryTD[playerid][index], 1);
    PlayerTextDrawSetShadow(playerid, gInventoryTD[playerid][index], 1);
    PlayerTextDrawSetProportional(playerid, gInventoryTD[playerid][index], 1);
    PlayerTextDrawUseBox(playerid, gInventoryTD[playerid][index], 1);
    PlayerTextDrawBoxColor(playerid, gInventoryTD[playerid][index], boxColor);
    PlayerTextDrawTextSize(playerid, gInventoryTD[playerid][index], right, bottom);
    PlayerTextDrawSetSelectable(playerid, gInventoryTD[playerid][index], 1);
    return 1;
}

stock RefreshInventoryTextDraw(playerid)
{
    if (!gInventoryTDReady[playerid] || !gInventoryOpen[playerid]) return 0;

    for (new slot = 0; slot < INVENTORY_SLOT_COUNT; slot++)
    {
        new td = INVENTORY_SLOT_FIRST + slot;
        new label[64], itemName[24];
        if (gItemID[playerid][slot] > 0 && gItemAmount[playerid][slot] > 0)
        {
            GetItemShortName(gItemID[playerid][slot], itemName, sizeof(itemName));
            format(label, sizeof(label), "%02d  %s\n       x%d", slot + 1, itemName, gItemAmount[playerid][slot]);
            PlayerTextDrawColor(playerid, gInventoryTD[playerid][td], COLOR_WHITE);
            PlayerTextDrawBoxColor(playerid, gInventoryTD[playerid][td],
                (gInventorySelectedSlot[playerid] == slot) ? 0xA52A42FF : 0x202A38FF);
        }
        else
        {
            format(label, sizeof(label), "%02d  EMPTY", slot + 1);
            PlayerTextDrawColor(playerid, gInventoryTD[playerid][td], 0x758195FF);
            PlayerTextDrawBoxColor(playerid, gInventoryTD[playerid][td], 0x111923FF);
        }
        PlayerTextDrawSetString(playerid, gInventoryTD[playerid][td], label);
    }

    new selected = gInventorySelectedSlot[playerid];
    if (selected >= 0 && selected < INVENTORY_SLOT_COUNT &&
        gItemID[playerid][selected] > 0 && gItemAmount[playerid][selected] > 0)
    {
        new itemName[24], detail[96], description[128];
        GetItemShortName(gItemID[playerid][selected], itemName, sizeof(itemName));
        format(detail, sizeof(detail), "%s", itemName);
        PlayerTextDrawSetString(playerid, gInventoryTD[playerid][INV_INFO_NAME], detail);
        format(detail, sizeof(detail), "IN STOCK: %d", gItemAmount[playerid][selected]);
        PlayerTextDrawSetString(playerid, gInventoryTD[playerid][INV_INFO_COUNT], detail);

        switch (gItemID[playerid][selected])
        {
            case ITEM_WATER: format(description, sizeof(description), "Restores thirst.\nUse when the thirst\nlevel is low.");
            case ITEM_FOOD: format(description, sizeof(description), "Restores hunger.\nUse when the hunger\nlevel is low.");
            case ITEM_REPAIR_KIT: format(description, sizeof(description), "Repairs your current\nvehicle. You must be\nin the driver seat.");
            case ITEM_PHONE: format(description, sizeof(description), "Personal device.\nMore phone features\nwill be available later.");
            default: format(description, sizeof(description), "No description\navailable for this\nitem yet.");
        }
        PlayerTextDrawSetString(playerid, gInventoryTD[playerid][INV_INFO_DESC], description);
        PlayerTextDrawSetString(playerid, gInventoryTD[playerid][INV_SELECTED_INFO], "ITEM SELECTED / DETAILS");
        PlayerTextDrawBoxColor(playerid, gInventoryTD[playerid][INV_USE], 0xA52A42FF);
    }
    else
    {
        gInventorySelectedSlot[playerid] = -1;
        PlayerTextDrawSetString(playerid, gInventoryTD[playerid][INV_INFO_NAME], "NO ITEM SELECTED");
        PlayerTextDrawSetString(playerid, gInventoryTD[playerid][INV_INFO_COUNT], "IN STOCK: --");
        PlayerTextDrawSetString(playerid, gInventoryTD[playerid][INV_INFO_DESC], "Choose an item from\nthe inventory grid to\nview its information.");
        PlayerTextDrawSetString(playerid, gInventoryTD[playerid][INV_SELECTED_INFO], "SELECT AN ITEM TO CONTINUE");
        PlayerTextDrawBoxColor(playerid, gInventoryTD[playerid][INV_USE], 0x343B48FF);
    }
    return 1;
}

stock CreateInventoryTextDraw(playerid)
{
    if (gInventoryTDReady[playerid]) return 1;

    // Centered graphite interface with a compact item grid and a dedicated details column.
    InventoryCreateBox(playerid, INV_BG, 34.0, 38.0, 572.0, 372.0, 0xF0070B12);
    InventoryCreateBox(playerid, INV_ACCENT, 34.0, 38.0, 572.0, 3.0, 0xE32645FF);
    InventoryCreateLabel(playerid, INV_TITLE, 58.0, 52.0, "BLINK  /  INVENTORY", COLOR_WHITE);
    InventoryCreateLabel(playerid, INV_SUBTITLE, 58.0, 76.0, "PERSONAL STORAGE     /     20 SLOTS", COLOR_GREY);
    InventoryCreateLabel(playerid, INV_SELECTED_INFO, 58.0, 99.0, "SELECT AN ITEM TO CONTINUE", COLOR_ORANGE);

    InventoryCreateBox(playerid, INV_INFO_BG, 462.0, 119.0, 126.0, 221.0, 0xFF111923);
    InventoryCreateLabel(playerid, INV_INFO_HEAD, 475.0, 132.0, "ITEM DETAILS", COLOR_ORANGE);
    InventoryCreateLabel(playerid, INV_INFO_NAME, 475.0, 164.0, "NO ITEM SELECTED", COLOR_WHITE);
    InventoryCreateLabel(playerid, INV_INFO_COUNT, 475.0, 188.0, "IN STOCK: --", COLOR_GREY);
    InventoryCreateLabel(playerid, INV_INFO_DESC, 475.0, 222.0, "Choose an item from\nthe inventory grid to\nview its information.", COLOR_GREY);
    InventoryCreateBox(playerid, INV_INFO_RULE, 475.0, 296.0, 100.0, 1.0, 0xFF354052);

    new Float:slotX[4] = {58.0, 158.0, 258.0, 358.0};
    new Float:slotY[5] = {119.0, 163.0, 207.0, 251.0, 295.0};
    for (new slot = 0; slot < INVENTORY_SLOT_COUNT; slot++)
    {
        new label[32];
        format(label, sizeof(label), "%02d  EMPTY", slot + 1);
        InventoryCreateButton(playerid, INVENTORY_SLOT_FIRST + slot,
            slotX[slot % 4], slotY[slot / 4], label,
            slotX[slot % 4] + 92.0, slotY[slot / 4] + 38.0,
            0x758195FF, 0x111923FF);
    }

    InventoryCreateButton(playerid, INV_USE, 475.0, 309.0, "USE ITEM",
        575.0, 334.0, COLOR_WHITE, 0xA52A42FF);
    InventoryCreateButton(playerid, INV_CLOSE, 559.0, 52.0, "X",
        588.0, 78.0, COLOR_WHITE, 0x3A1722FF);
    InventoryCreateLabel(playerid, INV_FOOTER, 58.0, 376.0, "BLINK RUSSIA     /     CLICK A SLOT TO INSPECT     /     ESC TO CLOSE", COLOR_GREY);

    gInventoryTDReady[playerid] = true;
    gInventoryOpen[playerid] = false;
    gInventorySelectedSlot[playerid] = -1;
    return 1;
}

stock HideInventory(playerid)
{
    if (!gInventoryTDReady[playerid] || !gInventoryOpen[playerid]) return 0;
    gInventoryOpen[playerid] = false;
    for (new i = 0; i < INV_TD_COUNT; i++)
        PlayerTextDrawHide(playerid, gInventoryTD[playerid][i]);
    CancelSelectTextDraw(playerid);
    return 1;
}

stock DestroyInventoryTextDraw(playerid)
{
    if (!gInventoryTDReady[playerid]) return 0;
    if (gInventoryOpen[playerid]) CancelSelectTextDraw(playerid);
    gInventoryOpen[playerid] = false;
    for (new i = 0; i < INV_TD_COUNT; i++)
        PlayerTextDrawDestroy(playerid, gInventoryTD[playerid][i]);
    gInventoryTDReady[playerid] = false;
    gInventorySelectedSlot[playerid] = -1;
    return 1;
}

stock UseInventoryItemSlot(playerid, slot)
{
    if (!IsValidLoggedPlayer(playerid) || slot < 0 || slot >= INVENTORY_SLOT_COUNT)
        return 0;
    new itemid = gItemID[playerid][slot];
    if (itemid <= 0 || gItemAmount[playerid][slot] <= 0)
        return SendClientMessage(playerid, COLOR_RED, "This inventory slot is empty."), 0;

    switch (itemid)
    {
        case ITEM_WATER:
        {
            if (!RemoveItem(playerid, ITEM_WATER, 1)) return 0;
            gThirst[playerid] = 100;
            SendClientMessage(playerid, COLOR_GREEN, "You drank water.");
        }
        case ITEM_FOOD:
        {
            if (!RemoveItem(playerid, ITEM_FOOD, 1)) return 0;
            gHunger[playerid] = 100;
            SendClientMessage(playerid, COLOR_GREEN, "You ate some food.");
        }
        case ITEM_REPAIR_KIT:
        {
            if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
                return SendClientMessage(playerid, COLOR_RED, "You must be the driver to repair a vehicle."), 0;
            if (!RemoveItem(playerid, ITEM_REPAIR_KIT, 1)) return 0;
            new vehicleid = GetPlayerVehicleID(playerid);
            RepairVehicle(vehicleid);
            SetVehicleHealth(vehicleid, 1000.0);
            SendClientMessage(playerid, COLOR_GREEN, "Your vehicle has been repaired.");
        }
        default:
        {
            SendClientMessage(playerid, COLOR_ORANGE, "This item has no usable action yet.");
            return 0;
        }
    }

    if (gInventorySelectedSlot[playerid] == slot && gItemID[playerid][slot] == 0)
        gInventorySelectedSlot[playerid] = -1;
    SaveCharacter(playerid);
    RefreshInventoryTextDraw(playerid);
    return 1;
}

stock ShowInventory(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;

    if (gRadioOpen[playerid])
    {
        gRadioOpen[playerid] = false;
        for (new i = 0; i < RADIO_COUNT; i++)
            PlayerTextDrawHide(playerid, gRadioTD[playerid][i]);
        CancelSelectTextDraw(playerid);
    }

    if (!gInventoryTDReady[playerid]) CreateInventoryTextDraw(playerid);
    if (gInventoryOpen[playerid]) return HideInventory(playerid);

    gInventoryOpen[playerid] = true;
    gInventorySelectedSlot[playerid] = -1;
    RefreshInventoryTextDraw(playerid);
    SelectTextDraw(playerid, COLOR_ORANGE);
    for (new i = 0; i < INV_TD_COUNT; i++)
        PlayerTextDrawShow(playerid, gInventoryTD[playerid][i]);
    return 1;
}

stock CreatePlayerNameTag(playerid)
{
    if (gNameTagReady[playerid]) Delete3DTextLabel(gNameTag[playerid]);
    new name[MAX_PLAYER_NAME], label[160], Float:health;
    GetPlayerName(playerid, name, sizeof(name));
    GetPlayerHealth(playerid, health);
    format(label, sizeof(label), "{FFFFFF}%s {FF7900}(%d)\n{FF7900}HP: {FFFFFF}%.0f/100", name, playerid, health);
    gNameTag[playerid] = Create3DTextLabel(label, COLOR_WHITE, 0.0, 0.0, 0.0, 20.0, 0, 1);
    Attach3DTextLabelToPlayer(gNameTag[playerid], playerid, 0.0, 0.0, 0.35);
    gNameTagReady[playerid] = true;
    return 1;
}

stock SetActionTag(playerid, const action[])
{
    if (gActionTimer[playerid] != 0) KillTimer(gActionTimer[playerid]);
    if (gActionTagReady[playerid]) Delete3DTextLabel(gActionTag[playerid]);
    new label[144];
    format(label, sizeof(label), "{FF7900}%s", action);
    gActionTag[playerid] = Create3DTextLabel(label, COLOR_ORANGE, 0.0, 0.0, 0.0, 15.0, 0, 1);
    Attach3DTextLabelToPlayer(gActionTag[playerid], playerid, 0.0, 0.0, 0.70);
    gActionTagReady[playerid] = true;
    gActionTimer[playerid] = SetTimerEx("ClearActionTag", 5000, false, "i", playerid);
    return 1;
}

public ClearActionTag(playerid)
{
    gActionTimer[playerid] = 0;
    if (playerid >= 0 && playerid < MAX_PLAYERS && gActionTagReady[playerid])
    {
        Delete3DTextLabel(gActionTag[playerid]);
        gActionTagReady[playerid] = false;
    }
    return 1;
}

public ClearChatTag(playerid)
{
    gChatTagTimer[playerid] = 0;
    if (playerid >= 0 && playerid < MAX_PLAYERS && gChatTagReady[playerid])
    {
        Delete3DTextLabel(gChatTag[playerid]);
        gChatTagReady[playerid] = false;
    }
    return 1;
}

stock DestroyPlayerTags(playerid)
{
    if (gActionTimer[playerid] != 0) KillTimer(gActionTimer[playerid]);
    if (gChatTagTimer[playerid] != 0) KillTimer(gChatTagTimer[playerid]);
    if (gNameTagReady[playerid]) Delete3DTextLabel(gNameTag[playerid]);
    if (gActionTagReady[playerid]) Delete3DTextLabel(gActionTag[playerid]);
    if (gChatTagReady[playerid]) Delete3DTextLabel(gChatTag[playerid]);
    gNameTagReady[playerid] = false;
    gActionTagReady[playerid] = false;
    gChatTagReady[playerid] = false;
    gActionTimer[playerid] = 0;
    gChatTagTimer[playerid] = 0;
    return 1;
}

// ---------------------------------------------------------------------------
// Mobile-compatible vehicle radio and turn-signal indicators.
// ---------------------------------------------------------------------------

stock StartVehicleRadioForPlayer(playerid, vehicleid)
{
    if (!IsPlayerConnected(playerid) || vehicleid <= 0 || vehicleid >= MAX_VEHICLES)
        return 0;
    if (GetPlayerVehicleID(playerid) != vehicleid)
        return 0;
    if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER && GetPlayerState(playerid) != PLAYER_STATE_PASSENGER)
        return 0;
    new stationid = gVehicleRadioStation[vehicleid];
    if (stationid <= 0 || stationid > gRadioStationCount)
        return 0;
    new url[RADIO_URL_BUFFER_SIZE + 1];
    GetRadioStationURL(stationid, url, sizeof(url));
    if (!strlen(url)) return 0;
    StopAudioStreamForPlayer(playerid);
    return PlayAudioStreamForPlayer(playerid, url);
}

stock RefreshVehicleRadioAudio(vehicleid)
{
    if (vehicleid <= 0 || vehicleid >= MAX_VEHICLES) return 0;
    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
    {
        if (!IsPlayerConnected(playerid)) continue;
        if (GetPlayerVehicleID(playerid) != vehicleid) continue;
        if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER && GetPlayerState(playerid) != PLAYER_STATE_PASSENGER) continue;
        StopAudioStreamForPlayer(playerid);
        StartVehicleRadioForPlayer(playerid, vehicleid);
    }
    return 1;
}

stock UpdateTurnSignalLabel(vehicleid)
{
    if (vehicleid <= 0 || vehicleid >= MAX_VEHICLES) return 0;
    if (gTurnSignalState[vehicleid] == TURN_SIGNAL_NONE)
    {
        if (gTurnSignalLabelReady[vehicleid])
        {
            Delete3DTextLabel(gTurnSignalLabel[vehicleid]);
            gTurnSignalLabelReady[vehicleid] = false;
        }
        return 1;
    }
    if (!IsValidVehicle(vehicleid)) return 0;
    if (!gTurnSignalLabelReady[vehicleid])
    {
        gTurnSignalLabel[vehicleid] = Create3DTextLabel(" ", 0xFFFFB84D, 0.0, 0.0, 0.0,
            35.0, GetVehicleVirtualWorld(vehicleid), 0);
        if (gTurnSignalLabel[vehicleid] == Text3D:INVALID_3DTEXT_ID) return 0;
        Attach3DTextLabelToVehicle(gTurnSignalLabel[vehicleid], vehicleid, 0.0, 0.0, 1.65);
        gTurnSignalLabelReady[vehicleid] = true;
    }
    new label[48];
    if (!gTurnSignalPhase[vehicleid]) label[0] = EOS;
    else if (gTurnSignalState[vehicleid] == TURN_SIGNAL_LEFT) format(label, sizeof(label), "<<< LEFT SIGNAL");
    else if (gTurnSignalState[vehicleid] == TURN_SIGNAL_RIGHT) format(label, sizeof(label), "RIGHT SIGNAL >>>");
    else format(label, sizeof(label), "!!! HAZARD !!!");
    Update3DTextLabelText(gTurnSignalLabel[vehicleid], 0xFFFFB84D, label);
    return 1;
}

public UpdateTurnSignalLabels()
{
    for (new vehicleid = 1; vehicleid < MAX_VEHICLES; vehicleid++)
    {
        if (gTurnSignalState[vehicleid] == TURN_SIGNAL_NONE) continue;
        gTurnSignalPhase[vehicleid] = !gTurnSignalPhase[vehicleid];
        UpdateTurnSignalLabel(vehicleid);
    }
    return 1;
}

stock ClearVehicleTurnSignal(vehicleid)
{
    if (vehicleid <= 0 || vehicleid >= MAX_VEHICLES) return 0;
    gTurnSignalState[vehicleid] = TURN_SIGNAL_NONE;
    gTurnSignalOwner[vehicleid] = INVALID_PLAYER_ID;
    gTurnSignalPhase[vehicleid] = false;
    UpdateTurnSignalLabel(vehicleid);
    return 1;
}

stock SetPlayerVehicleTurnSignal(playerid, signalState)
{
    if (!IsValidLoggedPlayer(playerid) || GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return 0;
    new vehicleid = GetPlayerVehicleID(playerid);
    if (vehicleid <= 0 || vehicleid >= MAX_VEHICLES) return 0;
    if (signalState < TURN_SIGNAL_NONE || signalState > TURN_SIGNAL_HAZARD) return 0;
    if (signalState == TURN_SIGNAL_NONE) return ClearVehicleTurnSignal(vehicleid);
    gTurnSignalState[vehicleid] = signalState;
    gTurnSignalOwner[vehicleid] = playerid;
    gTurnSignalPhase[vehicleid] = true;
    UpdateTurnSignalLabel(vehicleid);
    return 1;
}

stock SetVehicleRadioStation(playerid, stationid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
    {
        SendClientMessage(playerid, COLOR_RED, "Управлять радио может только водитель.");
        return 0;
    }
    if (stationid < 0 || stationid > gRadioStationCount)
        return SendClientMessage(playerid, COLOR_RED, "Эта радиостанция не настроена в music.json."), 0;
    new vehicleid = GetPlayerVehicleID(playerid);
    if (vehicleid <= 0 || vehicleid >= MAX_VEHICLES) return 0;
    gVehicleRadioStation[vehicleid] = stationid;
    gVehicleRadioDriver[vehicleid] = playerid;
    if (stationid > 0)
    {
        gVehicleRadioLastStation[vehicleid] = stationid;
        gVehicleRadioStartedAt[vehicleid] = GetTickCount();
    }
    else gVehicleRadioStartedAt[vehicleid] = 0;
    if (stationid > 0)
        gRadioPage[playerid] = (stationid - 1) / RADIO_BUTTON_COUNT;
    RefreshVehicleRadioAudio(vehicleid);
    if (stationid == 0) SendClientMessage(playerid, COLOR_ORANGE, "Автомобильное радио выключено.");
    else SendClientMessage(playerid, COLOR_ORANGE, "Станция изменена. Игроки поблизости слышат звук автомобиля.");
    return 1;
}

stock RadioChangeStation(playerid, direction)
{
    if (!IsValidLoggedPlayer(playerid) || GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
        return SendClientMessage(playerid, COLOR_RED, "Управлять радио может только водитель."), 0;
    new vehicleid = GetPlayerVehicleID(playerid);
    if (gRadioStationCount <= 0)
        return SendClientMessage(playerid, COLOR_RED, "В music.json нет доступных радиостанций."), 0;

    new station = gVehicleRadioStation[vehicleid];
    if (station == 0) station = gVehicleRadioLastStation[vehicleid];
    if (station < 1 || station > gRadioStationCount) station = 1;
    station += direction;
    if (station < 1) station = gRadioStationCount;
    if (station > gRadioStationCount) station = 1;
    return SetVehicleRadioStation(playerid, station);
}

stock RadioCreateBox(playerid, index, Float:x, Float:y, Float:w, Float:h, color)
{
    gRadioTD[playerid][index] = CreatePlayerTextDraw(playerid, x, y, " ");
    PlayerTextDrawFont(playerid, gRadioTD[playerid][index], 1);
    PlayerTextDrawLetterSize(playerid, gRadioTD[playerid][index], 0.0, 1.0);
    PlayerTextDrawUseBox(playerid, gRadioTD[playerid][index], 1);
    PlayerTextDrawBoxColor(playerid, gRadioTD[playerid][index], color);
    PlayerTextDrawTextSize(playerid, gRadioTD[playerid][index], x + w, y + h);
    return 1;
}

stock RadioCreateLabel(playerid, index, Float:x, Float:y, const label[], color)
{
    gRadioTD[playerid][index] = CreatePlayerTextDraw(playerid, x, y, label);
    PlayerTextDrawFont(playerid, gRadioTD[playerid][index], 1);
    PlayerTextDrawLetterSize(playerid, gRadioTD[playerid][index], 0.22, 1.0);
    PlayerTextDrawColor(playerid, gRadioTD[playerid][index], color);
    PlayerTextDrawSetOutline(playerid, gRadioTD[playerid][index], 1);
    PlayerTextDrawSetProportional(playerid, gRadioTD[playerid][index], 1);
    return 1;
}

stock RadioCreateButton(playerid, index, Float:x, Float:y, const label[], Float:right, Float:bottom)
{
    gRadioTD[playerid][index] = CreatePlayerTextDraw(playerid, x, y, label);
    PlayerTextDrawFont(playerid, gRadioTD[playerid][index], 1);
    PlayerTextDrawLetterSize(playerid, gRadioTD[playerid][index], 0.20, 1.0);
    PlayerTextDrawColor(playerid, gRadioTD[playerid][index], COLOR_WHITE);
    PlayerTextDrawSetOutline(playerid, gRadioTD[playerid][index], 1);
    PlayerTextDrawUseBox(playerid, gRadioTD[playerid][index], 1);
    PlayerTextDrawBoxColor(playerid, gRadioTD[playerid][index], 0x222C3AFF);
    PlayerTextDrawTextSize(playerid, gRadioTD[playerid][index], right, bottom);
    PlayerTextDrawSetSelectable(playerid, gRadioTD[playerid][index], 1);
    return 1;
}

stock CreateRadioTablet(playerid)
{
    if (gRadioTDReady[playerid]) return 1;

    RadioCreateBox(playerid, RADIO_BG, 54.0, 62.0, 532.0, 320.0, 0xF0070B12);
    RadioCreateBox(playerid, RADIO_TOP, 54.0, 62.0, 532.0, 3.0, 0xE32645FF);
    RadioCreateBox(playerid, RADIO_NOW_BG, 76.0, 139.0, 218.0, 138.0, 0xFF111923);
    RadioCreateBox(playerid, RADIO_LIST_BG, 308.0, 139.0, 256.0, 138.0, 0xFF111923);
    RadioCreateBox(playerid, RADIO_CONTROL_BG, 76.0, 291.0, 488.0, 54.0, 0xFF111923);
    RadioCreateLabel(playerid, RADIO_TITLE, 78.0, 78.0, "BLINK  /  RADIO", COLOR_WHITE);
    RadioCreateLabel(playerid, RADIO_SUBTITLE, 78.0, 101.0, "LOADING MUSIC.JSON PLAYLIST...", COLOR_GREY);
    RadioCreateLabel(playerid, RADIO_STATUS, 410.0, 83.0, "STANDBY", COLOR_ORANGE);
    RadioCreateLabel(playerid, RADIO_NOW, 92.0, 158.0, "NOW PLAYING\nRADIO OFF", COLOR_WHITE);
    RadioCreateLabel(playerid, RADIO_MODE, 92.0, 218.0, "IN-CAR AUDIO\nDRIVER CONTROL", COLOR_GREY);
    RadioCreateButton(playerid, RADIO_1, 326.0, 157.0, "01   EMPTY SLOT", 548.0, 188.0);
    RadioCreateButton(playerid, RADIO_2, 326.0, 198.0, "02   EMPTY SLOT", 548.0, 229.0);
    RadioCreateButton(playerid, RADIO_3, 326.0, 239.0, "03   EMPTY SLOT", 548.0, 270.0);
    RadioCreateButton(playerid, RADIO_PREV, 92.0, 306.0, "PREV PAGE", 187.0, 331.0);
    RadioCreateButton(playerid, RADIO_PLAY, 198.0, 306.0, "PLAY / RESUME", 330.0, 331.0);
    RadioCreateButton(playerid, RADIO_NEXT, 341.0, 306.0, "NEXT PAGE", 436.0, 331.0);
    RadioCreateButton(playerid, RADIO_STOP, 447.0, 306.0, "POWER OFF", 548.0, 331.0);
    RadioCreateButton(playerid, RADIO_CLOSE, 550.0, 78.0, "X", 573.0, 100.0);
    RadioCreateLabel(playerid, RADIO_FOOTER, 78.0, 356.0, "MP3 STREAM     /     PASSENGERS LISTEN AUTOMATICALLY", COLOR_GREY);

    gRadioTDReady[playerid] = true;
    return 1;
}

stock RefreshRadioTablet(playerid)
{
    if (!gRadioTDReady[playerid] || !gRadioOpen[playerid]) return 0;
    new station = 0, vehicleid = 0, stationName[64], text[96];
    if (IsPlayerInAnyVehicle(playerid))
    {
        vehicleid = GetPlayerVehicleID(playerid);
        station = gVehicleRadioStation[vehicleid];
        GetRadioStationName(station > 0 ? station : gVehicleRadioLastStation[vehicleid], stationName, sizeof(stationName));
        if (station > 0) format(text, sizeof(text), "NOW PLAYING\n%s", stationName);
        else format(text, sizeof(text), "NOW PLAYING\nRADIO OFF");
        if (GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
            PlayerTextDrawSetString(playerid, gRadioTD[playerid][RADIO_MODE], "3D VEHICLE AUDIO\nDRIVER CONTROL");
        else
            PlayerTextDrawSetString(playerid, gRadioTD[playerid][RADIO_MODE], "IN-CAR AUDIO\nLISTEN ONLY");
    }
    else
    {
        format(text, sizeof(text), "NOW PLAYING\nNO VEHICLE LINK");
        PlayerTextDrawSetString(playerid, gRadioTD[playerid][RADIO_MODE], "ENTER A VEHICLE\nTO CONNECT");
    }
    PlayerTextDrawSetString(playerid, gRadioTD[playerid][RADIO_NOW], text);
    PlayerTextDrawSetString(playerid, gRadioTD[playerid][RADIO_STATUS], station > 0 ? "LIVE  /  STREAMING" : "STANDBY  /  SELECT STATION");

    new pageCount = (gRadioStationCount + RADIO_BUTTON_COUNT - 1) / RADIO_BUTTON_COUNT;
    if (pageCount <= 0) gRadioPage[playerid] = 0;
    else if (gRadioPage[playerid] >= pageCount) gRadioPage[playerid] = 0;

    new pageStart = gRadioPage[playerid] * RADIO_BUTTON_COUNT;
    new pageEnd = pageStart + RADIO_BUTTON_COUNT;
    if (pageEnd > gRadioStationCount) pageEnd = gRadioStationCount;

    new pageLabel[64];
    if (gRadioStationCount > 0)
        format(pageLabel, sizeof(pageLabel), "STATIONS %02d-%02d / %02d", pageStart + 1, pageEnd, gRadioStationCount);
    else
        format(pageLabel, sizeof(pageLabel), "NO STATIONS CONFIGURED");
    PlayerTextDrawSetString(playerid, gRadioTD[playerid][RADIO_SUBTITLE], pageLabel);

    for (new slot = 0; slot < RADIO_BUTTON_COUNT; slot++)
    {
        new label[BR_MUSIC_NAME_LEN + 8];
        new stationid = pageStart + slot + 1;
        if (stationid <= gRadioStationCount)
            format(label, sizeof(label), "%02d   %s", stationid, gRadioStationName[stationid - 1]);
        else
            format(label, sizeof(label), "%02d   EMPTY SLOT", stationid);

        PlayerTextDrawSetString(playerid, gRadioTD[playerid][RADIO_1 + slot], label);
        PlayerTextDrawBoxColor(playerid, gRadioTD[playerid][RADIO_1 + slot],
            station == stationid ? 0x9E213BFF : 0x222C3AFF);
    }
    return 1;
}

stock RadioChangePage(playerid, direction)
{
    if (!IsValidLoggedPlayer(playerid) || !gRadioOpen[playerid]) return 0;

    new pageCount = (gRadioStationCount + RADIO_BUTTON_COUNT - 1) / RADIO_BUTTON_COUNT;
    if (pageCount <= 0)
        return SendClientMessage(playerid, COLOR_RED, "В music.json нет доступных треков."), 0;

    gRadioPage[playerid] += direction;
    if (gRadioPage[playerid] < 0) gRadioPage[playerid] = pageCount - 1;
    if (gRadioPage[playerid] >= pageCount) gRadioPage[playerid] = 0;
    RefreshRadioTablet(playerid);
    return 1;
}

stock ShowRadioTablet(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (gInventoryOpen[playerid]) HideInventory(playerid);
    if (!IsPlayerInAnyVehicle(playerid))
        return SendClientMessage(playerid, COLOR_RED, "Сядьте в транспорт, чтобы открыть радио."), 0;
    if (!gRadioTDReady[playerid]) CreateRadioTablet(playerid);
    if (gRadioOpen[playerid])
    {
        gRadioOpen[playerid] = false;
        for (new i = 0; i < RADIO_COUNT; i++) PlayerTextDrawHide(playerid, gRadioTD[playerid][i]);
        CancelSelectTextDraw(playerid);
        return 1;
    }
    gRadioOpen[playerid] = true;
    new vehicleid = GetPlayerVehicleID(playerid);
    new currentStation = gVehicleRadioStation[vehicleid] > 0
        ? gVehicleRadioStation[vehicleid] : gVehicleRadioLastStation[vehicleid];
    if (currentStation > 0)
        gRadioPage[playerid] = (currentStation - 1) / RADIO_BUTTON_COUNT;
    RefreshRadioTablet(playerid);
    SelectTextDraw(playerid, COLOR_ORANGE);
    for (new i = 0; i < RADIO_COUNT; i++) PlayerTextDrawShow(playerid, gRadioTD[playerid][i]);
    return 1;
}

stock DestroyRadioTablet(playerid)
{
    if (!gRadioTDReady[playerid]) return 0;
    if (gRadioOpen[playerid]) CancelSelectTextDraw(playerid);
    for (new i = 0; i < RADIO_COUNT; i++) PlayerTextDrawDestroy(playerid, gRadioTD[playerid][i]);
    gRadioTDReady[playerid] = false;
    gRadioOpen[playerid] = false;
    gRadioPage[playerid] = 0;
    return 1;
}

// ---------------------------------------------------------------------------
// Fuel, businesses and world properties
// ---------------------------------------------------------------------------

stock SetVehicleFuel(vehicleid, Float:fuel)
{
    if (vehicleid <= 0 || vehicleid >= MAX_VEHICLES) return 0;
    if (fuel < 0.0) fuel = 0.0;
    if (fuel > 100.0) fuel = 100.0;
    gVehicleFuel[vehicleid] = fuel;
    gVehicleFuelReady[vehicleid] = true;
    gVehicleFuelSeconds[vehicleid] = 0;
    return 1;
}

stock FindNearestHouse(playerid, Float:range)
{
    new found = -1;
    new Float:best = range;
    for (new i = 0; i < gHouseCount; i++)
    {
        new Float:distance = GetPlayerDistanceFromPoint(playerid, gHouseX[i], gHouseY[i], gHouseZ[i]);
        if (distance <= best) { best = distance; found = i; }
    }
    return found;
}

stock FindNearestBusiness(playerid, Float:range)
{
    new found = -1;
    new Float:best = range;
    for (new i = 0; i < gBusinessCount; i++)
    {
        new Float:distance = GetPlayerDistanceFromPoint(playerid, gBusinessX[i], gBusinessY[i], gBusinessZ[i]);
        if (distance <= best) { best = distance; found = i; }
    }
    return found;
}

stock RefreshHouseLabel(index)
{
    if (index < 0 || index >= gHouseCount) return 0;
    if (gHouseLabel[index] != Text3D:INVALID_3DTEXT_ID) Delete3DTextLabel(gHouseLabel[index]);
    new label[128];
    if (gHouseOwner[index] == 0)
        format(label, sizeof(label), "Дом №%d\n{00FF00}Свободен\nЦена: $%d\n/house", gHouseDBID[index], gHousePrice[index]);
    else
        format(label, sizeof(label), "Дом №%d\n{FF7900}Владелец ID: %d\n/house", gHouseDBID[index], gHouseOwner[index]);
    gHouseLabel[index] = Create3DTextLabel(label, COLOR_WHITE, gHouseX[index], gHouseY[index], gHouseZ[index] + 0.5, 15.0, 0, 1);
    return 1;
}

stock RefreshBusinessLabel(index)
{
    if (index < 0 || index >= gBusinessCount) return 0;
    if (gBusinessLabel[index] != Text3D:INVALID_3DTEXT_ID) Delete3DTextLabel(gBusinessLabel[index]);
    new label[128];
    if (gBusinessOwner[index] == 0)
        format(label, sizeof(label), "Бизнес №%d\n{00FF00}Свободен\nЦена: $%d\n/buybiz", gBusinessDBID[index], gBusinessPrice[index]);
    else
        format(label, sizeof(label), "Бизнес №%d\n{FF7900}Владелец ID: %d\nКасса: $%d", gBusinessDBID[index], gBusinessOwner[index], gBusinessSafe[index]);
    gBusinessLabel[index] = Create3DTextLabel(label, COLOR_WHITE, gBusinessX[index], gBusinessY[index], gBusinessZ[index] + 0.5, 15.0, 0, 1);
    return 1;
}

public OnHouseListLoaded()
{
    new rows;
    cache_get_row_count(rows);
    gHouseCount = 0;
    for (new row = 0; row < rows && gHouseCount < MAX_HOUSES; row++)
    {
        new i = gHouseCount;
        cache_get_value_name_int(row, "id", gHouseDBID[i]);
        cache_get_value_name_int(row, "owner_id", gHouseOwner[i]);
        cache_get_value_name_int(row, "price", gHousePrice[i]);
        cache_get_value_name_int(row, "interior", gHouseInterior[i]);
        cache_get_value_name_int(row, "locked", gHouseLocked[i]);
        cache_get_value_name_float(row, "x", gHouseX[i]);
        cache_get_value_name_float(row, "y", gHouseY[i]);
        cache_get_value_name_float(row, "z", gHouseZ[i]);
        cache_get_value_name_float(row, "a", gHouseA[i]);
        cache_get_value_name_float(row, "int_x", gHouseIntX[i]);
        cache_get_value_name_float(row, "int_y", gHouseIntY[i]);
        cache_get_value_name_float(row, "int_z", gHouseIntZ[i]);
        cache_get_value_name_float(row, "int_a", gHouseIntA[i]);
        gHousePickup[i] = CreatePickup(HOUSE_PICKUP_MODEL, 1, gHouseX[i], gHouseY[i], gHouseZ[i], -1);
        gHouseLabel[i] = Text3D:INVALID_3DTEXT_ID;
        RefreshHouseLabel(i);
        gHouseCount++;
    }
    printf("[Blink Russia] Loaded %d houses.", gHouseCount);
    return 1;
}

public OnBusinessListLoaded()
{
    new rows;
    cache_get_row_count(rows);
    gBusinessCount = 0;
    for (new row = 0; row < rows && gBusinessCount < MAX_BUSINESSES; row++)
    {
        new i = gBusinessCount;
        cache_get_value_name_int(row, "id", gBusinessDBID[i]);
        cache_get_value_name_int(row, "owner_id", gBusinessOwner[i]);
        cache_get_value_name_int(row, "price", gBusinessPrice[i]);
        cache_get_value_name_int(row, "safe_money", gBusinessSafe[i]);
        cache_get_value_name_float(row, "x", gBusinessX[i]);
        cache_get_value_name_float(row, "y", gBusinessY[i]);
        cache_get_value_name_float(row, "z", gBusinessZ[i]);
        gBusinessPickup[i] = CreatePickup(BUSINESS_PICKUP_MODEL, 1, gBusinessX[i], gBusinessY[i], gBusinessZ[i], -1);
        gBusinessLabel[i] = Text3D:INVALID_3DTEXT_ID;
        RefreshBusinessLabel(i);
        gBusinessCount++;
    }
    printf("[Blink Russia] Loaded %d businesses.", gBusinessCount);
    return 1;
}

public UpdateBusinesses()
{
    if (g_SQL == MYSQL_INVALID_HANDLE) return 1;
    for (new i = 0; i < gBusinessCount; i++)
    {
        if (gBusinessOwner[i] <= 0) continue;
        if (gBusinessSafe[i] < 2000000000) gBusinessSafe[i] += 25;
        new query[160];
        mysql_format(g_SQL, query, sizeof(query), "UPDATE `businesses` SET `safe_money`=%d WHERE `id`=%d", gBusinessSafe[i], gBusinessDBID[i]);
        mysql_tquery(g_SQL, query);
    }
    return 1;
}

public UpdateVehicleFuel()
{
    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
    {
        if (!IsValidLoggedPlayer(playerid) || GetPlayerState(playerid) != PLAYER_STATE_DRIVER) continue;
        new vehicleid = GetPlayerVehicleID(playerid);
        if (vehicleid <= 0 || vehicleid >= MAX_VEHICLES) continue;
        if (!gVehicleFuelReady[vehicleid]) SetVehicleFuel(vehicleid, 100.0);
        new engine, lights, alarm, doors, bonnet, boot, objective;
        GetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);
        if (engine == VEHICLE_PARAMS_ON)
        {
            gVehicleFuelSeconds[vehicleid]++;
            if (gVehicleFuelSeconds[vehicleid] >= 60)
            {
                gVehicleFuelSeconds[vehicleid] = 0;
                if (gVehicleFuel[vehicleid] > 0.0) gVehicleFuel[vehicleid] -= 1.0;
            }
            if (gVehicleFuel[vehicleid] <= 0.0)
            {
                engine = VEHICLE_PARAMS_OFF;
                SetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);
                SendClientMessage(playerid, COLOR_RED, "В баке закончилось топливо. Двигатель заглушён.");
            }
        }
    }
    return 1;
}

// ---------------------------------------------------------------------------
// Authentication and persistent account data
// ---------------------------------------------------------------------------

stock RegisterAccount(playerid, const password[])
{
    new salt[33], hash[65], name[MAX_PLAYER_NAME], query[768];
    for (new i = 0; i < 32; i++) salt[i] = SALT_CHARS[random(sizeof(SALT_CHARS) - 1)];
    salt[32] = EOS;
    SHA256_PassHash(password, salt, hash, sizeof(hash));
    GetPlayerName(playerid, name, sizeof(name));
    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO `accounts` (`username`,`password_hash`,`password_salt`,`cash`,`bank`,`skin`,`pos_x`,`pos_y`,`pos_z`,`pos_a`,`admin_level`,`faction_id`,`faction_rank`,`job_id`,`level`,`experience`,`hunger`,`thirst`,`car_license`,`weapon_license`) VALUES ('%e','%e','%e',%d,%d,0,%f,%f,%f,%f,0,0,0,0,1,0,100,100,0,0)",
        name, hash, salt, START_CASH, START_BANK, gBRServerSpawnX, gBRServerSpawnY, gBRServerSpawnZ, gBRServerSpawnA);
    mysql_tquery(g_SQL, query, "OnAccountRegistered", "ii", playerid, gSessionToken[playerid]);
    return 1;
}

stock StartInventoryLoad(playerid)
{
    new query[192];
    mysql_format(g_SQL, query, sizeof(query), "SELECT `item_id`,`amount` FROM `player_items` WHERE `account_id`=%d", gAccountID[playerid]);
    mysql_tquery(g_SQL, query, "OnInventoryLoaded", "ii", playerid, gSessionToken[playerid]);
    return 1;
}

stock LoginPlayer(playerid)
{
    gAuthPending[playerid] = true;
    StartInventoryLoad(playerid);
    return 1;
}

public OnAccountCheck(playerid, sessionToken)
{
    if (!IsPlayerConnected(playerid) || gSessionToken[playerid] != sessionToken) return 1;
    gAuthPending[playerid] = false;
    new rows;
    cache_get_row_count(rows);
    if (rows > 0)
    {
        cache_get_value_name_int(0, "id", gAccountID[playerid]);
        cache_get_value_name(0, "password_hash", gPasswordHash[playerid], 65);
        cache_get_value_name(0, "password_salt", gPasswordSalt[playerid], 33);
        if (strlen(gPasswordHash[playerid]) != 64 || strlen(gPasswordSalt[playerid]) != 32)
        {
            SendClientMessage(playerid, COLOR_RED, "Повреждены данные авторизации аккаунта.");
            Kick(playerid);
            return 1;
        }
        cache_get_value_name_int(0, "cash", gCash[playerid]);
        cache_get_value_name_int(0, "bank", gBank[playerid]);
        cache_get_value_name_int(0, "donate", gDonate[playerid]);
        cache_get_value_name_int(0, "skin", gSkin[playerid]);
        cache_get_value_name_float(0, "pos_x", gPosX[playerid]);
        cache_get_value_name_float(0, "pos_y", gPosY[playerid]);
        cache_get_value_name_float(0, "pos_z", gPosZ[playerid]);
        cache_get_value_name_float(0, "pos_a", gPosA[playerid]);
        cache_get_value_name_int(0, "admin_level", gAdmin[playerid]);
        cache_get_value_name_int(0, "faction_id", gFaction[playerid]);
        cache_get_value_name_int(0, "faction_rank", gFactionRank[playerid]);
        cache_get_value_name_int(0, "job_id", gJob[playerid]);
        cache_get_value_name_int(0, "level", gLevel[playerid]);
        cache_get_value_name_int(0, "experience", gExperience[playerid]);
        cache_get_value_name_int(0, "hunger", gHunger[playerid]);
        cache_get_value_name_int(0, "thirst", gThirst[playerid]);
        cache_get_value_name_int(0, "car_license", gCarLicense[playerid]);
        cache_get_value_name_int(0, "weapon_license", gWeaponLicense[playerid]);
        cache_get_value_name_int(0, "muted_until", gMutedUntil[playerid]);
        cache_get_value_name_int(0, "banned_until", gBannedUntil[playerid]);
        new banReason[128];
        cache_get_value_name(0, "ban_reason", banReason, sizeof(banReason));

        if (gBannedUntil[playerid] > gettime())
        {
            new message[192];
            format(message, sizeof(message), "Аккаунт заблокирован до UNIX %d. Причина: %s", gBannedUntil[playerid], banReason);
            SendClientMessage(playerid, COLOR_RED, message);
            Kick(playerid);
            return 1;
        }
        if (gCash[playerid] < 0) gCash[playerid] = 0;
        if (gCash[playerid] > 2000000000) gCash[playerid] = 2000000000;
        if (gBank[playerid] < 0) gBank[playerid] = 0;
        if (gBank[playerid] > 2000000000) gBank[playerid] = 2000000000;
        if (gSkin[playerid] < 0 || gSkin[playerid] > 311 || gSkin[playerid] == 74) gSkin[playerid] = 0;
        if (gAdmin[playerid] < 0 || gAdmin[playerid] > MAX_ADMIN_LEVEL) gAdmin[playerid] = 0;
        if (gHunger[playerid] < 0 || gHunger[playerid] > 100) gHunger[playerid] = 100;
        if (gThirst[playerid] < 0 || gThirst[playerid] > 100) gThirst[playerid] = 100;
        if (gPosX[playerid] < -20000.0 || gPosX[playerid] > 20000.0 ||
            gPosY[playerid] < -20000.0 || gPosY[playerid] > 20000.0 ||
            gPosZ[playerid] < -1000.0 || gPosZ[playerid] > 5000.0 ||
            gPosA[playerid] < 0.0 || gPosA[playerid] > 360.0)
        {
            gPosX[playerid] = gBRServerSpawnX; gPosY[playerid] = gBRServerSpawnY;
            gPosZ[playerid] = gBRServerSpawnZ; gPosA[playerid] = gBRServerSpawnA;
        }
        ShowPlayerDialog(playerid, DIALOG_LOGIN, DIALOG_STYLE_PASSWORD,
            "{FF7900}Blink Russia | Авторизация", "Введите пароль от аккаунта:", "Войти", "Выход");
    }
    else
    {
        ShowPlayerDialog(playerid, DIALOG_REGISTER, DIALOG_STYLE_PASSWORD,
            "{FF7900}Blink Russia | Регистрация", "Создайте пароль (6-32 символа):", "Создать", "Выход");
    }
    return 1;
}

public OnAccountRegistered(playerid, sessionToken)
{
    if (!IsPlayerConnected(playerid) || gSessionToken[playerid] != sessionToken) return 1;
    gAuthPending[playerid] = false;
    gAccountID[playerid] = cache_insert_id();
    if (gAccountID[playerid] <= 0)
    {
        SendClientMessage(playerid, COLOR_RED, "Регистрация не удалась. Проверьте структуру базы данных.");
        Kick(playerid);
        return 1;
    }
    gCash[playerid] = START_CASH;
    gBank[playerid] = START_BANK;
    gDonate[playerid] = 0;
    gSkin[playerid] = 0;
    gAdmin[playerid] = 0;
    gFaction[playerid] = 0;
    gFactionRank[playerid] = 0;
    gJob[playerid] = 0;
    gLevel[playerid] = 1;
    gExperience[playerid] = 0;
    gHunger[playerid] = 100;
    gThirst[playerid] = 100;
    gPosX[playerid] = gBRServerSpawnX; gPosY[playerid] = gBRServerSpawnY;
    gPosZ[playerid] = gBRServerSpawnZ; gPosA[playerid] = gBRServerSpawnA;
    LoginPlayer(playerid);
    return 1;
}

public OnInventoryLoaded(playerid, sessionToken)
{
    if (!IsPlayerConnected(playerid) || gSessionToken[playerid] != sessionToken) return 1;
    for (new i = 0; i < MAX_INVENTORY_ITEMS; i++) { gItemID[playerid][i] = 0; gItemAmount[playerid][i] = 0; }
    new rows;
    cache_get_row_count(rows);
    new slot = 0;
    for (new row = 0; row < rows && slot < MAX_INVENTORY_ITEMS; row++)
    {
        cache_get_value_name_int(row, "item_id", gItemID[playerid][slot]);
        cache_get_value_name_int(row, "amount", gItemAmount[playerid][slot]);
        if (gItemAmount[playerid][slot] > 0) slot++;
    }
    gAuthPending[playerid] = false;
    gLoggedIn[playerid] = true;
    gInsideHouse[playerid] = -1;
    BR_IntegratedLogin(playerid);
    ResetPlayerMoney(playerid);
    GivePlayerMoney(playerid, gCash[playerid]);
    TogglePlayerSpectating(playerid, false);
    SetSpawnInfo(playerid, 0, gSkin[playerid], gPosX[playerid], gPosY[playerid], gPosZ[playerid], gPosA[playerid], 0, 0, 0, 0, 0, 0);
    SpawnPlayer(playerid);
    CreatePlayerNameTag(playerid);
    new name[MAX_PLAYER_NAME], message[128];
    GetPlayerName(playerid, name, sizeof(name));
    format(message, sizeof(message), "Добро пожаловать, %s. Используйте /help для списка команд.", name);
    SendClientMessage(playerid, COLOR_ORANGE, message);
    SendClientMessage(playerid, COLOR_GREY, "Ваш персонаж загружен. Не забывайте сохраняться: /save.");
    return 1;
}

public OnVehiclePurchased(playerid, sessionToken, modelid, color1, color2, price, Float:x, Float:y, Float:z, Float:a)
{
    if (!IsPlayerConnected(playerid) || gSessionToken[playerid] != sessionToken) return 1;
    new dbid = cache_insert_id();
    if (dbid <= 0)
    {
        AddPlayerCash(playerid, price);
        SaveCharacter(playerid);
        SendClientMessage(playerid, COLOR_RED, "Не удалось оформить покупку транспорта. Деньги возвращены.");
        return 1;
    }
    new vehicleid = CreateVehicle(modelid, x, y, z, a, color1, color2, -1);
    if (vehicleid == INVALID_VEHICLE_ID)
    {
        SendClientMessage(playerid, COLOR_RED, "Транспорт сохранён в гараже, но сейчас достигнут лимит машин. Используйте /car позже.");
        SaveCharacter(playerid);
        return 1;
    }
    // SA-MP reuses vehicle IDs. Clear any old 3D plate state before assigning this car.
    RemoveAdminVehiclePlate(vehicleid);
    RemoveCustomVehiclePlate(vehicleid);
    gVehicleOwnerAccount[vehicleid] = gAccountID[playerid];
    gVehicleOwnerDBID[vehicleid] = dbid;
    gVehicleOwnerPlayer[vehicleid] = playerid;
    SetVehicleFuel(vehicleid, 100.0);
    LinkVehicleToInterior(vehicleid, GetPlayerInterior(playerid));
    SetVehicleVirtualWorld(vehicleid, GetPlayerVirtualWorld(playerid));
    PutPlayerInVehicle(playerid, vehicleid, 0);
    SaveCharacter(playerid);
    SendClientMessage(playerid, COLOR_GREEN, "Транспорт куплен и сохранён в базе данных.");
    return 1;
}

public OnVehicleSpawnLoaded(playerid, sessionToken)
{
    if (!IsPlayerConnected(playerid) || gSessionToken[playerid] != sessionToken || !gLoggedIn[playerid]) return 1;
    new rows;
    cache_get_row_count(rows);
    if (rows <= 0) return SendClientMessage(playerid, COLOR_RED, "В вашем гараже нет транспорта.");
    for (new vehicleid = 1; vehicleid < MAX_VEHICLES; vehicleid++)
        if (gVehicleOwnerAccount[vehicleid] == gAccountID[playerid])
            return SendClientMessage(playerid, COLOR_RED, "Ваш личный транспорт уже находится в мире.");
    new dbid, modelid, color1, color2, fuel;
    new plate[9], mileage;
    new Float:x, Float:y, Float:z, Float:a;
    cache_get_value_name_int(0, "id", dbid);
    cache_get_value_name_int(0, "model", modelid);
    cache_get_value_name_int(0, "color1", color1);
    cache_get_value_name_int(0, "color2", color2);
    cache_get_value_name_int(0, "fuel", fuel);
    cache_get_value_name_int(0, "mileage", mileage);
    cache_get_value_name(0, "plate", plate, sizeof(plate));
    cache_get_value_name_float(0, "x", x);
    cache_get_value_name_float(0, "y", y);
    cache_get_value_name_float(0, "z", z);
    cache_get_value_name_float(0, "a", a);
    if (modelid < 400 || modelid > 611) return SendClientMessage(playerid, COLOR_RED, "В базе обнаружена ошибка модели транспорта.");
    new vehicleid = CreateVehicle(modelid, x, y, z, a, color1, color2, -1);
    if (vehicleid == INVALID_VEHICLE_ID) return SendClientMessage(playerid, COLOR_RED, "Сейчас нет свободных слотов транспорта.");
    // Reset stale plate text on a recycled vehicle ID. The DB plate is applied below if present.
    RemoveAdminVehiclePlate(vehicleid);
    RemoveCustomVehiclePlate(vehicleid);
    gVehicleOwnerAccount[vehicleid] = gAccountID[playerid];
    gVehicleOwnerDBID[vehicleid] = dbid;
    gVehicleOwnerPlayer[vehicleid] = playerid;
    gBRGarageMileage[vehicleid] = float(mileage);
    if (strlen(plate) == 8) SetCustomVehiclePlate(vehicleid, plate);
    SetVehicleFuel(vehicleid, float(fuel));
    LinkVehicleToInterior(vehicleid, 0);
    SetVehicleVirtualWorld(vehicleid, 0);
    PutPlayerInVehicle(playerid, vehicleid, 0);
    SendClientMessage(playerid, COLOR_GREEN, "Ваш личный транспорт доставлен из гаража.");
    return 1;
}

public OnDonatePlateCharged(playerid, sessionToken, vehicleid, vehicleDBID, accountid, price, plate[])
{
    // The account row is charged only if it still owns the selected vehicle and has enough points.
    if (cache_affected_rows() != 1)
    {
        if (IsPlayerConnected(playerid) && gSessionToken[playerid] == sessionToken)
        {
            gDonatePurchasePending[playerid] = false;
            if (gDonate[playerid] < price)
                SendClientMessage(playerid, COLOR_RED, "\xcd\xe5\xe4\xee\xf1\xf2\xe0\xf2\xee\xf7\xed\xee\x20\xe4\xee\xed\xe0\xf2\x2d\xee\xf7\xea\xee\xe2\x2e");
            else
                SendClientMessage(playerid, COLOR_RED, "\xcd\xe5\x20\xf3\xe4\xe0\xeb\xee\xf1\xfc\x20\xf1\xef\xe8\xf1\xe0\xf2\xfc\x20\xe4\xee\xed\xe0\xf2\x2d\xee\xf7\xea\xe8\x2e\x20\xcf\xf0\xee\xe2\xe5\xf0\xfc\xf2\xe5\x20\xe2\xeb\xe0\xe4\xe5\xeb\xfc\xf6\xe0\x20\xec\xe0\xf8\xe8\xed\xfb\x20\xe8\x20\xf1\xee\xf1\xf2\xee\xff\xed\xe8\xe5\x20\xe1\xe0\xe7\xfb\x20\xe4\xe0\xed\xed\xfb\xf5\x2e");
            ResetDonatePlateFlow(playerid);
        }
        return 1;
    }

    new query[256];
    mysql_format(g_SQL, query, sizeof(query),
        "UPDATE `player_vehicles` SET `plate`='%e' WHERE `id`=%d AND `account_id`=%d",
        plate, vehicleDBID, accountid);
    mysql_tquery(g_SQL, query, "OnDonatePlateSaved", "iiiiiis",
        playerid, sessionToken, vehicleid, vehicleDBID, accountid, price, plate);
    return 1;
}

public OnDonatePlateSaved(playerid, sessionToken, vehicleid, vehicleDBID, accountid, price, plate[])
{
    if (cache_affected_rows() != 1)
    {
        // If the vehicle row could not be updated (for example, duplicate plate), refund the points.
        new refundQuery[160];
        mysql_format(g_SQL, refundQuery, sizeof(refundQuery),
            "UPDATE `accounts` SET `donate`=`donate`+%d WHERE `id`=%d", price, accountid);
        mysql_tquery(g_SQL, refundQuery);

        if (IsPlayerConnected(playerid) && gSessionToken[playerid] == sessionToken)
        {
            gDonatePurchasePending[playerid] = false;
            SendClientMessage(playerid, COLOR_RED, "\xdd\xf2\xee\xf2\x20\xed\xee\xec\xe5\xf0\x20\xf3\xe6\xe5\x20\xe7\xe0\xed\xff\xf2\x20\xe8\xeb\xe8\x20\xed\xe5\x20\xf3\xe4\xe0\xeb\xee\xf1\xfc\x20\xf1\xee\xf5\xf0\xe0\xed\xe8\xf2\xfc\x20\xe5\xe3\xee\x2e\x20\xc4\xee\xed\xe0\xf2\x2d\xee\xf7\xea\xe8\x20\xe2\xee\xe7\xe2\xf0\xe0\xf9\xe5\xed\xfb\x2e");
            ResetDonatePlateFlow(playerid);
        }
        return 1;
    }

    // The vehicle can have been removed/reused while the asynchronous query was running.
    if (vehicleid > 0 && vehicleid < MAX_VEHICLES && IsValidVehicle(vehicleid) &&
        gVehicleOwnerAccount[vehicleid] == accountid && gVehicleOwnerDBID[vehicleid] == vehicleDBID)
    {
        SetCustomVehiclePlate(vehicleid, plate);
    }

    if (IsValidLoggedPlayer(playerid) && gSessionToken[playerid] == sessionToken && gAccountID[playerid] == accountid)
    {
        if (gDonate[playerid] >= price) gDonate[playerid] -= price;
        else gDonate[playerid] = 0;
        gDonatePurchasePending[playerid] = false;
        new message[144];
        format(message, sizeof(message), "\xcd\xee\xec\xe5\xf0\x20\x25\x73\x20\xf3\xf1\xf2\xe0\xed\xee\xe2\xeb\xe5\xed\x2e\x20\xce\xf1\xf2\xe0\xf2\xee\xea\x20\xe4\xee\xed\xe0\xf2\x2d\xee\xf7\xea\xee\xe2\x3a\x20\x25\x64\x2e", plate, gDonate[playerid]);
        SendClientMessage(playerid, COLOR_GREEN, message);
        ResetDonatePlateFlow(playerid);
    }
    return 1;
}

// ---------------------------------------------------------------------------
// CRMP map spawn configuration. The file is deliberately numeric-only so it
// does not depend on sscanf or third-party configuration plugins.
// ---------------------------------------------------------------------------
stock BR_LoadServerSpawn()
{
    new File:file = fopen("blink_spawn.cfg", io_read);
    if (!file) return 0;
    new line[64];
    if (fread(file, line, sizeof(line))) gBRServerSpawnX = floatstr(line);
    if (fread(file, line, sizeof(line))) gBRServerSpawnY = floatstr(line);
    if (fread(file, line, sizeof(line))) gBRServerSpawnZ = floatstr(line);
    if (fread(file, line, sizeof(line))) gBRServerSpawnA = floatstr(line);
    if (fread(file, line, sizeof(line))) gBRServerSpawnInterior = strval(line);
    if (fread(file, line, sizeof(line))) gBRServerSpawnWorld = strval(line);
    fclose(file);
    if (gBRServerSpawnX < -20000.0 || gBRServerSpawnX > 20000.0 ||
        gBRServerSpawnY < -20000.0 || gBRServerSpawnY > 20000.0 ||
        gBRServerSpawnZ < -1000.0 || gBRServerSpawnZ > 5000.0 ||
        gBRServerSpawnA < 0.0 || gBRServerSpawnA > 360.0)
    {
        print("[Blink Russia] Invalid blink_spawn.cfg; using compiled fallback spawn.");
        gBRServerSpawnX = SPAWN_X;
        gBRServerSpawnY = SPAWN_Y;
        gBRServerSpawnZ = SPAWN_Z;
        gBRServerSpawnA = SPAWN_A;
        gBRServerSpawnInterior = 0;
        gBRServerSpawnWorld = 0;
        return 0;
    }
    printf("[Blink Russia] CRMP spawn loaded: %.2f %.2f %.2f / int %d / vw %d.",
        gBRServerSpawnX, gBRServerSpawnY, gBRServerSpawnZ,
        gBRServerSpawnInterior, gBRServerSpawnWorld);
    return 1;
}

stock BR_SaveServerSpawn(playerid)
{
    if (!IsValidLoggedPlayer(playerid) || gAdmin[playerid] < 10)
        return BR_UINotify(playerid, "Требуется 10-й уровень администратора.", BR_UI_COLOR_RED), 0;
    GetPlayerPos(playerid, gBRServerSpawnX, gBRServerSpawnY, gBRServerSpawnZ);
    GetPlayerFacingAngle(playerid, gBRServerSpawnA);
    gBRServerSpawnInterior = GetPlayerInterior(playerid);
    gBRServerSpawnWorld = GetPlayerVirtualWorld(playerid);
    new File:file = fopen("blink_spawn.cfg", io_write);
    if (!file) return BR_UINotify(playerid, "Не удалось записать scriptfiles/blink_spawn.cfg.", BR_UI_COLOR_RED), 0;
    new line[64];
    format(line, sizeof(line), "%.4f\r\n", gBRServerSpawnX); fwrite(file, line);
    format(line, sizeof(line), "%.4f\r\n", gBRServerSpawnY); fwrite(file, line);
    format(line, sizeof(line), "%.4f\r\n", gBRServerSpawnZ); fwrite(file, line);
    format(line, sizeof(line), "%.2f\r\n", gBRServerSpawnA); fwrite(file, line);
    format(line, sizeof(line), "%d\r\n", gBRServerSpawnInterior); fwrite(file, line);
    format(line, sizeof(line), "%d\r\n", gBRServerSpawnWorld); fwrite(file, line);
    fclose(file);
    BR_UINotify(playerid, "Стартовая точка CRMP сохранена. Новые персонажи будут появляться здесь.", BR_UI_COLOR_GREEN);
    return 1;
}

// ---------------------------------------------------------------------------
// Gamemode callbacks
// ---------------------------------------------------------------------------

main() {}

public OnGameModeInit()
{
    SetGameModeText("Blink Russia RP | SA-MP 0.3.7");
    ShowNameTags(0);
    UsePlayerPedAnims();
    DisableInteriorEnterExits();

    BR_LoadServerSpawn();
    BR_LoadMusicConfig();

    AddPlayerClass(
        0,
        gBRServerSpawnX,
        gBRServerSpawnY,
        gBRServerSpawnZ,
        gBRServerSpawnA,
        0, 0, 0, 0, 0, 0
    );

    for (new vehicleid = 0; vehicleid < MAX_VEHICLES; vehicleid++)
    {
        gTurnSignalState[vehicleid] = TURN_SIGNAL_NONE;
        gTurnSignalOwner[vehicleid] = INVALID_PLAYER_ID;
        gVehicleRadioStation[vehicleid] = 0;
        gVehicleRadioLastStation[vehicleid] = 0;
        gVehicleRadioDriver[vehicleid] = INVALID_PLAYER_ID;
        gVehicleRadioStartedAt[vehicleid] = 0;
        gVehicleOwnerAccount[vehicleid] = 0;
        gVehicleOwnerDBID[vehicleid] = 0;
        gVehicleOwnerPlayer[vehicleid] = INVALID_PLAYER_ID;
        gVehicleFuelReady[vehicleid] = false;
        gVehicleNitro[vehicleid] = false;
    }

    for (new i = 0; i < MAX_REPORTS; i++)
    {
        gReportSender[i] = INVALID_PLAYER_ID;
    }

    g_SQL = mysql_connect(
        MYSQL_HOST,
        MYSQL_USER,
        MYSQL_PASSWORD,
        MYSQL_DATABASE
    );

    if (g_SQL == MYSQL_INVALID_HANDLE)
    {
        print("[Blink Russia] FATAL: MySQL handle is invalid.");
        SendRconCommand("exit");
        return 1;
    }

    if (mysql_errno(g_SQL) != 0)
    {
        printf(
            "[Blink Russia] FATAL: MySQL connection error %d.",
            mysql_errno(g_SQL)
        );

        mysql_close(g_SQL);
        g_SQL = MYSQL_INVALID_HANDLE;

        SendRconCommand("exit");
        return 1;
    }

    mysql_set_charset("utf8mb4", g_SQL);

    print("[Blink Russia] MySQL connected.");

    mysql_tquery(
        g_SQL,
        "SELECT * FROM `houses` ORDER BY `id` ASC",
        "OnHouseListLoaded"
    );

    mysql_tquery(
        g_SQL,
        "SELECT * FROM `businesses` ORDER BY `id` ASC",
        "OnBusinessListLoaded"
    );

    BR_IntegratedInit();

    // CEF
    BR_CEF_Init();

    SetTimer("UpdateAllPlayerTags", 1000, true);
    SetTimer("UpdateVehicleFuel", VEHICLE_FUEL_TICK, true);
    SetTimer("SaveAllPlayers", AUTOSAVE_INTERVAL, true);
    SetTimer("UpdateBusinesses", BUSINESS_TICK, true);
    SetTimer("UpdateTurnSignalLabels", 500, true);

    print("[Blink Russia] GameMode initialized.");
    
    CEF_AddResource("login");

    return 1;
}

public OnGameModeExit()
{
    SaveAllPlayers();
    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
    {
        if (IsPlayerConnected(playerid))
        {
            StopAudioStreamForPlayer(playerid);
            DestroyRadioTablet(playerid);
            DestroyInventoryTextDraw(playerid);
            DestroyPlayerTags(playerid);
        }
    }
    BR_IntegratedExit();
    for (new i = 0; i < gHouseCount; i++)
    {
        if (gHousePickup[i]) DestroyPickup(gHousePickup[i]);
        if (gHouseLabel[i] != Text3D:INVALID_3DTEXT_ID) Delete3DTextLabel(gHouseLabel[i]);
    }
    for (new i = 0; i < gBusinessCount; i++)
    {
        if (gBusinessPickup[i]) DestroyPickup(gBusinessPickup[i]);
        if (gBusinessLabel[i] != Text3D:INVALID_3DTEXT_ID) Delete3DTextLabel(gBusinessLabel[i]);
    }
    for (new vehicleid = 1; vehicleid < MAX_VEHICLES; vehicleid++)
    {
        RemoveAdminVehiclePlate(vehicleid);
        RemoveCustomVehiclePlate(vehicleid);
        ClearVehicleTurnSignal(vehicleid);
    }

    if (g_SQL != MYSQL_INVALID_HANDLE) mysql_close(g_SQL);
    return 1;
}

public OnPlayerConnect(playerid)
{
    gSessionToken[playerid]++;
    if (gSessionToken[playerid] <= 0) gSessionToken[playerid] = 1;
    gLoggedIn[playerid] = false;
    gAuthPending[playerid] = true;
    gLoginAttempts[playerid] = 0;
    gAccountID[playerid] = 0;
    gCash[playerid] = START_CASH;
    gBank[playerid] = START_BANK;
    gDonate[playerid] = 0;
    gSkin[playerid] = 0;
    gAdmin[playerid] = 0;
    gFaction[playerid] = 0;
    gFactionRank[playerid] = 0;
    gJob[playerid] = 0;
    gLevel[playerid] = 1;
    gExperience[playerid] = 0;
    gHunger[playerid] = 100;
    gThirst[playerid] = 100;
    gCarLicense[playerid] = 0;
    gWeaponLicense[playerid] = 0;
    gMutedUntil[playerid] = 0;
    gBannedUntil[playerid] = 0;
    gLastChatTick[playerid] = 0;
    gLastWorkTick[playerid] = 0;
    gAFKSeconds[playerid] = 0;
    gSurvivalSeconds[playerid] = 0;
    gInsideHouse[playerid] = -1;
    pOfferFrom[playerid] = INVALID_PLAYER_ID;
    gSpectating[playerid] = false;
    gSpectateID[playerid] = INVALID_PLAYER_ID;
    gNameTagReady[playerid] = false;
    gActionTagReady[playerid] = false;
    gChatTagReady[playerid] = false;
    gActionTimer[playerid] = 0;
    gChatTagTimer[playerid] = 0;
    gRadioTDReady[playerid] = false;
    gRadioOpen[playerid] = false;
    gRadioPage[playerid] = 0;
    gInventoryTDReady[playerid] = false;
    gInventoryOpen[playerid] = false;
    gInventorySelectedSlot[playerid] = -1;
    BR_IntegratedConnect(playerid);
    gAdminScooter[playerid] = INVALID_VEHICLE_ID;
    gScooterTimer[playerid] = 0;
    gLastAdminVehicle[playerid] = INVALID_VEHICLE_ID;
    gDonatePurchasePending[playerid] = false;
    ResetDonatePlateFlow(playerid);
    gPosX[playerid] = gBRServerSpawnX; gPosY[playerid] = gBRServerSpawnY;
    gPosZ[playerid] = gBRServerSpawnZ; gPosA[playerid] = gBRServerSpawnA;
    for (new i = 0; i < MAX_INVENTORY_ITEMS; i++) { gItemID[playerid][i] = 0; gItemAmount[playerid][i] = 0; }

    TogglePlayerSpectating(playerid, true);
    if (g_SQL == MYSQL_INVALID_HANDLE)
    {
        SendClientMessage(playerid, COLOR_RED, "База данных недоступна. Попробуйте позже.");
        Kick(playerid);
        return 1;
    }
    new name[MAX_PLAYER_NAME], query[512];
    GetPlayerName(playerid, name, sizeof(name));
    mysql_format(g_SQL, query, sizeof(query),
        "SELECT `id`,`password_hash`,`password_salt`,`cash`,`bank`,`donate`,`skin`,`pos_x`,`pos_y`,`pos_z`,`pos_a`,`admin_level`,`faction_id`,`faction_rank`,`job_id`,`level`,`experience`,`hunger`,`thirst`,`car_license`,`weapon_license`,`muted_until`,`banned_until`,`ban_reason` FROM `accounts` WHERE `username`='%e' LIMIT 1", name);
    mysql_tquery(g_SQL, query, "OnAccountCheck", "ii", playerid, gSessionToken[playerid]);
    return 1;
}

public OnPlayerDisconnect(playerid, reason)
{
    StopAudioStreamForPlayer(playerid);
    #pragma unused reason
    if (gLoggedIn[playerid])
    {
        SaveCharacter(playerid);
        for (new vehicleid = 1; vehicleid < MAX_VEHICLES; vehicleid++)
        {
            if (gVehicleOwnerAccount[vehicleid] != gAccountID[playerid] || gVehicleOwnerDBID[vehicleid] <= 0) continue;
            new Float:vx, Float:vy, Float:vz, Float:va, saveQuery[256];
            GetVehiclePos(vehicleid, vx, vy, vz); GetVehicleZAngle(vehicleid, va);
            mysql_format(g_SQL, saveQuery, sizeof(saveQuery), "UPDATE `player_vehicles` SET `x`=%f,`y`=%f,`z`=%f,`a`=%f,`fuel`=%d WHERE `id`=%d", vx, vy, vz, va, floatround(gVehicleFuel[vehicleid]), gVehicleOwnerDBID[vehicleid]);
            mysql_tquery(g_SQL, saveQuery);
            RemoveCustomVehiclePlate(vehicleid);
            gVehicleOwnerAccount[vehicleid] = 0; gVehicleOwnerDBID[vehicleid] = 0; gVehicleOwnerPlayer[vehicleid] = INVALID_PLAYER_ID;
            DestroyVehicle(vehicleid);
        }
    }
    gSessionToken[playerid]++;
    gAuthPending[playerid] = false;
    gDonatePurchasePending[playerid] = false;
    ResetDonatePlateFlow(playerid);

    if (gScooterTimer[playerid] != 0) KillTimer(gScooterTimer[playerid]);
    if (gAdminScooter[playerid] != INVALID_VEHICLE_ID) DestroyAdminVehicle(gAdminScooter[playerid]);
    if (gLastAdminVehicle[playerid] != INVALID_VEHICLE_ID) DestroyAdminVehicle(gLastAdminVehicle[playerid]);

    for (new vehicleid = 1; vehicleid < MAX_VEHICLES; vehicleid++)
    {
        if (gVehicleRadioDriver[vehicleid] == playerid) gVehicleRadioDriver[vehicleid] = INVALID_PLAYER_ID;
        if (gTurnSignalOwner[vehicleid] == playerid) ClearVehicleTurnSignal(vehicleid);
        if (gVehicleOwnerPlayer[vehicleid] == playerid) gVehicleOwnerPlayer[vehicleid] = INVALID_PLAYER_ID;
    }

    DestroyRadioTablet(playerid);
    DestroyInventoryTextDraw(playerid);
    DestroyPlayerTags(playerid);
    BR_IntegratedDisconnect(playerid);
    gLoggedIn[playerid] = false;

    if (pOfferFrom[playerid] != INVALID_PLAYER_ID) pOfferFrom[playerid] = INVALID_PLAYER_ID;
    for (new i = 0; i < MAX_PLAYERS; i++) if (pOfferFrom[i] == playerid) pOfferFrom[i] = INVALID_PLAYER_ID;

    for (new i = 0; i < gTotalReports; i++)
    {
        if (gReportSender[i] == playerid)
        {
            for (new j = i; j < gTotalReports - 1; j++)
            {
                gReportSender[j] = gReportSender[j + 1];
                format(gReportMessage[j], 128, "%s", gReportMessage[j + 1]);
            }
            gTotalReports--;
            gReportSender[gTotalReports] = INVALID_PLAYER_ID;
            gReportMessage[gTotalReports][0] = EOS;
            break;
        }
    }
    return 1;
}

public OnPlayerSpawn(playerid)
{
    if (!gLoggedIn[playerid])
    {
        TogglePlayerSpectating(playerid, true);
        return 1;
    }
    SetPlayerInterior(playerid, gBRServerSpawnInterior);
    SetPlayerVirtualWorld(playerid, gBRServerSpawnWorld);
    SetPlayerColor(playerid, COLOR_WHITE);
    SetPlayerHealth(playerid, 100.0);
    BR_IntegratedSpawn(playerid);
    return 1;
}

public OnPlayerUpdate(playerid)
{
    if (gLoggedIn[playerid]) gAFKSeconds[playerid] = 0;
    return 1;
}

public UpdateAllPlayerTags()
{
    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
    {
        if (!IsValidLoggedPlayer(playerid)) continue;
        gAFKSeconds[playerid]++;
        gSurvivalSeconds[playerid]++;
        if (gSurvivalSeconds[playerid] >= 300)
        {
            gSurvivalSeconds[playerid] = 0;
            if (gHunger[playerid] > 0) gHunger[playerid]--;
            if (gThirst[playerid] > 0) gThirst[playerid]--;
            if (gHunger[playerid] == 0 || gThirst[playerid] == 0)
            {
                new Float:health;
                GetPlayerHealth(playerid, health);
                health -= 2.0;
                if (health < 1.0) health = 1.0;
                SetPlayerHealth(playerid, health);
            }
        }
        if (gSpectating[playerid])
        {
            new targetid = gSpectateID[playerid];
            if (targetid < 0 || targetid >= MAX_PLAYERS || !IsValidLoggedPlayer(targetid))
            {
                SendClientMessage(playerid, COLOR_RED, "Игрок, за которым вы следили, покинул сервер.");
                gSpectating[playerid] = false;
                gSpectateID[playerid] = INVALID_PLAYER_ID;
                TogglePlayerSpectating(playerid, false);
                SetSpawnInfo(playerid, 0, gSkin[playerid], gAdminOldX[playerid], gAdminOldY[playerid], gAdminOldZ[playerid], gAdminOldA[playerid], 0, 0, 0, 0, 0, 0);
                SpawnPlayer(playerid);
                SetPlayerInterior(playerid, gAdminOldInt[playerid]);
                SetPlayerVirtualWorld(playerid, gAdminOldVW[playerid]);
            }
        }
        if (!gNameTagReady[playerid]) CreatePlayerNameTag(playerid);
        else
        {
            new name[MAX_PLAYER_NAME], label[192], Float:health;
            GetPlayerName(playerid, name, sizeof(name));
            GetPlayerHealth(playerid, health);
            if (gAFKSeconds[playerid] > 3)
                format(label, sizeof(label), "{FFFFFF}%s {FF7900}(%d)\n{FF7900}HP: {FFFFFF}%.0f/100\n{AFAFAF}[AFK %02d:%02d]", name, playerid, health, gAFKSeconds[playerid] / 60, gAFKSeconds[playerid] % 60);
            else format(label, sizeof(label), "{FFFFFF}%s {FF7900}(%d)\n{FF7900}HP: {FFFFFF}%.0f/100", name, playerid, health);
            Update3DTextLabelText(gNameTag[playerid], COLOR_WHITE, label);
        }
    }
    return 1;
}

// ---------------------------------------------------------------------------
// Dialog handling
// ---------------------------------------------------------------------------

public OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
    if (!IsPlayerConnected(playerid)) return 1;
    if (BR_AdminDialogResponse(playerid, dialogid, response, inputtext)) return 1;
    if (BR_BankDialogResponse(playerid, dialogid, response, inputtext)) return 1;
    if (BR_CraftDialogResponse(playerid, dialogid, response, listitem)) return 1;
    if (BR_FactionDialogResponse(playerid, dialogid, response, inputtext)) return 1;
    if (BR_LawDialogResponse(playerid, dialogid, response, inputtext)) return 1;
    if (BR_MarketDialogResponse(playerid, dialogid, response, listitem)) return 1;
    if (BR_ShopDialogResponse(playerid, dialogid, response, listitem)) return 1;

    if (dialogid == DIALOG_REGISTER)
    {
        if (!response) { Kick(playerid); return 1; }
        if (gAuthPending[playerid]) { SendClientMessage(playerid, COLOR_ORANGE, "Запрос уже обрабатывается."); return 1; }
        if (strlen(inputtext) < 6 || strlen(inputtext) > 32)
        {
            ShowPlayerDialog(playerid, DIALOG_REGISTER, DIALOG_STYLE_PASSWORD, "{FF7900}Blink Russia | Регистрация", "Пароль должен содержать 6-32 символа:", "Создать", "Выход");
            return 1;
        }
        gAuthPending[playerid] = true;
        RegisterAccount(playerid, inputtext);
        return 1;
    }
    if (dialogid == DIALOG_LOGIN || dialogid == DIALOG_LOGINERR)
    {
        if (gLoginAttempts[playerid] >= MAX_LOGIN_ATTEMPTS) return 1;
        if (!response) { Kick(playerid); return 1; }
        if (strlen(inputtext) < 1 || strlen(inputtext) > 32)
        {
            ShowPlayerDialog(playerid, DIALOG_LOGINERR, DIALOG_STYLE_PASSWORD, "{FF7900}Blink Russia | Вход", "Неверный пароль. Попробуйте ещё раз:", "Войти", "Выход");
            return 1;
        }
        new hash[65];
        SHA256_PassHash(inputtext, gPasswordSalt[playerid], hash, sizeof(hash));
        if (!strcmp(hash, gPasswordHash[playerid], false))
        {
            gLoginAttempts[playerid] = 0;
            LoginPlayer(playerid);
        }
        else
        {
            gLoginAttempts[playerid]++;
            if (gLoginAttempts[playerid] >= MAX_LOGIN_ATTEMPTS)
            {
                SendClientMessage(playerid, COLOR_RED, "Слишком много неверных попыток входа.");
                SetTimerEx("DelayedKick", 800, false, "i", playerid);
            }
            else
            {
                new prompt[96];
                format(prompt, sizeof(prompt), "Неверный пароль. Осталось попыток: %d", MAX_LOGIN_ATTEMPTS - gLoginAttempts[playerid]);
                ShowPlayerDialog(playerid, DIALOG_LOGINERR, DIALOG_STYLE_PASSWORD, "{FF7900}Blink Russia | Вход", prompt, "Войти", "Выход");
            }
        }
        return 1;
    }
    if (dialogid == DIALOG_DONATE_MAIN)
    {
        if (!response)
        {
            ResetDonatePlateFlow(playerid);
            return 1;
        }
        if (!IsDonatePlateVehicleValid(playerid))
        {
            ResetDonatePlateFlow(playerid);
            SendClientMessage(playerid, COLOR_RED, "\xc2\xe0\xf8\x20\xe0\xe2\xf2\xee\xec\xee\xe1\xe8\xeb\xfc\x20\xe8\xe7\xec\xe5\xed\xe8\xeb\xf1\xff\x2e\x20\xce\xf2\xea\xf0\xee\xe9\xf2\xe5\x20\x2f\x64\x6f\x6e\x61\x74\x65\x20\xe5\xf9\xb8\x20\xf0\xe0\xe7\x2c\x20\xed\xe0\xf5\xee\xe4\xff\xf1\xfc\x20\xe7\xe0\x20\xf0\xf3\xeb\xb8\xec\x2e");
            return 1;
        }
        if (listitem < 0 || listitem > 3) return 1;
        gDonateSelectedFormat[playerid] = listitem;
        gDonateSelectedPrice[playerid] = GetDonatePlatePrice(listitem);

        new title[96], prompt[256];
        GetDonatePlateFormat(listitem, title, sizeof(title));
        format(prompt, sizeof(prompt),
            "\xc2\xe2\xe5\xe4\xe8\xf2\xe5\x20\xed\xee\xec\xe5\xf0\x20\xe8\xe7\x20\x38\x20\xf1\xe8\xec\xe2\xee\xeb\xee\xe2\x20\xe2\x20\xf4\xee\xf0\xec\xe0\xf2\xe5\x20\x25\x73\x2e\n\xc4\xee\xef\xf3\xf1\xf2\xe8\xec\xfb\xe5\x20\xe1\xf3\xea\xe2\xfb\x3a\x20\x41\x20\x42\x20\x45\x20\x4b\x20\x4d\x20\x48\x20\x4f\x20\x50\x20\x43\x20\x54\x20\x59\x20\x58\x2e", title);
        ShowPlayerDialog(playerid, DIALOG_DONATE_INPUT, DIALOG_STYLE_INPUT,
            "{FF7900}\xca\xe0\xf1\xf2\xee\xec\xed\xfb\xe9\x20\xed\xee\xec\xe5\xf0\x20\xe0\xe2\xf2\xee\xec\xee\xe1\xe8\xeb\xff", prompt, "\xc4\xe0\xeb\xe5\xe5", "\xcd\xe0\xe7\xe0\xe4");
        return 1;
    }
    if (dialogid == DIALOG_DONATE_INPUT)
    {
        if (!response)
        {
            ShowDonatePlateShop(playerid);
            return 1;
        }
        if (!IsDonatePlateVehicleValid(playerid))
        {
            ResetDonatePlateFlow(playerid);
            SendClientMessage(playerid, COLOR_RED, "\xc2\xe0\xf8\x20\xe0\xe2\xf2\xee\xec\xee\xe1\xe8\xeb\xfc\x20\xe8\xe7\xec\xe5\xed\xe8\xeb\xf1\xff\x2e\x20\xce\xf2\xea\xf0\xee\xe9\xf2\xe5\x20\x2f\x64\x6f\x6e\x61\x74\x65\x20\xe5\xf9\xb8\x20\xf0\xe0\xe7\x2c\x20\xed\xe0\xf5\xee\xe4\xff\xf1\xfc\x20\xe7\xe0\x20\xf0\xf3\xeb\xb8\xec\x2e");
            return 1;
        }
        if (strlen(inputtext) != 8)
        {
            SendClientMessage(playerid, COLOR_RED, "\xcd\xee\xec\xe5\xf0\x20\xe4\xee\xeb\xe6\xe5\xed\x20\xf1\xee\xe4\xe5\xf0\xe6\xe0\xf2\xfc\x20\xf0\xee\xe2\xed\xee\x20\x38\x20\xf1\xe8\xec\xe2\xee\xeb\xee\xe2\x2e");
            new title[96], prompt[256];
            GetDonatePlateFormat(gDonateSelectedFormat[playerid], title, sizeof(title));
            format(prompt, sizeof(prompt), "\xc2\xe2\xe5\xe4\xe8\xf2\xe5\x20\xed\xee\xec\xe5\xf0\x20\xe8\xe7\x20\x38\x20\xf1\xe8\xec\xe2\xee\xeb\xee\xe2\x20\xe2\x20\xf4\xee\xf0\xec\xe0\xf2\xe5\x20\x25\x73\x2e", title);
            ShowPlayerDialog(playerid, DIALOG_DONATE_INPUT, DIALOG_STYLE_INPUT,
                "{FF7900}\xca\xe0\xf1\xf2\xee\xec\xed\xfb\xe9\x20\xed\xee\xec\xe5\xf0\x20\xe0\xe2\xf2\xee\xec\xee\xe1\xe8\xeb\xff", prompt, "\xc4\xe0\xeb\xe5\xe5", "\xcd\xe0\xe7\xe0\xe4");
            return 1;
        }

        format(gDonatePendingPlate[playerid], 9, "%s", inputtext);
        if (!NormalizeAndValidatePlate(gDonatePendingPlate[playerid], gDonateSelectedFormat[playerid]))
        {
            SendClientMessage(playerid, COLOR_RED, "\xcd\xe5\xe2\xe5\xf0\xed\xfb\xe9\x20\xf4\xee\xf0\xec\xe0\xf2\x2e\x20\xc8\xf1\xef\xee\xeb\xfc\xe7\xf3\xe9\xf2\xe5\x20\xe4\xee\xef\xf3\xf1\xf2\xe8\xec\xfb\xe5\x20\xe1\xf3\xea\xe2\xfb\x20\x41\x20\x42\x20\x45\x20\x4b\x20\x4d\x20\x48\x20\x4f\x20\x50\x20\x43\x20\x54\x20\x59\x20\x58\x20\xe8\x20\xf6\xe8\xf4\xf0\xfb\x2e");
            new title[96], prompt[256];
            GetDonatePlateFormat(gDonateSelectedFormat[playerid], title, sizeof(title));
            format(prompt, sizeof(prompt), "\xc2\xe2\xe5\xe4\xe8\xf2\xe5\x20\xed\xee\xec\xe5\xf0\x20\xe8\xe7\x20\x38\x20\xf1\xe8\xec\xe2\xee\xeb\xee\xe2\x20\xe2\x20\xf4\xee\xf0\xec\xe0\xf2\xe5\x20\x25\x73\x2e", title);
            ShowPlayerDialog(playerid, DIALOG_DONATE_INPUT, DIALOG_STYLE_INPUT,
                "{FF7900}\xca\xe0\xf1\xf2\xee\xec\xed\xfb\xe9\x20\xed\xee\xec\xe5\xf0\x20\xe0\xe2\xf2\xee\xec\xee\xe1\xe8\xeb\xff", prompt, "\xc4\xe0\xeb\xe5\xe5", "\xcd\xe0\xe7\xe0\xe4");
            return 1;
        }

        new confirmText[192];
        format(confirmText, sizeof(confirmText),
            "\xd3\xf1\xf2\xe0\xed\xee\xe2\xe8\xf2\xfc\x20\xed\xee\xec\xe5\xf0\x20\x25\x73\x20\xe7\xe0\x20\x25\x64\x20\xe4\xee\xed\xe0\xf2\x2d\xee\xf7\xea\xee\xe2\x3f\n\xc2\xe0\xf8\x20\xe1\xe0\xeb\xe0\xed\xf1\x3a\x20\x25\x64\x2e",
            gDonatePendingPlate[playerid], gDonateSelectedPrice[playerid], gDonate[playerid]);
        ShowPlayerDialog(playerid, DIALOG_DONATE_CONFIRM, DIALOG_STYLE_MSGBOX,
            "{FF7900}\xcf\xee\xe4\xf2\xe2\xe5\xf0\xe6\xe4\xe5\xed\xe8\xe5\x20\xef\xee\xea\xf3\xef\xea\xe8", confirmText, "\xca\xf3\xef\xe8\xf2\xfc", "\xce\xf2\xec\xe5\xed\xe0");
        return 1;
    }
    if (dialogid == DIALOG_DONATE_CONFIRM)
    {
        if (!response)
        {
            ResetDonatePlateFlow(playerid);
            return 1;
        }
        if (!IsDonatePlateVehicleValid(playerid))
        {
            ResetDonatePlateFlow(playerid);
            SendClientMessage(playerid, COLOR_RED, "\xc2\xe0\xf8\x20\xe0\xe2\xf2\xee\xec\xee\xe1\xe8\xeb\xfc\x20\xe8\xe7\xec\xe5\xed\xe8\xeb\xf1\xff\x2e\x20\xcf\xee\xea\xf3\xef\xea\xe0\x20\xee\xf2\xec\xe5\xed\xe5\xed\xe0\x2e");
            return 1;
        }
        if (gDonatePurchasePending[playerid]) return 1;
        if (gDonateSelectedPrice[playerid] <= 0 || gDonate[playerid] < gDonateSelectedPrice[playerid])
        {
            ResetDonatePlateFlow(playerid);
            return SendClientMessage(playerid, COLOR_RED, "\xcd\xe5\xe4\xee\xf1\xf2\xe0\xf2\xee\xf7\xed\xee\x20\xe4\xee\xed\xe0\xf2\x2d\xee\xf7\xea\xee\xe2\x2e"), 1;
        }

        new vehicleid = gDonatePendingVehicle[playerid];
        if (!strcmp(gCustomVehiclePlateText[vehicleid], gDonatePendingPlate[playerid], true))
        {
            ResetDonatePlateFlow(playerid);
            return SendClientMessage(playerid, COLOR_RED, "\xdd\xf2\xee\xf2\x20\xed\xee\xec\xe5\xf0\x20\xf3\xe6\xe5\x20\xf3\xf1\xf2\xe0\xed\xee\xe2\xeb\xe5\xed\x20\xed\xe0\x20\xe2\xe0\xf8\xe5\xec\x20\xe0\xe2\xf2\xee\xec\xee\xe1\xe8\xeb\xe5\x2e"), 1;
        }

        gDonatePurchasePending[playerid] = true;
        new query[320];
        mysql_format(g_SQL, query, sizeof(query),
            "UPDATE `accounts` SET `donate`=`donate`-%d WHERE `id`=%d AND `donate`>=%d AND EXISTS (SELECT 1 FROM `player_vehicles` WHERE `id`=%d AND `account_id`=%d)",
            gDonateSelectedPrice[playerid], gAccountID[playerid], gDonateSelectedPrice[playerid],
            gDonatePendingVehicleDBID[playerid], gAccountID[playerid]);
        mysql_tquery(g_SQL, query, "OnDonatePlateCharged", "iiiiiis",
            playerid, gSessionToken[playerid], vehicleid, gDonatePendingVehicleDBID[playerid],
            gAccountID[playerid], gDonateSelectedPrice[playerid], gDonatePendingPlate[playerid]);
        SendClientMessage(playerid, COLOR_ORANGE, "\xc7\xe0\xef\xf0\xee\xf1\x20\xee\xf2\xef\xf0\xe0\xe2\xeb\xe5\xed\x2e\x20\xce\xe6\xe8\xe4\xe0\xe9\xf2\xe5\x20\xef\xee\xe4\xf2\xe2\xe5\xf0\xe6\xe4\xe5\xed\xe8\xff\x20\xef\xee\xea\xf3\xef\xea\xe8\x2e");
        return 1;
    }
    if (BR_IntegratedDialog(playerid, dialogid, response, listitem, inputtext)) return 1;
    return 0;
}

public DelayedKick(playerid)
{
    if (IsPlayerConnected(playerid)) Kick(playerid);
    return 1;
}

// ---------------------------------------------------------------------------
// RP commands, admin commands and gameplay commands
// ---------------------------------------------------------------------------

public OnPlayerCommandText(playerid, cmdtext[])
{
    new index, cmd[32], arg1[64], arg2[64], arg3[64], args[160];
    new name[MAX_PLAYER_NAME], targetName[MAX_PLAYER_NAME], message[192], query[512];
    new targetid, amount, value;
    GetPlayerName(playerid, name, sizeof(name));
    GetToken(cmdtext, index, cmd, sizeof(cmd));
    if (!strlen(cmd)) return 0;
    if (!strcmp(cmd, "/pos", true))
    {
        if (gAdmin[playerid] < 1)
            return SendClientMessage(playerid, COLOR_RED, "You need admin level 1 to save map positions."), 1;

        GetRemaining(cmdtext, index, args, sizeof(args));
        if (!strlen(args))
            return SendUsage(playerid, "Usage: /pos [location name], example: /pos Hospital");

        // Keep the output one-line and easy to parse later.
        for (new charIndex = 0; args[charIndex] != EOS; charIndex++)
        {
            if (args[charIndex] == '|' || args[charIndex] == '\r' || args[charIndex] == '\n')
                args[charIndex] = ' ';
        }

        new Float:posX, Float:posY, Float:posZ, Float:posA;
        new interior = GetPlayerInterior(playerid);
        new world = GetPlayerVirtualWorld(playerid);
        new vehicleid = GetPlayerVehicleID(playerid);
        new modelid = (vehicleid != 0) ? GetVehicleModel(vehicleid) : 0;
        new File:positionFile = fopen("positions.txt", io_append);

        if (!positionFile)
            return SendClientMessage(playerid, COLOR_RED, "Could not open scriptfiles/positions.txt. Check server file permissions."), 1;

        GetPlayerPos(playerid, posX, posY, posZ);
        GetPlayerFacingAngle(playerid, posA);

        new line[512];
        format(line, sizeof(line),
            "label=%s | player=%s(%d) | x=%.4f | y=%.4f | z=%.4f | angle=%.2f | interior=%d | vw=%d | vehicle=%d | model=%d | timestamp=%d\r\n",
            args, name, playerid, posX, posY, posZ, posA, interior, world, vehicleid, modelid, gettime());
        fwrite(positionFile, line);
        fclose(positionFile);

        format(message, sizeof(message), "[POS] Saved: X %.2f | Y %.2f | Z %.2f | A %.2f | Int %d | VW %d",
            posX, posY, posZ, posA, interior, world);
        SendClientMessage(playerid, COLOR_GREEN, message);
        SendClientMessage(playerid, COLOR_ORANGE, "Saved to scriptfiles/positions.txt. Add a descriptive location name to each point.");
        return 1;
    }
    if (!strcmp(cmd, "/setspawn", true))
    {
        BR_SaveServerSpawn(playerid);
        return 1;
    }

    if (!gLoggedIn[playerid]) return 0;

    if (gMutedUntil[playerid] > gettime() &&
        (!strcmp(cmd, "/me", true) || !strcmp(cmd, "/do", true) || !strcmp(cmd, "/try", true) ||
         !strcmp(cmd, "/b", true) || !strcmp(cmd, "/w", true) || !strcmp(cmd, "/whisper", true) ||
         !strcmp(cmd, "/s", true) || !strcmp(cmd, "/shout", true) || !strcmp(cmd, "/low", true) ||
         !strcmp(cmd, "/f", true) || !strcmp(cmd, "/factionchat", true) || !strcmp(cmd, "/fchat", true)))
        return SendClientMessage(playerid, COLOR_RED, "Ваш чат заблокирован администрацией.");

    if (BR_IntegratedCommand(playerid, cmdtext)) return 1;

    // ------------------------- BASIC RP CHAT -------------------------------
    if (!strcmp(cmd, "/me", true))
    {
        GetRemaining(cmdtext, index, args, sizeof(args));
        if (!strlen(args)) return SendUsage(playerid, "Использование: /me [действие]");
        if (!ChatCooldown(playerid)) return 1;
        format(message, sizeof(message), "{FF7900}* {FFFFFF}%s %s", name, args);
        SendNearbyMessage(playerid, RP_RADIUS, message);
        SetActionTag(playerid, args);
        return 1;
    }
    if (!strcmp(cmd, "/do", true))
    {
        GetRemaining(cmdtext, index, args, sizeof(args));
        if (!strlen(args)) return SendUsage(playerid, "Использование: /do [описание]");
        if (!ChatCooldown(playerid)) return 1;
        format(message, sizeof(message), "{FF7900}* {FFFFFF}%s (( %s ))", args, name);
        SendNearbyMessage(playerid, RP_RADIUS, message);
        SetActionTag(playerid, args);
        return 1;
    }
    if (!strcmp(cmd, "/try", true))
    {
        GetRemaining(cmdtext, index, args, sizeof(args));
        if (!strlen(args)) return SendUsage(playerid, "Использование: /try [действие]");
        if (!ChatCooldown(playerid)) return 1;
        format(message, sizeof(message), "{FF7900}* %s %s и %s", name, args, random(2) ? "успешно" : "неудачно");
        SendNearbyMessage(playerid, RP_RADIUS, message);
        return 1;
    }
    if (!strcmp(cmd, "/b", true))
    {
        GetRemaining(cmdtext, index, args, sizeof(args));
        if (!strlen(args)) return SendUsage(playerid, "Использование: /b [текст]");
        if (!ChatCooldown(playerid)) return 1;
        format(message, sizeof(message), "{AAAAAA}[OOC] {FFFFFF}%s(%d): %s", name, playerid, args);
        for (new i = 0; i < MAX_PLAYERS; i++) if (IsValidLoggedPlayer(i)) SendClientMessage(i, COLOR_WHITE, message);
        return 1;
    }
    if (!strcmp(cmd, "/w", true) || !strcmp(cmd, "/whisper", true))
    {
        GetRemaining(cmdtext, index, args, sizeof(args));
        if (!strlen(args)) return SendUsage(playerid, "Использование: /w [текст]");
        if (!ChatCooldown(playerid)) return 1;
        format(message, sizeof(message), "{AAAAAA}[шёпот] {FFFFFF}%s: %s", name, args);
        SendNearbyMessage(playerid, WHISPER_RADIUS, message);
        return 1;
    }
    if (!strcmp(cmd, "/s", true) || !strcmp(cmd, "/shout", true))
    {
        GetRemaining(cmdtext, index, args, sizeof(args));
        if (!strlen(args)) return SendUsage(playerid, "Использование: /s [текст]");
        if (!ChatCooldown(playerid)) return 1;
        format(message, sizeof(message), "{FFFFFF}%s кричит: %s", name, args);
        SendNearbyMessage(playerid, SHOUT_RADIUS, message);
        return 1;
    }
    if (!strcmp(cmd, "/low", true))
    {
        GetRemaining(cmdtext, index, args, sizeof(args));
        if (!strlen(args)) return SendUsage(playerid, "Использование: /low [текст]");
        if (!ChatCooldown(playerid)) return 1;
        format(message, sizeof(message), "{FFFFFF}%s тихо говорит: %s", name, args);
        SendNearbyMessage(playerid, 10.0, message);
        return 1;
    }

    // ------------------------- RADIO / VEHICLES ----------------------------
    if (!strcmp(cmd, "/radio", true) || !strcmp(cmd, "/music", true) || !strcmp(cmd, "/tablet", true))
        return ShowRadioTablet(playerid);

    if (!strcmp(cmd, "/bradio", true))
    {
        GetToken(cmdtext, index, arg1, sizeof(arg1));
        if (!strlen(arg1))
        {
            new usage[96];
            format(usage, sizeof(usage), "Использование: /bradio [0-%d]", gRadioStationCount);
            return SendUsage(playerid, usage);
        }
        value = strval(arg1);
        if (value < 0 || value > gRadioStationCount)
        {
            new usage[96];
            format(usage, sizeof(usage), "Допустимые станции: 0-%d.", gRadioStationCount);
            return SendUsage(playerid, usage);
        }
        SetVehicleRadioStation(playerid, value);
        return 1;
    }

    if (!strcmp(cmd, "/musicreload", true))
    {
        if (gAdmin[playerid] < 10)
            return SendClientMessage(playerid, COLOR_RED, "Требуется 10-й уровень администратора.");

        new loadedStations = BR_LoadMusicConfig();

        for (new vehicleid = 1; vehicleid < MAX_VEHICLES; vehicleid++)
        {
            new bool:hadActiveStation = (gVehicleRadioStation[vehicleid] != 0);

            if (gVehicleRadioStation[vehicleid] > gRadioStationCount)
                gVehicleRadioStation[vehicleid] = 0;
            if (gVehicleRadioLastStation[vehicleid] > gRadioStationCount)
                gVehicleRadioLastStation[vehicleid] = 0;

            if (hadActiveStation)
                RefreshVehicleRadioAudio(vehicleid);
        }

        if (loadedStations > 0)
            SendClientMessage(playerid, COLOR_GREEN, "Конфигурация music.json перезагружена.");
        else
            SendClientMessage(playerid, COLOR_RED, "В music.json не найдено ни одной доступной станции.");
        return 1;
    }
    if (!strcmp(cmd, "/turn", true))
    {
        if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return SendClientMessage(playerid, COLOR_RED, "Вы должны быть водителем.");
        GetToken(cmdtext, index, arg1, sizeof(arg1));
        if (!strcmp(arg1, "left", true)) value = TURN_SIGNAL_LEFT;
        else if (!strcmp(arg1, "right", true)) value = TURN_SIGNAL_RIGHT;
        else if (!strcmp(arg1, "hazard", true)) value = TURN_SIGNAL_HAZARD;
        else if (!strcmp(arg1, "off", true)) value = TURN_SIGNAL_NONE;
        else return SendUsage(playerid, "Использование: /turn [left/right/hazard/off]");
        new vehicleid = GetPlayerVehicleID(playerid);
        if (value != TURN_SIGNAL_NONE && gTurnSignalOwner[vehicleid] == playerid && gTurnSignalState[vehicleid] == value)
            value = TURN_SIGNAL_NONE;
        SetPlayerVehicleTurnSignal(playerid, value);
        SendClientMessage(playerid, COLOR_ORANGE, value == TURN_SIGNAL_NONE ? "Поворотники выключены." : "Сигнал поворота изменён.");
        return 1;
    }
    if (!strcmp(cmd, "/engine", true) || !strcmp(cmd, "/lights", true) || !strcmp(cmd, "/lock", true))
    {
        if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return SendClientMessage(playerid, COLOR_RED, "Вы должны быть водителем.");
        new vehicleid = GetPlayerVehicleID(playerid);
        if (!gVehicleFuelReady[vehicleid]) SetVehicleFuel(vehicleid, 100.0);
        new engine, lights, alarm, doors, bonnet, boot, objective;
        GetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);
        if (!strcmp(cmd, "/engine", true))
        {
            if (engine != VEHICLE_PARAMS_ON && gVehicleFuel[vehicleid] <= 0.0) return SendClientMessage(playerid, COLOR_RED, "Нет топлива.");
            engine = (engine == VEHICLE_PARAMS_ON) ? VEHICLE_PARAMS_OFF : VEHICLE_PARAMS_ON;
            SetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);
            return SendClientMessage(playerid, COLOR_ORANGE, engine == VEHICLE_PARAMS_ON ? "Двигатель запущен." : "Двигатель заглушён.");
        }
        if (!strcmp(cmd, "/lights", true))
        {
            lights = (lights == VEHICLE_PARAMS_ON) ? VEHICLE_PARAMS_OFF : VEHICLE_PARAMS_ON;
            SetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);
            return SendClientMessage(playerid, COLOR_ORANGE, lights == VEHICLE_PARAMS_ON ? "Фары включены." : "Фары выключены.");
        }
        doors = (doors == VEHICLE_PARAMS_ON) ? VEHICLE_PARAMS_OFF : VEHICLE_PARAMS_ON;
        SetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);
        return SendClientMessage(playerid, COLOR_ORANGE, doors == VEHICLE_PARAMS_ON ? "Автомобиль закрыт." : "Автомобиль открыт.");
    }
    if (!strcmp(cmd, "/donate", true) || !strcmp(cmd, "/donateshop", true))
    {
        if (gDonatePurchasePending[playerid])
            return SendClientMessage(playerid, COLOR_RED, "\xcf\xee\xea\xf3\xef\xea\xe0\x20\xe4\xee\xed\xe0\xf2\x2d\xed\xee\xec\xe5\xf0\xe0\x20\xf3\xe6\xe5\x20\xee\xe1\xf0\xe0\xe1\xe0\xf2\xfb\xe2\xe0\xe5\xf2\xf1\xff\x2e");
        if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER || !IsPlayerInAnyVehicle(playerid))
            return SendClientMessage(playerid, COLOR_RED, "\xd1\xed\xe0\xf7\xe0\xeb\xe0\x20\xf1\xff\xe4\xfc\xf2\xe5\x20\xe7\xe0\x20\xf0\xf3\xeb\xfc\x20\xf1\xee\xe1\xf1\xf2\xe2\xe5\xed\xed\xee\xe3\xee\x20\xe0\xe2\xf2\xee\xec\xee\xe1\xe8\xeb\xff\x2e");

        new vehicleid = GetPlayerVehicleID(playerid);
        if (gVehicleOwnerAccount[vehicleid] != gAccountID[playerid] || gVehicleOwnerDBID[vehicleid] <= 0)
            return SendClientMessage(playerid, COLOR_RED, "\xcd\xee\xec\xe5\xf0\x20\xec\xee\xe6\xed\xee\x20\xf3\xf1\xf2\xe0\xed\xee\xe2\xe8\xf2\xfc\x20\xf2\xee\xeb\xfc\xea\xee\x20\xed\xe0\x20\xe2\xe0\xf8\x20\xeb\xe8\xf7\xed\xfb\xe9\x20\xe0\xe2\xf2\xee\xec\xee\xe1\xe8\xeb\xfc\x2e");

        gDonatePendingVehicle[playerid] = vehicleid;
        gDonatePendingVehicleDBID[playerid] = gVehicleOwnerDBID[vehicleid];
        gDonateSelectedFormat[playerid] = -1;
        gDonateSelectedPrice[playerid] = 0;
        gDonatePendingPlate[playerid][0] = EOS;
        ShowDonatePlateShop(playerid);
        return 1;
    }

    if (!strcmp(cmd, "/buycar", true))
    {
        if (!gCarLicense[playerid]) return SendClientMessage(playerid, COLOR_RED, "Для покупки транспорта нужно водительское удостоверение: /license car.");
        GetToken(cmdtext, index, arg1, sizeof(arg1));
        value = strval(arg1);
        if (!strlen(arg1) || value < 400 || value > 611) return SendUsage(playerid, "Использование: /buycar [модель 400-611]");
        amount = 20000 + value * 500;
        if (!RemovePlayerCash(playerid, amount)) return SendClientMessage(playerid, COLOR_RED, "Недостаточно денег для покупки этой модели.");
        new Float:x, Float:y, Float:z, Float:a;
        GetPlayerPos(playerid, x, y, z); GetPlayerFacingAngle(playerid, a);
        x += 3.0 * floatsin(-a, degrees);
        y += 3.0 * floatcos(-a, degrees);
        mysql_format(g_SQL, query, sizeof(query),
            "INSERT INTO `player_vehicles` (`account_id`,`model`,`color1`,`color2`,`x`,`y`,`z`,`a`,`fuel`) SELECT %d,%d,1,1,%f,%f,%f,%f,100 WHERE (SELECT COUNT(*) FROM `player_vehicles` WHERE `account_id`=%d)<3",
            gAccountID[playerid], value, x, y, z, a, gAccountID[playerid]);
        mysql_tquery(g_SQL, query, "OnVehiclePurchased", "iiiiiiffff", playerid, gSessionToken[playerid], value, 1, 1, amount, x, y, z, a);
        return 1;
    }
    if (!strcmp(cmd, "/car", true) || !strcmp(cmd, "/carspawn", true))
    {
        new bool:alreadySpawned = false;
        for (new vehicleid = 1; vehicleid < MAX_VEHICLES; vehicleid++)
            if (gVehicleOwnerAccount[vehicleid] == gAccountID[playerid]) alreadySpawned = true;
        if (alreadySpawned) return SendClientMessage(playerid, COLOR_RED, "Ваш транспорт уже находится в мире. Сначала припаркуйте или уберите его.");
        mysql_format(g_SQL, query, sizeof(query), "SELECT `id`,`model`,`color1`,`color2`,`x`,`y`,`z`,`a`,`fuel`,`mileage`,COALESCE(`plate`, '') AS `plate` FROM `player_vehicles` WHERE `account_id`=%d ORDER BY `id` DESC LIMIT 1", gAccountID[playerid]);
        mysql_tquery(g_SQL, query, "OnVehicleSpawnLoaded", "ii", playerid, gSessionToken[playerid]);
        return 1;
    }
    if (!strcmp(cmd, "/carpark", true))
    {
        if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return SendClientMessage(playerid, COLOR_RED, "Вы должны находиться за рулём.");
        new vehicleid = GetPlayerVehicleID(playerid);
        if (gVehicleOwnerAccount[vehicleid] != gAccountID[playerid] || gVehicleOwnerDBID[vehicleid] <= 0)
            return SendClientMessage(playerid, COLOR_RED, "Это не ваш личный транспорт.");
        new Float:x, Float:y, Float:z, Float:a;
        GetVehiclePos(vehicleid, x, y, z); GetVehicleZAngle(vehicleid, a);
        mysql_format(g_SQL, query, sizeof(query), "UPDATE `player_vehicles` SET `x`=%f,`y`=%f,`z`=%f,`a`=%f,`fuel`=%d WHERE `id`=%d AND `account_id`=%d",
            x, y, z, a, floatround(gVehicleFuel[vehicleid]), gVehicleOwnerDBID[vehicleid], gAccountID[playerid]);
        mysql_tquery(g_SQL, query);
        RemovePlayerFromVehicle(playerid);
        RemoveCustomVehiclePlate(vehicleid);
        DestroyVehicle(vehicleid);
        gVehicleOwnerAccount[vehicleid] = 0; gVehicleOwnerDBID[vehicleid] = 0; gVehicleOwnerPlayer[vehicleid] = INVALID_PLAYER_ID;
        return SendClientMessage(playerid, COLOR_GREEN, "Транспорт сохранён в гараже.");
    }
    if (!strcmp(cmd, "/carsell", true))
    {
        if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return SendClientMessage(playerid, COLOR_RED, "Вы должны находиться за рулём своего транспорта.");
        new vehicleid = GetPlayerVehicleID(playerid);
        if (gVehicleOwnerAccount[vehicleid] != gAccountID[playerid] || gVehicleOwnerDBID[vehicleid] <= 0)
            return SendClientMessage(playerid, COLOR_RED, "Это не ваш личный транспорт.");
        value = GetVehicleModel(vehicleid);
        amount = (20000 + value * 500) / 2;
        mysql_format(g_SQL, query, sizeof(query), "DELETE FROM `player_vehicles` WHERE `id`=%d AND `account_id`=%d", gVehicleOwnerDBID[vehicleid], gAccountID[playerid]);
        mysql_tquery(g_SQL, query);
        AddPlayerCash(playerid, amount); SaveCharacter(playerid);
        RemovePlayerFromVehicle(playerid); RemoveCustomVehiclePlate(vehicleid); DestroyVehicle(vehicleid);
        gVehicleOwnerAccount[vehicleid] = 0; gVehicleOwnerDBID[vehicleid] = 0; gVehicleOwnerPlayer[vehicleid] = INVALID_PLAYER_ID;
        format(message, sizeof(message), "Транспорт продан государству за $%d.", amount);
        return SendClientMessage(playerid, COLOR_GREEN, message);
    }

    if (!strcmp(cmd, "/nitro", true))
    {
        if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return SendClientMessage(playerid, COLOR_RED, "Вы должны быть водителем.");
        new vehicleid = GetPlayerVehicleID(playerid);
        if (gVehicleNitro[vehicleid]) return SendClientMessage(playerid, COLOR_RED, "Нитро уже установлено.");
        if (!RemovePlayerCash(playerid, 5000)) return SendClientMessage(playerid, COLOR_RED, "Установка нитро стоит $5,000.");
        AddVehicleComponent(vehicleid, 1010);
        gVehicleNitro[vehicleid] = true;
        SaveCharacter(playerid);
        return SendClientMessage(playerid, COLOR_GREEN, "Нитро x10 установлено за $5,000.");
    }
    if (!strcmp(cmd, "/fuel", true))
    {
        if (!IsPlayerInAnyVehicle(playerid)) return SendClientMessage(playerid, COLOR_RED, "Сначала сядьте в транспорт.");
        new vehicleid = GetPlayerVehicleID(playerid);
        if (!gVehicleFuelReady[vehicleid]) SetVehicleFuel(vehicleid, 100.0);
        format(message, sizeof(message), "Топливо: %.0f/100.", gVehicleFuel[vehicleid]);
        SendClientMessage(playerid, COLOR_ORANGE, message);
        return 1;
    }
    if (!strcmp(cmd, "/refuel", true))
    {
        if (!IsPlayerInAnyVehicle(playerid) || GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
            return SendClientMessage(playerid, COLOR_RED, "Заправлять транспорт может только водитель.");
        new vehicleid = GetPlayerVehicleID(playerid);
        if (!gVehicleFuelReady[vehicleid]) SetVehicleFuel(vehicleid, 100.0);
        amount = floatround((100.0 - gVehicleFuel[vehicleid]) * 10.0);
        if (amount <= 0) return SendClientMessage(playerid, COLOR_GREEN, "Бак уже полный.");
        if (!RemovePlayerCash(playerid, amount)) return SendClientMessage(playerid, COLOR_RED, "Недостаточно наличных для полной заправки.");
        SetVehicleFuel(vehicleid, 100.0);
        SaveCharacter(playerid);
        format(message, sizeof(message), "Транспорт заправлен. Списано $%d.", amount);
        SendClientMessage(playerid, COLOR_GREEN, message);
        return 1;
    }

    // ------------------------- ECONOMY / INVENTORY -------------------------
    if (!strcmp(cmd, "/stats", true))
    {
        format(message, sizeof(message), "ID аккаунта: %d | Наличные: $%d | Банк: $%d | Уровень: %d | Опыт: %d/%d", gAccountID[playerid], gCash[playerid], gBank[playerid], gLevel[playerid], gExperience[playerid], gLevel[playerid] * 100);
        SendClientMessage(playerid, COLOR_ORANGE, message);
        format(message, sizeof(message), "\xc4\xee\xed\xe0\xf2\x2d\xee\xf7\xea\xe8: %d", gDonate[playerid]);
        SendClientMessage(playerid, COLOR_ORANGE, message);
        format(message, sizeof(message), "Фракция: %d (ранг %d) | Работа: %d | Админ: %d | Голод: %d | Жажда: %d", gFaction[playerid], gFactionRank[playerid], gJob[playerid], gAdmin[playerid], gHunger[playerid], gThirst[playerid]);
        SendClientMessage(playerid, COLOR_ORANGE, message);
        return 1;
    }
    if (!strcmp(cmd, "/save", true))
    {
        SaveCharacter(playerid);
        SendClientMessage(playerid, COLOR_GREEN, "Данные персонажа отправлены на сохранение.");
        return 1;
    }
    if (!strcmp(cmd, "/pay", true))
    {
        GetToken(cmdtext, index, arg1, sizeof(arg1));
        GetToken(cmdtext, index, arg2, sizeof(arg2));
        targetid = strval(arg1); amount = strval(arg2);
        if (!strlen(arg1) || !strlen(arg2) || amount <= 0) return SendUsage(playerid, "Использование: /pay [id] [сумма]");
        if (targetid < 0 || targetid >= MAX_PLAYERS || !IsValidLoggedPlayer(targetid) || targetid == playerid)
            return SendClientMessage(playerid, COLOR_RED, "Игрок не найден.");
        if (GetPlayerVirtualWorld(targetid) != GetPlayerVirtualWorld(playerid) || GetPlayerInterior(targetid) != GetPlayerInterior(playerid))
            return SendClientMessage(playerid, COLOR_RED, "Игрок слишком далеко.");
        new Float:px, Float:py, Float:pz;
        GetPlayerPos(playerid, px, py, pz);
        if (GetPlayerDistanceFromPoint(targetid, px, py, pz) > 3.0) return SendClientMessage(playerid, COLOR_RED, "Игрок слишком далеко.");
        if (!RemovePlayerCash(playerid, amount)) return SendClientMessage(playerid, COLOR_RED, "Недостаточно наличных.");
        if (!AddPlayerCash(targetid, amount)) { AddPlayerCash(playerid, amount); return SendClientMessage(playerid, COLOR_RED, "Нельзя передать такую сумму."); }
        format(message, sizeof(message), "Вы передали игроку %d сумму $%d.", targetid, amount);
        SendClientMessage(playerid, COLOR_GREEN, message);
        format(message, sizeof(message), "%s передал вам $%d.", name, amount);
        SendClientMessage(targetid, COLOR_GREEN, message);
        SaveCharacter(playerid); SaveCharacter(targetid);
        return 1;
    }
    if (!strcmp(cmd, "/deposit", true) || !strcmp(cmd, "/withdraw", true))
    {
        GetToken(cmdtext, index, arg1, sizeof(arg1)); amount = strval(arg1);
        if (!strlen(arg1) || amount <= 0) return SendUsage(playerid, "Использование: /deposit [сумма] или /withdraw [сумма]");
        if (!strcmp(cmd, "/deposit", true))
        {
            if (!RemovePlayerCash(playerid, amount)) return SendClientMessage(playerid, COLOR_RED, "Недостаточно наличных.");
            if (gBank[playerid] > 2000000000 - amount) { AddPlayerCash(playerid, amount); return SendClientMessage(playerid, COLOR_RED, "Превышен лимит счёта."); }
            gBank[playerid] += amount;
            SendClientMessage(playerid, COLOR_GREEN, "Деньги внесены на банковский счёт.");
        }
        else
        {
            if (gBank[playerid] < amount) return SendClientMessage(playerid, COLOR_RED, "Недостаточно средств на счёте.");
            if (gCash[playerid] > 2000000000 - amount) return SendClientMessage(playerid, COLOR_RED, "Превышен лимит наличных.");
            gBank[playerid] -= amount; AddPlayerCash(playerid, amount);
            SendClientMessage(playerid, COLOR_GREEN, "Деньги сняты со счёта.");
        }
        SaveCharacter(playerid);
        return 1;
    }
    if (!strcmp(cmd, "/inventory", true) || !strcmp(cmd, "/inv", true)) return ShowInventory(playerid);
    if (!strcmp(cmd, "/use", true))
    {
        GetToken(cmdtext, index, arg1, sizeof(arg1));
        if (!strlen(arg1)) return SendUsage(playerid, "Usage: /use [water/food/repairkit]");
        new itemid = 0;
        if (!strcmp(arg1, "water", true)) itemid = ITEM_WATER;
        else if (!strcmp(arg1, "food", true)) itemid = ITEM_FOOD;
        else if (!strcmp(arg1, "repairkit", true)) itemid = ITEM_REPAIR_KIT;
        else return SendUsage(playerid, "Items: water, food, repairkit.");
        new slot = GetItemSlot(playerid, itemid);
        if (slot == -1) return SendClientMessage(playerid, COLOR_RED, "You do not have this item."), 1;
        UseInventoryItemSlot(playerid, slot);
        return 1;
    }
    if (!strcmp(cmd, "/buyitem", true))
    {
        GetToken(cmdtext, index, arg1, sizeof(arg1));
        GetToken(cmdtext, index, arg2, sizeof(arg2)); amount = strval(arg2);
        if (!strlen(arg1) || amount < 1 || amount > 20) return SendUsage(playerid, "Использование: /buyitem [water/food/repairkit] [количество]");
        new itemid, price;
        if (!strcmp(arg1, "water", true)) { itemid = ITEM_WATER; price = 50; }
        else if (!strcmp(arg1, "food", true)) { itemid = ITEM_FOOD; price = 100; }
        else if (!strcmp(arg1, "repairkit", true)) { itemid = ITEM_REPAIR_KIT; price = 1000; }
        else return SendUsage(playerid, "Предметы: water, food, repairkit.");
        if (amount > 2000000000 / price || !RemovePlayerCash(playerid, price * amount)) return SendClientMessage(playerid, COLOR_RED, "Недостаточно наличных.");
        if (!AddItem(playerid, itemid, amount)) { AddPlayerCash(playerid, price * amount); return SendClientMessage(playerid, COLOR_RED, "Инвентарь заполнен."); }
        SaveCharacter(playerid);
        format(message, sizeof(message), "Покупка выполнена. Списано $%d.", price * amount);
        SendClientMessage(playerid, COLOR_GREEN, message);
        return 1;
    }

    // ------------------------- LICENSES / JOBS -----------------------------
    if (!strcmp(cmd, "/license", true))
    {
        GetToken(cmdtext, index, arg1, sizeof(arg1));
        if (!strcmp(arg1, "car", true))
        {
            if (gCarLicense[playerid]) return SendClientMessage(playerid, COLOR_GREEN, "Водительское удостоверение уже есть.");
            if (!RemovePlayerCash(playerid, 5000)) return SendClientMessage(playerid, COLOR_RED, "Автошкола стоит $5,000.");
            gCarLicense[playerid] = 1; SaveCharacter(playerid);
            return SendClientMessage(playerid, COLOR_GREEN, "Водительское удостоверение получено.");
        }
        if (!strcmp(arg1, "weapon", true))
        {
            if (gWeaponLicense[playerid]) return SendClientMessage(playerid, COLOR_GREEN, "Лицензия на оружие уже есть.");
            if (!RemovePlayerCash(playerid, 15000)) return SendClientMessage(playerid, COLOR_RED, "Лицензия стоит $15,000.");
            gWeaponLicense[playerid] = 1; SaveCharacter(playerid);
            return SendClientMessage(playerid, COLOR_GREEN, "Лицензия на оружие получена.");
        }
        return SendUsage(playerid, "Использование: /license [car/weapon]");
    }
    if (!strcmp(cmd, "/job", true))
    {
        switch (gJob[playerid])
        {
            case 0: SendClientMessage(playerid, COLOR_ORANGE, "Вы безработный. Доступные работы: farmer, trucker, taxi, mechanic. Выберите /jobset.");
            case 1: SendClientMessage(playerid, COLOR_ORANGE, "Работа: фермер. Используйте /work для выполнения смены.");
            case 2: SendClientMessage(playerid, COLOR_ORANGE, "Работа: дальнобойщик. Используйте /work для выполнения смены.");
            case 3: SendClientMessage(playerid, COLOR_ORANGE, "Работа: таксист. Используйте /work для выполнения смены.");
            case 4: SendClientMessage(playerid, COLOR_ORANGE, "Работа: механик. Используйте /work для выполнения смены.");
            default: SendClientMessage(playerid, COLOR_RED, "Неизвестная работа. Обратитесь к администрации.");
        }
        return 1;
    }
    if (!strcmp(cmd, "/jobset", true))
    {
        if (gJob[playerid] != 0) return SendClientMessage(playerid, COLOR_RED, "Сначала увольтесь через /quitjob.");
        GetToken(cmdtext, index, arg1, sizeof(arg1));
        if (!strcmp(arg1, "farmer", true)) gJob[playerid] = 1;
        else if (!strcmp(arg1, "trucker", true)) gJob[playerid] = 2;
        else if (!strcmp(arg1, "taxi", true)) gJob[playerid] = 3;
        else if (!strcmp(arg1, "mechanic", true)) gJob[playerid] = 4;
        else return SendUsage(playerid, "Использование: /jobset [farmer/trucker/taxi/mechanic]");
        SaveCharacter(playerid);
        return SendClientMessage(playerid, COLOR_GREEN, "Вы устроились на работу. Используйте /work.");
    }
    if (!strcmp(cmd, "/quitjob", true))
    {
        if (gJob[playerid] == 0) return SendClientMessage(playerid, COLOR_RED, "Вы нигде не работаете.");
        gJob[playerid] = 0; SaveCharacter(playerid);
        return SendClientMessage(playerid, COLOR_GREEN, "Вы уволились.");
    }
    if (!strcmp(cmd, "/work", true))
    {
        if (gJob[playerid] == 0) return SendClientMessage(playerid, COLOR_RED, "Сначала устройтесь на работу: /jobset.");
        new now = GetTickCount();
        if (gLastWorkTick[playerid] != 0 && now - gLastWorkTick[playerid] < 60000) return SendClientMessage(playerid, COLOR_RED, "Следующая смена будет доступна через минуту.");
        gLastWorkTick[playerid] = now;
        new salary = 500 + gJob[playerid] * 150;
        if (!AddPlayerCash(playerid, salary)) return SendClientMessage(playerid, COLOR_RED, "Достигнут лимит наличных.");
        gExperience[playerid] += 10;
        if (gExperience[playerid] >= gLevel[playerid] * 100)
        {
            gExperience[playerid] -= gLevel[playerid] * 100;
            gLevel[playerid]++;
            format(message, sizeof(message), "Вы повысили уровень до %d.", gLevel[playerid]);
            SendClientMessage(playerid, COLOR_YELLOW, message);
        }
        format(message, sizeof(message), "Смена завершена. Зарплата: $%d. Получено 10 опыта.", salary);
        SendClientMessage(playerid, COLOR_GREEN, message);
        SaveCharacter(playerid);
        return 1;
    }

    // ------------------------- FACTIONS ------------------------------------
    if (!strcmp(cmd, "/f", true) || !strcmp(cmd, "/factionchat", true))
    {
        if (gFaction[playerid] <= 0) return SendClientMessage(playerid, COLOR_RED, "Вы не состоите во фракции.");
        GetRemaining(cmdtext, index, args, sizeof(args));
        if (!strlen(args)) return SendUsage(playerid, "Использование: /f [текст]");
        if (!ChatCooldown(playerid)) return 1;
        format(message, sizeof(message), "{6CAEFF}[F] %s (ранг %d): %s", name, gFactionRank[playerid], args);
        for (new i = 0; i < MAX_PLAYERS; i++)
            if (IsValidLoggedPlayer(i) && gFaction[i] == gFaction[playerid]) SendClientMessage(i, COLOR_BLUE, message);
        return 1;
    }
    if (!strcmp(cmd, "/finvite", true))
    {
        if (gFaction[playerid] <= 0 || gFactionRank[playerid] < 5) return SendClientMessage(playerid, COLOR_RED, "Недостаточно прав во фракции.");
        GetToken(cmdtext, index, arg1, sizeof(arg1)); targetid = strval(arg1);
        if (!strlen(arg1) || targetid < 0 || targetid >= MAX_PLAYERS || !IsValidLoggedPlayer(targetid)) return SendUsage(playerid, "Использование: /finvite [id]");
        if (gFaction[targetid] != 0) return SendClientMessage(playerid, COLOR_RED, "Игрок уже состоит во фракции.");
        gFaction[targetid] = gFaction[playerid];
        gFactionRank[targetid] = 1;
        mysql_format(g_SQL, query, sizeof(query), "UPDATE `accounts` SET `faction_id`=%d,`faction_rank`=1 WHERE `id`=%d", gFaction[targetid], gAccountID[targetid]);
        mysql_tquery(g_SQL, query);
        SaveCharacter(targetid);
        SendClientMessage(targetid, COLOR_GREEN, "Вас приняли во фракцию.");
        return SendClientMessage(playerid, COLOR_GREEN, "Игрок принят во фракцию.");
    }
    if (!strcmp(cmd, "/fleave", true))
    {
        if (gFaction[playerid] == 0) return SendClientMessage(playerid, COLOR_RED, "Вы не состоите во фракции.");
        gFaction[playerid] = 0; gFactionRank[playerid] = 0; SaveCharacter(playerid);
        return SendClientMessage(playerid, COLOR_GREEN, "Вы покинули фракцию.");
    }

    // ------------------------- HOUSES / BUSINESSES -------------------------
    if (!strcmp(cmd, "/buyhouse", true))
    {
        new h = FindNearestHouse(playerid, 3.0);
        if (h == -1) return SendClientMessage(playerid, COLOR_RED, "Рядом нет дома для покупки.");
        if (gHouseOwner[h] != 0) return SendClientMessage(playerid, COLOR_RED, "Этот дом уже куплен.");
        if (!RemovePlayerCash(playerid, gHousePrice[h])) return SendClientMessage(playerid, COLOR_RED, "Недостаточно денег.");
        gHouseOwner[h] = gAccountID[playerid];
        mysql_format(g_SQL, query, sizeof(query), "UPDATE `houses` SET `owner_id`=%d WHERE `id`=%d AND `owner_id`=0", gAccountID[playerid], gHouseDBID[h]);
        mysql_tquery(g_SQL, query);
        RefreshHouseLabel(h); SaveCharacter(playerid);
        return SendClientMessage(playerid, COLOR_GREEN, "Дом приобретён. Используйте /house рядом с дверью.");
    }
    if (!strcmp(cmd, "/house", true))
    {
        GetToken(cmdtext, index, arg1, sizeof(arg1));
        if (gInsideHouse[playerid] != -1)
        {
            new h = gInsideHouse[playerid];
            SetPlayerInterior(playerid, 0);
            SetPlayerVirtualWorld(playerid, 0);
            SetPlayerPos(playerid, gHouseX[h], gHouseY[h], gHouseZ[h]);
            SetPlayerFacingAngle(playerid, gHouseA[h]);
            gInsideHouse[playerid] = -1;
            return SendClientMessage(playerid, COLOR_ORANGE, "Вы вышли из дома.");
        }
        new h = FindNearestHouse(playerid, 3.0);
        if (h == -1) return SendClientMessage(playerid, COLOR_RED, "Подойдите к двери дома.");
        if (gHouseLocked[h] && gHouseOwner[h] != gAccountID[playerid] && gAdmin[playerid] < 1)
            return SendClientMessage(playerid, COLOR_RED, "Дверь заперта.");
        if (gHouseOwner[h] == 0 && gAdmin[playerid] < 1) return SendClientMessage(playerid, COLOR_RED, "Дом не куплен. Купить: /buyhouse.");
        SetPlayerInterior(playerid, gHouseInterior[h]);
        SetPlayerVirtualWorld(playerid, HOUSE_WORLD_BASE + gHouseDBID[h]);
        SetPlayerPos(playerid, gHouseIntX[h], gHouseIntY[h], gHouseIntZ[h]);
        SetPlayerFacingAngle(playerid, gHouseIntA[h]);
        gInsideHouse[playerid] = h;
        return SendClientMessage(playerid, COLOR_ORANGE, "Вы вошли в дом. Выход: /house.");
    }
    if (!strcmp(cmd, "/houselock", true))
    {
        new h = FindNearestHouse(playerid, 3.0);
        if (h == -1 || gHouseOwner[h] != gAccountID[playerid]) return SendClientMessage(playerid, COLOR_RED, "Вы не владелец этого дома.");
        gHouseLocked[h] = !gHouseLocked[h];
        mysql_format(g_SQL, query, sizeof(query), "UPDATE `houses` SET `locked`=%d WHERE `id`=%d", gHouseLocked[h], gHouseDBID[h]);
        mysql_tquery(g_SQL, query);
        return SendClientMessage(playerid, COLOR_GREEN, gHouseLocked[h] ? "Дом закрыт." : "Дом открыт.");
    }
    if (!strcmp(cmd, "/buybiz", true))
    {
        new b = FindNearestBusiness(playerid, 3.0);
        if (b == -1) return SendClientMessage(playerid, COLOR_RED, "Рядом нет бизнеса для покупки.");
        if (gBusinessOwner[b] != 0) return SendClientMessage(playerid, COLOR_RED, "Бизнес уже куплен.");
        if (!RemovePlayerCash(playerid, gBusinessPrice[b])) return SendClientMessage(playerid, COLOR_RED, "Недостаточно денег.");
        gBusinessOwner[b] = gAccountID[playerid];
        mysql_format(g_SQL, query, sizeof(query), "UPDATE `businesses` SET `owner_id`=%d WHERE `id`=%d AND `owner_id`=0", gAccountID[playerid], gBusinessDBID[b]);
        mysql_tquery(g_SQL, query);
        RefreshBusinessLabel(b); SaveCharacter(playerid);
        return SendClientMessage(playerid, COLOR_GREEN, "Вы приобрели бизнес.");
    }
    if (!strcmp(cmd, "/bizcollect", true))
    {
        new b = FindNearestBusiness(playerid, 3.0);
        if (b == -1 || gBusinessOwner[b] != gAccountID[playerid]) return SendClientMessage(playerid, COLOR_RED, "Вы не владелец этого бизнеса.");
        if (gBusinessSafe[b] <= 0) return SendClientMessage(playerid, COLOR_RED, "В кассе пока нет денег.");
        amount = gBusinessSafe[b];
        if (!AddPlayerCash(playerid, amount)) return SendClientMessage(playerid, COLOR_RED, "Слишком много наличных.");
        gBusinessSafe[b] = 0;
        mysql_format(g_SQL, query, sizeof(query), "UPDATE `businesses` SET `safe_money`=0 WHERE `id`=%d", gBusinessDBID[b]);
        mysql_tquery(g_SQL, query);
        RefreshBusinessLabel(b); SaveCharacter(playerid);
        format(message, sizeof(message), "Вы забрали из кассы $%d.", amount);
        return SendClientMessage(playerid, COLOR_GREEN, message);
    }

    // ------------------------- HANDSHAKE / RP ACTION -----------------------
    if (!strcmp(cmd, "/hi", true))
    {
        GetToken(cmdtext, index, arg1, sizeof(arg1)); targetid = strval(arg1);
        if (!strlen(arg1) || targetid < 0 || targetid >= MAX_PLAYERS || !IsValidLoggedPlayer(targetid) || targetid == playerid)
            return SendUsage(playerid, "Использование: /hi [id]");
        if (GetPlayerVirtualWorld(targetid) != GetPlayerVirtualWorld(playerid) || GetPlayerInterior(targetid) != GetPlayerInterior(playerid))
            return SendClientMessage(playerid, COLOR_RED, "Игрок слишком далеко.");
        new Float:px, Float:py, Float:pz; GetPlayerPos(playerid, px, py, pz);
        if (GetPlayerDistanceFromPoint(targetid, px, py, pz) > 3.0) return SendClientMessage(playerid, COLOR_RED, "Игрок слишком далеко.");
        pOfferFrom[targetid] = playerid;
        format(message, sizeof(message), "%s(%d) предлагает пожать руку. Введите /yes или /noy.", name, playerid);
        SendClientMessage(targetid, COLOR_ORANGE, message);
        return SendClientMessage(playerid, COLOR_GREEN, "Предложение отправлено.");
    }
    if (!strcmp(cmd, "/yes", true) || !strcmp(cmd, "/noy", true))
    {
        targetid = pOfferFrom[playerid];
        if (targetid < 0 || targetid >= MAX_PLAYERS || !IsValidLoggedPlayer(targetid))
        { pOfferFrom[playerid] = INVALID_PLAYER_ID; return SendClientMessage(playerid, COLOR_RED, "Нет активного предложения."); }
        pOfferFrom[playerid] = INVALID_PLAYER_ID;
        if (!strcmp(cmd, "/noy", true))
        {
            SendClientMessage(targetid, COLOR_RED, "Игрок отказался пожать руку.");
            return SendClientMessage(playerid, COLOR_ORANGE, "Вы отказались.");
        }
        new Float:px, Float:py, Float:pz; GetPlayerPos(playerid, px, py, pz);
        if (GetPlayerVirtualWorld(targetid) != GetPlayerVirtualWorld(playerid) || GetPlayerInterior(targetid) != GetPlayerInterior(playerid) || GetPlayerDistanceFromPoint(targetid, px, py, pz) > 3.0)
            return SendClientMessage(playerid, COLOR_RED, "Игрок слишком далеко.");
        ApplyAnimation(playerid, "GANGS", "prt_gnd_shk", 4.0, 0, 0, 0, 0, 0, 1);
        ApplyAnimation(targetid, "GANGS", "prt_gnd_shk", 4.0, 0, 0, 0, 0, 0, 1);
        GetPlayerName(targetid, targetName, sizeof(targetName));
        format(message, sizeof(message), "{FF7900}* %s и %s пожали друг другу руки.", targetName, name);
        SendNearbyMessage(playerid, RP_RADIUS, message);
        SetActionTag(playerid, "Жмёт руку"); SetActionTag(targetid, "Жмёт руку");
        return 1;
    }

    // ------------------------- REPORT SYSTEM -------------------------------
    if (!strcmp(cmd, "/report", true))
    {
        GetRemaining(cmdtext, index, args, sizeof(args));
        if (!strlen(args)) return SendUsage(playerid, "Использование: /report [текст]");
        if (gReportCooldown[playerid] > gettime()) return SendClientMessage(playerid, COLOR_RED, "Подождите перед следующей жалобой.");
        if (gTotalReports >= MAX_REPORTS) return SendClientMessage(playerid, COLOR_RED, "Очередь жалоб заполнена.");
        for (new i = 0; i < gTotalReports; i++) if (gReportSender[i] == playerid) return SendClientMessage(playerid, COLOR_RED, "У вас уже есть жалоба в очереди.");
        gReportSender[gTotalReports] = playerid;
        format(gReportMessage[gTotalReports], 128, "%s", args);
        gTotalReports++;
        gReportCooldown[playerid] = gettime() + 60;
        SendClientMessage(playerid, COLOR_GREEN, "Жалоба отправлена администрации.");
        format(message, sizeof(message), "[REPORT] %s(%d): %s", name, playerid, args);
        for (new i = 0; i < MAX_PLAYERS; i++) if (IsValidLoggedPlayer(i) && gAdmin[i] >= 1) SendClientMessage(i, COLOR_ORANGE, message);
        return 1;
    }
    if (!strcmp(cmd, "/reports", true))
    {
        if (gAdmin[playerid] < 1) return SendClientMessage(playerid, COLOR_RED, "Недостаточно прав.");
        if (gTotalReports == 0) return SendClientMessage(playerid, COLOR_ORANGE, "Очередь жалоб пуста.");
        for (new i = 0; i < gTotalReports; i++)
        {
            if (gReportSender[i] >= 0 && IsPlayerConnected(gReportSender[i]))
            {
                new reportName[MAX_PLAYER_NAME];
                GetPlayerName(gReportSender[i], reportName, sizeof(reportName));
                format(message, sizeof(message), "#%d %s(%d): %s", i + 1, reportName, gReportSender[i], gReportMessage[i]);
            }
            else format(message, sizeof(message), "#%d [offline]: %s", i + 1, gReportMessage[i]);
            SendClientMessage(playerid, COLOR_ORANGE, message);
        }
        return 1;
    }
    if (!strcmp(cmd, "/rep", true) || !strcmp(cmd, "/ans", true))
    {
        if (gAdmin[playerid] < 1) return SendClientMessage(playerid, COLOR_RED, "Недостаточно прав.");
        GetRemaining(cmdtext, index, args, sizeof(args));
        if (!strlen(args)) return SendUsage(playerid, "Использование: /rep [ответ]");
        if (gTotalReports == 0) return SendClientMessage(playerid, COLOR_RED, "Очередь жалоб пуста.");
        targetid = gReportSender[0];
        if (targetid >= 0 && IsValidLoggedPlayer(targetid))
        {
            format(message, sizeof(message), "Администратор %s ответил: %s", name, args);
            SendClientMessage(targetid, COLOR_YELLOW, message);
        }
        for (new i = 0; i < gTotalReports - 1; i++)
        {
            gReportSender[i] = gReportSender[i + 1];
            format(gReportMessage[i], 128, "%s", gReportMessage[i + 1]);
        }
        gTotalReports--;
        gReportSender[gTotalReports] = INVALID_PLAYER_ID;
        gReportMessage[gTotalReports][0] = EOS;
        return SendClientMessage(playerid, COLOR_GREEN, "Жалоба обработана.");
    }

    // ------------------------- ADMINISTRATION ------------------------------
    if (!strcmp(cmd, "/givedonate", true))
    {
        if (gAdmin[playerid] < MAX_ADMIN_LEVEL)
            return SendClientMessage(playerid, COLOR_RED, "\xc2\xfb\xe4\xe0\xe2\xe0\xf2\xfc\x20\xe4\xee\xed\xe0\xf2\x2d\xee\xf7\xea\xe8\x20\xec\xee\xe6\xe5\xf2\x20\xf2\xee\xeb\xfc\xea\xee\x20\xe0\xe4\xec\xe8\xed\xe8\xf1\xf2\xf0\xe0\xf2\xee\xf0\x20\x31\x33\x20\xf3\xf0\xee\xe2\xed\xff\x2e");
        GetToken(cmdtext, index, arg1, sizeof(arg1));
        GetToken(cmdtext, index, arg2, sizeof(arg2));
        targetid = strval(arg1);
        amount = strval(arg2);
        if (!strlen(arg1) || !strlen(arg2) || targetid < 0 || targetid >= MAX_PLAYERS || !IsValidLoggedPlayer(targetid))
            return SendUsage(playerid, "\xc8\xf1\xef\xee\xeb\xfc\xe7\xee\xe2\xe0\xed\xe8\xe5\x3a\x20\x2f\x67\x69\x76\x65\x64\x6f\x6e\x61\x74\x65\x20\x5b\x69\x64\x20\xe8\xe3\xf0\xee\xea\xe0\x5d\x20\x5b\xea\xee\xeb\xe8\xf7\xe5\xf1\xf2\xe2\xee\x5d");
        if (amount < 1 || amount > 1000000 || gDonate[targetid] > 2000000000 - amount)
            return SendClientMessage(playerid, COLOR_RED, "\xca\xee\xeb\xe8\xf7\xe5\xf1\xf2\xe2\xee\x20\xe4\xee\xeb\xe6\xed\xee\x20\xe1\xfb\xf2\xfc\x20\xee\xf2\x20\x31\x20\xe4\xee\x20\x31\x30\x30\x30\x30\x30\x30\x3b\x20\xe1\xe0\xeb\xe0\xed\xf1\x20\xed\xe5\x20\xe4\xee\xeb\xe6\xe5\xed\x20\xef\xf0\xe5\xe2\xfb\xf8\xe0\xf2\xfc\x20\x32\x20\xec\xe8\xeb\xeb\xe8\xe0\xf0\xe4\xe0\x2e");

        gDonate[targetid] += amount;
        mysql_format(g_SQL, query, sizeof(query),
            "UPDATE `accounts` SET `donate`=`donate`+%d WHERE `id`=%d", amount, gAccountID[targetid]);
        mysql_tquery(g_SQL, query);
        format(message, sizeof(message), "\xc2\xfb\x20\xe2\xfb\xe4\xe0\xeb\xe8\x20\xe8\xe3\xf0\xee\xea\xf3\x20\x25\x64\x20\xe4\xee\xed\xe0\xf2\x2d\xee\xf7\xea\xee\xe2\x3a\x20\x25\x64\x2e\x20\xcd\xee\xe2\xfb\xe9\x20\xe1\xe0\xeb\xe0\xed\xf1\x3a\x20\x25\x64\x2e", amount, targetid, gDonate[targetid]);
        SendClientMessage(playerid, COLOR_GREEN, message);
        format(message, sizeof(message), "\xc0\xe4\xec\xe8\xed\xe8\xf1\xf2\xf0\xe0\xf2\xee\xf0\x20\xe2\xfb\xe4\xe0\xeb\x20\xe2\xe0\xec\x20\x25\x64\x20\xe4\xee\xed\xe0\xf2\x2d\xee\xf7\xea\xee\xe2\x2e\x20\xc1\xe0\xeb\xe0\xed\xf1\x3a\x20\x25\x64\x2e", amount, gDonate[targetid]);
        SendClientMessage(targetid, COLOR_YELLOW, message);
        return 1;
    }
    if (!strcmp(cmd, "/makeadmin", true))
    {
        if (gAdmin[playerid] < MAX_ADMIN_LEVEL) return SendClientMessage(playerid, COLOR_RED, "Требуется 13-й уровень администратора.");
        GetToken(cmdtext, index, arg1, sizeof(arg1)); GetToken(cmdtext, index, arg2, sizeof(arg2));
        targetid = strval(arg1); value = strval(arg2);
        if (!strlen(arg1) || !strlen(arg2) || targetid < 0 || targetid >= MAX_PLAYERS || !IsValidLoggedPlayer(targetid))
            return SendUsage(playerid, "Использование: /makeadmin [id] [0-13]");
        if (value < 0 || value > MAX_ADMIN_LEVEL) return SendClientMessage(playerid, COLOR_RED, "Уровень должен быть 0-13.");
        if (targetid == playerid || gAdmin[targetid] >= gAdmin[playerid] || value >= gAdmin[playerid])
            return SendClientMessage(playerid, COLOR_RED, "Нельзя изменять равного/старшего администратора или выдавать свой уровень.");
        gAdmin[targetid] = value;
        mysql_format(g_SQL, query, sizeof(query), "UPDATE `accounts` SET `admin_level`=%d WHERE `id`=%d", value, gAccountID[targetid]);
        mysql_tquery(g_SQL, query);
        SaveCharacter(targetid);
        format(message, sizeof(message), "Вы установили игроку %d уровень администратора %d.", targetid, value);
        SendClientMessage(playerid, COLOR_GREEN, message);
        format(message, sizeof(message), "Администратор %s изменил ваш уровень до %d.", name, value);
        return SendClientMessage(targetid, COLOR_YELLOW, message);
    }
    if (!strcmp(cmd, "/kick", true) || !strcmp(cmd, "/ban", true))
    {
        if (gAdmin[playerid] < 1) return SendClientMessage(playerid, COLOR_RED, "Недостаточно прав.");
        GetToken(cmdtext, index, arg1, sizeof(arg1));
        targetid = strval(arg1);
        if (!strlen(arg1) || targetid < 0 || targetid >= MAX_PLAYERS || !IsValidLoggedPlayer(targetid)) return SendUsage(playerid, "Использование: /kick [id] [причина] или /ban [id] [минуты] [причина]");
        if (gAdmin[targetid] >= gAdmin[playerid]) return SendClientMessage(playerid, COLOR_RED, "Нельзя наказать администратора равного или старшего уровня.");
        if (!strcmp(cmd, "/kick", true))
        {
            GetRemaining(cmdtext, index, args, sizeof(args));
            if (!strlen(args)) format(args, sizeof(args), "Без указания причины");
            format(message, sizeof(message), "Администратор %s исключил вас. Причина: %s", name, args);
            SendClientMessage(targetid, COLOR_RED, message);
            format(message, sizeof(message), "[ADMIN] %s kicked %d. Reason: %s", name, targetid, args);
            SendClientMessageToAll(COLOR_ORANGE, message);
            Kick(targetid);
            return 1;
        }
        GetToken(cmdtext, index, arg2, sizeof(arg2));
        amount = strval(arg2);
        GetRemaining(cmdtext, index, args, sizeof(args));
        if (amount < 1) amount = 60;
        if (amount > 525600) amount = 525600;
        if (!strlen(args)) format(args, sizeof(args), "Без указания причины");
        gBannedUntil[targetid] = gettime() + amount * 60;
        mysql_format(g_SQL, query, sizeof(query), "UPDATE `accounts` SET `banned_until`=%d,`ban_reason`='%e' WHERE `id`=%d", gBannedUntil[targetid], args, gAccountID[targetid]);
        mysql_tquery(g_SQL, query);
        format(message, sizeof(message), "Вы заблокированы на %d минут. Причина: %s", amount, args);
        SendClientMessage(targetid, COLOR_RED, message);
        format(message, sizeof(message), "[ADMIN] %s banned %d for %d minutes. %s", name, targetid, amount, args);
        SendClientMessageToAll(COLOR_ORANGE, message);
        SetTimerEx("DelayedKick", 800, false, "i", targetid);
        return 1;
    }
    if (!strcmp(cmd, "/mute", true) || !strcmp(cmd, "/unmute", true))
    {
        if (gAdmin[playerid] < 1) return SendClientMessage(playerid, COLOR_RED, "Недостаточно прав.");
        GetToken(cmdtext, index, arg1, sizeof(arg1)); targetid = strval(arg1);
        if (!strlen(arg1) || targetid < 0 || targetid >= MAX_PLAYERS || !IsValidLoggedPlayer(targetid)) return SendUsage(playerid, "Использование: /mute [id] [минуты] или /unmute [id]");
        if (gAdmin[targetid] >= gAdmin[playerid]) return SendClientMessage(playerid, COLOR_RED, "Нельзя наказать администратора равного или старшего уровня.");
        if (!strcmp(cmd, "/unmute", true)) gMutedUntil[targetid] = 0;
        else
        {
            GetToken(cmdtext, index, arg2, sizeof(arg2)); amount = strval(arg2);
            if (amount < 1) amount = 10;
            if (amount > 10080) amount = 10080;
            gMutedUntil[targetid] = gettime() + amount * 60;
        }
        mysql_format(g_SQL, query, sizeof(query), "UPDATE `accounts` SET `muted_until`=%d WHERE `id`=%d", gMutedUntil[targetid], gAccountID[targetid]);
        mysql_tquery(g_SQL, query);
        return SendClientMessage(targetid, COLOR_ORANGE, gMutedUntil[targetid] ? "Вы получили блокировку чата." : "Блокировка чата снята.");
    }
    if (!strcmp(cmd, "/setcash", true))
    {
        if (gAdmin[playerid] < 5) return SendClientMessage(playerid, COLOR_RED, "Требуется 5-й уровень администратора.");
        GetToken(cmdtext, index, arg1, sizeof(arg1)); GetToken(cmdtext, index, arg2, sizeof(arg2));
        targetid = strval(arg1); amount = strval(arg2);
        if (!strlen(arg1) || !strlen(arg2) || targetid < 0 || targetid >= MAX_PLAYERS || !IsValidLoggedPlayer(targetid) || amount < 0)
            return SendUsage(playerid, "Использование: /setcash [id] [сумма]");
        SetPlayerCash(targetid, amount); SaveCharacter(targetid);
        return SendClientMessage(playerid, COLOR_GREEN, "Баланс игрока изменён.");
    }
    if (!strcmp(cmd, "/setskin", true))
    {
        if (gAdmin[playerid] < 1) return SendClientMessage(playerid, COLOR_RED, "Недостаточно прав.");
        GetToken(cmdtext, index, arg1, sizeof(arg1)); GetToken(cmdtext, index, arg2, sizeof(arg2));
        targetid = strval(arg1); value = strval(arg2);
        if (!strlen(arg1) || !strlen(arg2) || targetid < 0 || targetid >= MAX_PLAYERS || !IsValidLoggedPlayer(targetid) || value < 0 || value > 311 || value == 74)
            return SendUsage(playerid, "Использование: /setskin [id] [0-311]");
        gSkin[targetid] = value; SetPlayerSkin(targetid, value); SaveCharacter(targetid);
        return SendClientMessage(playerid, COLOR_GREEN, "Скин изменён.");
    }
    if (!strcmp(cmd, "/givegun", true))
    {
        if (gAdmin[playerid] < 1) return SendClientMessage(playerid, COLOR_RED, "Недостаточно прав.");
        GetToken(cmdtext, index, arg1, sizeof(arg1)); GetToken(cmdtext, index, arg2, sizeof(arg2)); GetToken(cmdtext, index, arg3, sizeof(arg3));
        targetid = strval(arg1); value = strval(arg2); amount = strval(arg3);
        if (!strlen(arg1) || !strlen(arg2) || targetid < 0 || targetid >= MAX_PLAYERS || !IsValidLoggedPlayer(targetid) || value < 1 || value > 46)
            return SendUsage(playerid, "Использование: /givegun [id] [оружие] [патроны]");
        if (amount < 1) amount = 100;
        if (amount > 10000) amount = 10000;
        GivePlayerWeapon(targetid, value, amount);
        return SendClientMessage(playerid, COLOR_GREEN, "Оружие выдано.");
    }
    if (!strcmp(cmd, "/veh", true))
    {
        if (gAdmin[playerid] < 1) return SendClientMessage(playerid, COLOR_RED, "Недостаточно прав.");
        GetToken(cmdtext, index, arg1, sizeof(arg1)); GetToken(cmdtext, index, arg2, sizeof(arg2)); GetToken(cmdtext, index, arg3, sizeof(arg3));
        value = strval(arg1); new color1 = strlen(arg2) ? strval(arg2) : 1; new color2 = strlen(arg3) ? strval(arg3) : 1;
        if (value < 400 || value > 611 || color1 < 0 || color1 > 255 || color2 < 0 || color2 > 255)
            return SendUsage(playerid, "Использование: /veh [model 400-611] [цвет1] [цвет2]");
        new Float:x, Float:y, Float:z, Float:a; GetPlayerPos(playerid, x, y, z); GetPlayerFacingAngle(playerid, a);
        if (gLastAdminVehicle[playerid] != INVALID_VEHICLE_ID) DestroyAdminVehicle(gLastAdminVehicle[playerid]);
        gLastAdminVehicle[playerid] = CreateVehicle(value, x + 2.0 * floatsin(-a, degrees), y + 2.0 * floatcos(-a, degrees), z + 1.0, a, color1, color2, -1);
        if (gLastAdminVehicle[playerid] == INVALID_VEHICLE_ID) return SendClientMessage(playerid, COLOR_RED, "Не удалось создать транспорт.");
        LinkVehicleToInterior(gLastAdminVehicle[playerid], GetPlayerInterior(playerid));
        SetVehicleVirtualWorld(gLastAdminVehicle[playerid], GetPlayerVirtualWorld(playerid));
        GenerateAdminVehiclePlate(gLastAdminVehicle[playerid]);
        PutPlayerInVehicle(playerid, gLastAdminVehicle[playerid], 0);
        return SendClientMessage(playerid, COLOR_GREEN, "Транспорт создан.");
    }
    if (!strcmp(cmd, "/ascoot", true))
    {
        if (gAdmin[playerid] < 1) return SendClientMessage(playerid, COLOR_RED, "Недостаточно прав.");
        GetToken(cmdtext, index, arg1, sizeof(arg1)); targetid = strval(arg1);
        if (!strlen(arg1) || targetid < 0 || targetid >= MAX_PLAYERS || !IsValidLoggedPlayer(targetid)) return SendUsage(playerid, "Использование: /ascoot [id]");
        new Float:x, Float:y, Float:z, Float:a; GetPlayerPos(targetid, x, y, z); GetPlayerFacingAngle(targetid, a);
        if (gScooterTimer[playerid] != 0) KillTimer(gScooterTimer[playerid]);
        if (gAdminScooter[playerid] != INVALID_VEHICLE_ID) DestroyAdminVehicle(gAdminScooter[playerid]);
        gAdminScooter[playerid] = CreateVehicle(462, x + 1.5, y + 1.5, z + 0.5, a, 1, 1, -1);
        if (gAdminScooter[playerid] == INVALID_VEHICLE_ID) return SendClientMessage(playerid, COLOR_RED, "Лимит транспорта достигнут.");
        LinkVehicleToInterior(gAdminScooter[playerid], GetPlayerInterior(targetid));
        SetVehicleVirtualWorld(gAdminScooter[playerid], GetPlayerVirtualWorld(targetid));
        GenerateAdminVehiclePlate(gAdminScooter[playerid]);
        PutPlayerInVehicle(targetid, gAdminScooter[playerid], 0);
        return SendClientMessage(playerid, COLOR_GREEN, "Временный скутер выдан.");
    }
    if (!strcmp(cmd, "/sp", true) || !strcmp(cmd, "/re", true))
    {
        if (gAdmin[playerid] < 1) return SendClientMessage(playerid, COLOR_RED, "Недостаточно прав.");
        GetToken(cmdtext, index, arg1, sizeof(arg1)); targetid = strval(arg1);
        if (!strlen(arg1) || targetid < 0 || targetid >= MAX_PLAYERS || !IsValidLoggedPlayer(targetid) || targetid == playerid)
            return SendUsage(playerid, "Использование: /sp [id]");
        if (!gSpectating[playerid])
        {
            GetPlayerPos(playerid, gAdminOldX[playerid], gAdminOldY[playerid], gAdminOldZ[playerid]);
            GetPlayerFacingAngle(playerid, gAdminOldA[playerid]);
            gAdminOldInt[playerid] = GetPlayerInterior(playerid); gAdminOldVW[playerid] = GetPlayerVirtualWorld(playerid);
        }
        TogglePlayerSpectating(playerid, true);
        if (IsPlayerInAnyVehicle(targetid)) PlayerSpectateVehicle(playerid, GetPlayerVehicleID(targetid));
        else PlayerSpectatePlayer(playerid, targetid);
        SetPlayerInterior(playerid, GetPlayerInterior(targetid)); SetPlayerVirtualWorld(playerid, GetPlayerVirtualWorld(targetid));
        gSpectating[playerid] = true; gSpectateID[playerid] = targetid;
        return SendClientMessage(playerid, COLOR_ORANGE, "Режим наблюдения включён. /spoff — выйти.");
    }
    if (!strcmp(cmd, "/spoff", true) || !strcmp(cmd, "/reoff", true))
    {
        if (gAdmin[playerid] < 1 || !gSpectating[playerid]) return SendClientMessage(playerid, COLOR_RED, "Вы не ведёте наблюдение.");
        gSpectating[playerid] = false; gSpectateID[playerid] = INVALID_PLAYER_ID;
        TogglePlayerSpectating(playerid, false);
        SetSpawnInfo(playerid, 0, gSkin[playerid], gAdminOldX[playerid], gAdminOldY[playerid], gAdminOldZ[playerid], gAdminOldA[playerid], 0, 0, 0, 0, 0, 0);
        SpawnPlayer(playerid); SetPlayerInterior(playerid, gAdminOldInt[playerid]); SetPlayerVirtualWorld(playerid, gAdminOldVW[playerid]);
        return SendClientMessage(playerid, COLOR_ORANGE, "Наблюдение завершено.");
    }
    if (!strcmp(cmd, "/goto", true) || !strcmp(cmd, "/gethere", true))
    {
        if (gAdmin[playerid] < 1) return SendClientMessage(playerid, COLOR_RED, "Недостаточно прав.");
        GetToken(cmdtext, index, arg1, sizeof(arg1)); targetid = strval(arg1);
        if (!strlen(arg1) || targetid < 0 || targetid >= MAX_PLAYERS || !IsValidLoggedPlayer(targetid) || targetid == playerid)
            return SendUsage(playerid, "Использование: /goto [id] или /gethere [id]");
        new Float:x, Float:y, Float:z;
        if (!strcmp(cmd, "/goto", true))
        {
            GetPlayerPos(targetid, x, y, z); SetPlayerInterior(playerid, GetPlayerInterior(targetid)); SetPlayerVirtualWorld(playerid, GetPlayerVirtualWorld(targetid));
            SetPlayerPos(playerid, x + 1.0, y, z);
        }
        else
        {
            GetPlayerPos(playerid, x, y, z); SetPlayerInterior(targetid, GetPlayerInterior(playerid)); SetPlayerVirtualWorld(targetid, GetPlayerVirtualWorld(playerid));
            SetPlayerPos(targetid, x + 1.0, y, z);
        }
        return 1;
    }
    
    if (!strcmp(cmdtext, "/cef", true))
    {
        if (!gCefReady[playerid])
        {
            SendClientMessage(playerid, -1, "CEF is not ready.");
            return 1;
        }

        CEF_CreateBrowser(
            playerid,
            1000,
            "http://cef/login/index.html",
            false
        );

        return 1;
    }

    // ------------------------- HELP / UNKNOWN COMMAND ----------------------
    if (!strcmp(cmd, "/help", true) || !strcmp(cmd, "/commands", true))
    {
        SendClientMessage(playerid, COLOR_ORANGE, "RP: /me /do /try /b /w /s /low /hi /yes /noy /report");
        SendClientMessage(playerid, COLOR_ORANGE, "Экономика: /stats /pay /deposit /withdraw /inventory /use /buyitem /license");
        SendClientMessage(playerid, COLOR_ORANGE, "Работа/фракция: /job /jobset /quitjob /work /f /finvite /fleave");
        SendClientMessage(playerid, COLOR_ORANGE, "Недвижимость: /buyhouse /house /houselock /buybiz /bizcollect");
        SendClientMessage(playerid, COLOR_ORANGE, "Транспорт: /buycar /car /carpark /carsell /radio /bradio /turn /engine /lights /lock /nitro /fuel /refuel");
        SendClientMessage(playerid, COLOR_ORANGE, "\xc4\xee\xed\xe0\xf2\x3a\x20\x2f\x64\x6f\x6e\x61\x74\x65\x20\x97\x20\xef\xee\xea\xf3\xef\xea\xe0\x20\xed\xee\xec\xe5\xf0\xe0\x20\xed\xe0\x20\xeb\xe8\xf7\xed\xfb\xe9\x20\xe0\xe2\xf2\xee\xec\xee\xe1\xe8\xeb\xfc");
        if (gAdmin[playerid] > 0) SendClientMessage(playerid, COLOR_RED, "Админ: /reports /rep /kick /ban /mute /unmute /setcash /setskin /veh /sp /spoff /goto /gethere /makeadmin /givedonate");
        if (gAdmin[playerid] > 0) SendClientMessage(playerid, COLOR_RED, "Admin: /pos [location name] /musicreload");
        return 1;
    }
    format(message, sizeof(message), "Неизвестная команда: %s. Используйте /help.", cmd);
    SendClientMessage(playerid, COLOR_RED, message);
    return 1;
}

public OnPlayerText(playerid, text[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (gMutedUntil[playerid] > gettime())
    {
        SendClientMessage(playerid, COLOR_RED, "Ваш чат заблокирован администрацией.");
        return 0;
    }
    if (!ChatCooldown(playerid)) return 0;
    BR_IntegratedRecordChat(playerid);
    new name[MAX_PLAYER_NAME], message[192], label[144];
    GetPlayerName(playerid, name, sizeof(name));
    format(message, sizeof(message), "{FFFFFF}%s{FF7900}(%d){FFFFFF}: %s", name, playerid, text);
    SendNearbyMessage(playerid, CHAT_RADIUS, message);
    if (!IsPlayerInAnyVehicle(playerid)) ApplyAnimation(playerid, "GANGS", "GANG_TALK", 4.1, 0, 1, 1, 0, 2000, 1);
    if (gChatTagTimer[playerid] != 0) KillTimer(gChatTagTimer[playerid]);
    if (gChatTagReady[playerid]) Delete3DTextLabel(gChatTag[playerid]);
    format(label, sizeof(label), "{EEEEEE}%s", text);
    gChatTag[playerid] = Create3DTextLabel(label, COLOR_WHITE, 0.0, 0.0, 0.0, 20.0, 0, 1);
    Attach3DTextLabelToPlayer(gChatTag[playerid], playerid, 0.0, 0.0, 0.10);
    gChatTagReady[playerid] = true;
    gChatTagTimer[playerid] = SetTimerEx("ClearChatTag", 4000, false, "i", playerid);
    return 0;
}

// ---------------------------------------------------------------------------
// Vehicle and TextDraw callbacks
// ---------------------------------------------------------------------------

public OnPlayerClickPlayerTextDraw(playerid, PlayerText:playertextid)
{
    if (BR_IntegratedPlayerTextClick(playerid, playertextid)) return 1;
    if (gInventoryOpen[playerid] && gInventoryTDReady[playerid])
    {
        if (playertextid == gInventoryTD[playerid][INV_CLOSE])
        {
            HideInventory(playerid);
            return 1;
        }
        if (playertextid == gInventoryTD[playerid][INV_USE])
        {
            if (gInventorySelectedSlot[playerid] < 0)
                SendClientMessage(playerid, COLOR_ORANGE, "Select an item first.");
            else
                UseInventoryItemSlot(playerid, gInventorySelectedSlot[playerid]);
            RefreshInventoryTextDraw(playerid);
            return 1;
        }
        for (new slot = 0; slot < INVENTORY_SLOT_COUNT; slot++)
        {
            if (playertextid == gInventoryTD[playerid][INVENTORY_SLOT_FIRST + slot])
            {
                gInventorySelectedSlot[playerid] = slot;
                RefreshInventoryTextDraw(playerid);
                return 1;
            }
        }
        return 0;
    }

    if (!gRadioOpen[playerid] || !gRadioTDReady[playerid]) return 0;
    if (playertextid == gRadioTD[playerid][RADIO_CLOSE])
    {
        gRadioOpen[playerid] = false;
        for (new i = 0; i < RADIO_COUNT; i++) PlayerTextDrawHide(playerid, gRadioTD[playerid][i]);
        CancelSelectTextDraw(playerid);
        return 1;
    }
    if (playertextid == gRadioTD[playerid][RADIO_1])
        SetVehicleRadioStation(playerid, gRadioPage[playerid] * RADIO_BUTTON_COUNT + 1);
    else if (playertextid == gRadioTD[playerid][RADIO_2])
        SetVehicleRadioStation(playerid, gRadioPage[playerid] * RADIO_BUTTON_COUNT + 2);
    else if (playertextid == gRadioTD[playerid][RADIO_3])
        SetVehicleRadioStation(playerid, gRadioPage[playerid] * RADIO_BUTTON_COUNT + 3);
    else if (playertextid == gRadioTD[playerid][RADIO_PREV])
        RadioChangePage(playerid, -1);
    else if (playertextid == gRadioTD[playerid][RADIO_NEXT])
        RadioChangePage(playerid, 1);
    else if (playertextid == gRadioTD[playerid][RADIO_PLAY])
    {
        new vehicleid = GetPlayerVehicleID(playerid);
        new station = gVehicleRadioLastStation[vehicleid];
        if (gRadioStationCount <= 0)
            return SendClientMessage(playerid, COLOR_RED, "В music.json нет доступных радиостанций.");
        if (station < 1 || station > gRadioStationCount) station = 1;
        SetVehicleRadioStation(playerid, station);
    }
    else if (playertextid == gRadioTD[playerid][RADIO_STOP]) SetVehicleRadioStation(playerid, 0);
    else return 0;
    RefreshRadioTablet(playerid);
    return 1;
}

public OnPlayerClickTextDraw(playerid, Text:clickedid)
{
    if (BR_IntegratedTextDrawEscape(playerid, clickedid)) return 1;
    if (clickedid == Text:INVALID_TEXT_DRAW)
    {
        if (gInventoryOpen[playerid])
        {
            gInventoryOpen[playerid] = false;
            for (new i = 0; i < INV_TD_COUNT; i++)
                PlayerTextDrawHide(playerid, gInventoryTD[playerid][i]);
            return 1;
        }
        if (gRadioOpen[playerid])
        {
            gRadioOpen[playerid] = false;
            for (new i = 0; i < RADIO_COUNT; i++)
                PlayerTextDrawHide(playerid, gRadioTD[playerid][i]);
            return 1;
        }
    }
    return 0;
}

public OnVehicleSpawn(vehicleid)
{
    if (vehicleid <= 0 || vehicleid >= MAX_VEHICLES) return 1;
    BR_IntegratedVehicleSpawn(vehicleid);
    ClearVehicleTurnSignal(vehicleid);
    gVehicleRadioStation[vehicleid] = 0;
    RefreshVehicleRadioAudio(vehicleid);
    gVehicleRadioLastStation[vehicleid] = 0;
    gVehicleRadioDriver[vehicleid] = INVALID_PLAYER_ID;
    gVehicleRadioStartedAt[vehicleid] = 0;
    SetVehicleFuel(vehicleid, 100.0);
    gVehicleNitro[vehicleid] = false;
    if (strlen(gCustomVehiclePlateText[vehicleid]) == 8)
    {
        new savedPlate[9];
        format(savedPlate, sizeof(savedPlate), "%s", gCustomVehiclePlateText[vehicleid]);
        SetCustomVehiclePlate(vehicleid, savedPlate);
    }
    BR_InsuranceOnVehicleSpawn(vehicleid);
    return 1;
}

public OnVehicleDeath(vehicleid, killerid)
{
    #pragma unused killerid
    if (vehicleid <= 0 || vehicleid >= MAX_VEHICLES) return 1;
    ClearVehicleTurnSignal(vehicleid);
    gVehicleRadioStation[vehicleid] = 0;
    RefreshVehicleRadioAudio(vehicleid);
    gVehicleRadioStartedAt[vehicleid] = 0;
    BR_InsuranceOnVehicleDeath(vehicleid);
    return 1;
}

public OnVehicleStreamIn(vehicleid, forplayerid)
{
    #pragma unused vehicleid, forplayerid
    return 1;
}

public OnPlayerExitVehicle(playerid, vehicleid)
{
    StopAudioStreamForPlayer(playerid);
    if (vehicleid > 0 && vehicleid < MAX_VEHICLES)
    {
        if (gVehicleRadioDriver[vehicleid] == playerid) gVehicleRadioDriver[vehicleid] = INVALID_PLAYER_ID;
        if (gTurnSignalOwner[vehicleid] == playerid && gTurnSignalState[vehicleid] != TURN_SIGNAL_NONE) ClearVehicleTurnSignal(vehicleid);
    }
    if (gRadioOpen[playerid])
    {
        gRadioOpen[playerid] = false;
        for (new i = 0; i < RADIO_COUNT; i++) PlayerTextDrawHide(playerid, gRadioTD[playerid][i]);
        CancelSelectTextDraw(playerid);
    }
    for (new i = 0; i < MAX_PLAYERS; i++)
    {
        if (gAdminScooter[i] == vehicleid)
        {
            if (gScooterTimer[i] != 0) KillTimer(gScooterTimer[i]);
            gScooterTimer[i] = SetTimerEx("DestroyAdminScooter", 60000, false, "ii", i, vehicleid);
            break;
        }
    }
    return 1;
}

public OnPlayerEnterCheckpoint(playerid)
{
    if (BR_IntegratedCheckpoint(playerid) == 1) BR_IntegratedRecordWork(playerid, 1);
    return 1;
}

public OnPlayerStateChange(playerid, newstate, oldstate)
{
    BR_IntegratedVehicleStateChange(playerid, newstate, oldstate);
    if (newstate == PLAYER_STATE_DRIVER && oldstate != PLAYER_STATE_DRIVER)
        BR_IntegratedRecordDriving(playerid);
    if (oldstate == PLAYER_STATE_DRIVER || oldstate == PLAYER_STATE_PASSENGER)
        StopAudioStreamForPlayer(playerid);
    if (gLoggedIn[playerid] && (newstate == PLAYER_STATE_DRIVER || newstate == PLAYER_STATE_PASSENGER))
    {
        new vehicleid = GetPlayerVehicleID(playerid);
        if (vehicleid > 0 && vehicleid < MAX_VEHICLES)
        {
            if (newstate == PLAYER_STATE_DRIVER) gVehicleRadioDriver[vehicleid] = playerid;
            StartVehicleRadioForPlayer(playerid, vehicleid);
            if (gRadioOpen[playerid]) RefreshRadioTablet(playerid);
        }
    }
    if (oldstate == PLAYER_STATE_DRIVER && newstate != PLAYER_STATE_DRIVER)
    {
        for (new vehicleid = 1; vehicleid < MAX_VEHICLES; vehicleid++)
        {
            if (gTurnSignalOwner[vehicleid] == playerid && gTurnSignalState[vehicleid] != TURN_SIGNAL_NONE)
                ClearVehicleTurnSignal(vehicleid);
            if (gVehicleRadioDriver[vehicleid] == playerid) gVehicleRadioDriver[vehicleid] = INVALID_PLAYER_ID;
        }
    }
    if (newstate == PLAYER_STATE_DRIVER)
    {
        new vehicleid = GetPlayerVehicleID(playerid);
        for (new i = 0; i < MAX_PLAYERS; i++)
        {
            if (gAdminScooter[i] == vehicleid)
            {
                if (gScooterTimer[i] != 0) KillTimer(gScooterTimer[i]);
                gScooterTimer[i] = 0;
            }
        }
    }
    return 1;
}

public DestroyAdminScooter(adminid, vehicleid)
{
    if (adminid < 0 || adminid >= MAX_PLAYERS) return 1;
    gScooterTimer[adminid] = 0;
    if (gAdminScooter[adminid] == vehicleid && vehicleid != INVALID_VEHICLE_ID)
    {
        DestroyAdminVehicle(vehicleid);
        gAdminScooter[adminid] = INVALID_VEHICLE_ID;
    }
    return 1;
}

stock BR_CEF_Init()
{
    print("[Blink Russia] Initializing CEF...");

    return 1;
}

public OnCefInitialize(
    playerid,
    bool:success,
    E_CEF_INIT_REASON:reason,
    const message[]
)
{
    gCefReady[playerid] = success;

    if (success)
    {
        printf("[Blink Russia] CEF ready for player %d", playerid);
    }
    else
    {
        printf(
            "[Blink Russia] CEF failed for player %d: %s",
            playerid,
            message
        );
    }

    return 1;
}
