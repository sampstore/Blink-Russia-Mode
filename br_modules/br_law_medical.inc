#if defined _BLINK_BR_LAW_MEDICAL_INC
    #endinput
#endif
#define _BLINK_BR_LAW_MEDICAL_INC

/* Police and medical gameplay. Faction checks are performed server-side. */
#define BR_LAW_POLICE_FACTION  (1)
#define BR_LAW_MEDIC_FACTION   (2)
#define BR_LAW_MAX_WANTED      (6)
#define BR_LAW_MAX_JAIL_MIN    (60)
#define BR_LAW_DIALOG_FINE     (4950)

new gBRWanted[MAX_PLAYERS];
new bool:gBRCuffed[MAX_PLAYERS];
new gBRJailUntil[MAX_PLAYERS];
new bool:gBRInjured[MAX_PLAYERS];
new bool:gBRJailPointReady;
new Float:gBRJailX;
new Float:gBRJailY;
new Float:gBRJailZ;
new gBRJailInterior;
new gBRJailWorld;
new Float:gBRReleaseX[MAX_PLAYERS];
new Float:gBRReleaseY[MAX_PLAYERS];
new Float:gBRReleaseZ[MAX_PLAYERS];
new gBRReleaseInterior[MAX_PLAYERS];
new gBRReleaseWorld[MAX_PLAYERS];
new gBRFinePending[MAX_PLAYERS];

forward BR_OnJailPointLoaded();
forward BR_OnLawPlayerLoaded(playerid, sessionToken);

stock bool:BR_LawIsPolice(playerid)
{
    return (IsValidLoggedPlayer(playerid) && gFaction[playerid] == BR_LAW_POLICE_FACTION && gFactionRank[playerid] >= 1 && gBRFactionDuty[playerid]);
}

stock bool:BR_LawIsMedic(playerid)
{
    return (IsValidLoggedPlayer(playerid) && gFaction[playerid] == BR_LAW_MEDIC_FACTION && gFactionRank[playerid] >= 1 && gBRFactionDuty[playerid]);
}

stock bool:BR_LawIsNearPlayer(playerid, targetid, Float:range)
{
    if (!IsValidLoggedPlayer(playerid) || !IsValidLoggedPlayer(targetid) || playerid == targetid) return false;
    if (GetPlayerVirtualWorld(playerid) != GetPlayerVirtualWorld(targetid)) return false;
    if (GetPlayerInterior(playerid) != GetPlayerInterior(targetid)) return false;
    new Float:x, Float:y, Float:z;
    GetPlayerPos(playerid, x, y, z);
    return (GetPlayerDistanceFromPoint(targetid, x, y, z) <= range);
}

stock BR_LawInit()
{
    gBRJailPointReady = false;
    mysql_tquery(g_SQL, "SELECT `x`,`y`,`z`,`interior`,`virtual_world` FROM `br_world_points` WHERE `point_name`='jail' LIMIT 1", "BR_OnJailPointLoaded");
    return 1;
}

stock BR_LawLoadPlayer(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new query[256];
    mysql_format(g_SQL, query, sizeof(query),
        "SELECT `wanted_level`,`jail_until`,`jail_release_x`,`jail_release_y`,`jail_release_z`,`jail_release_interior`,`jail_release_world` FROM `accounts` WHERE `id`=%d LIMIT 1",
        gAccountID[playerid]);
    mysql_tquery(g_SQL, query, "BR_OnLawPlayerLoaded", "ii", playerid, gSessionToken[playerid]);
    return 1;
}

public BR_OnLawPlayerLoaded(playerid, sessionToken)
{
    if (!IsValidLoggedPlayer(playerid) || gSessionToken[playerid] != sessionToken) return 1;
    new rows;
    cache_get_row_count(rows);
    if (rows <= 0) return 1;
    cache_get_value_name_int(0, "wanted_level", gBRWanted[playerid]);
    cache_get_value_name_int(0, "jail_until", gBRJailUntil[playerid]);
    cache_get_value_name_float(0, "jail_release_x", gBRReleaseX[playerid]);
    cache_get_value_name_float(0, "jail_release_y", gBRReleaseY[playerid]);
    cache_get_value_name_float(0, "jail_release_z", gBRReleaseZ[playerid]);
    cache_get_value_name_int(0, "jail_release_interior", gBRReleaseInterior[playerid]);
    cache_get_value_name_int(0, "jail_release_world", gBRReleaseWorld[playerid]);
    if (gBRWanted[playerid] > BR_LAW_MAX_WANTED) gBRWanted[playerid] = BR_LAW_MAX_WANTED;
    BR_MedicalSpawn(playerid);
    return 1;
}

public BR_OnJailPointLoaded()
{
    new rows;
    cache_get_row_count(rows);
    if (rows > 0)
    {
        cache_get_value_name_float(0, "x", gBRJailX);
        cache_get_value_name_float(0, "y", gBRJailY);
        cache_get_value_name_float(0, "z", gBRJailZ);
        cache_get_value_name_int(0, "interior", gBRJailInterior);
        cache_get_value_name_int(0, "virtual_world", gBRJailWorld);
        gBRJailPointReady = true;
    }
    return 1;
}

stock BR_LawSetJailPoint(playerid)
{
    if (!IsValidLoggedPlayer(playerid) || gAdmin[playerid] < 10)
        return SendClientMessage(playerid, COLOR_RED, "Òðåáóåòñÿ 10-é óðîâåíü àäìèíèñòðàòîðà."), 0;
    GetPlayerPos(playerid, gBRJailX, gBRJailY, gBRJailZ);
    gBRJailInterior = GetPlayerInterior(playerid);
    gBRJailWorld = GetPlayerVirtualWorld(playerid);
    gBRJailPointReady = true;
    new query[256];
    mysql_format(g_SQL, query, sizeof(query),
        "INSERT INTO `br_world_points` (`point_name`,`x`,`y`,`z`,`interior`,`virtual_world`) VALUES ('jail',%f,%f,%f,%d,%d) ON DUPLICATE KEY UPDATE `x`=VALUES(`x`),`y`=VALUES(`y`),`z`=VALUES(`z`),`interior`=VALUES(`interior`),`virtual_world`=VALUES(`virtual_world`)",
        gBRJailX, gBRJailY, gBRJailZ, gBRJailInterior, gBRJailWorld);
    mysql_tquery(g_SQL, query);
    return SendClientMessage(playerid, COLOR_GREEN, "Òî÷êà çàêëþ÷åíèÿ ñîõðàíåíà."), 1;
}

stock BR_LawSetWanted(playerid, targetid, stars, const reason[])
{
    if (!BR_LawIsPolice(playerid)) return SendClientMessage(playerid, COLOR_RED, "Òðåáóåòñÿ äåéñòâóþùàÿ ñëóæáà ïîëèöèè."), 0;
    if (!BR_LawIsNearPlayer(playerid, targetid, 15.0)) return SendClientMessage(playerid, COLOR_RED, "Èãðîê ñëèøêîì äàëåêî."), 0;
    if (stars < 1 || stars > BR_LAW_MAX_WANTED) return SendClientMessage(playerid, COLOR_RED, "Óðîâåíü ðîçûñêà: 1-6."), 0;
    gBRWanted[targetid] = stars;
    new name[MAX_PLAYER_NAME], officer[MAX_PLAYER_NAME], query[256], message[192];
    GetPlayerName(targetid, name, sizeof(name));
    GetPlayerName(playerid, officer, sizeof(officer));
    mysql_format(g_SQL, query, sizeof(query), "UPDATE `accounts` SET `wanted_level`=%d WHERE `id`=%d", stars, gAccountID[targetid]);
    mysql_tquery(g_SQL, query);
    format(message, sizeof(message), "Îðèåíòèðîâêà: %s (%d), óðîâåíü %d. Îñíîâàíèå: %s", name, targetid, stars, reason);
    for (new i = 0; i < MAX_PLAYERS; i++)
        if (IsValidLoggedPlayer(i) && gFaction[i] == BR_LAW_POLICE_FACTION) SendClientMessage(i, COLOR_ORANGE, message);
    format(message, sizeof(message), "Ñîòðóäíèê %s îáúÿâèë âàñ â ðîçûñê: %s", officer, reason);
    BR_UINotify(targetid, message, BR_UI_COLOR_RED);
    return 1;
}

stock BR_LawCuff(playerid, targetid, bool:cuffEnabled)
{
    if (!BR_LawIsPolice(playerid)) return BR_UINotify(playerid, "Òðåáóåòñÿ äåéñòâóþùàÿ ñëóæáà ïîëèöèè.", BR_UI_COLOR_RED);
    if (!BR_LawIsNearPlayer(playerid, targetid, 3.5)) return BR_UINotify(playerid, "Èãðîê ñëèøêîì äàëåêî.", BR_UI_COLOR_RED);
    if (cuffEnabled)
    {
        if (gBRCuffed[targetid]) return BR_UINotify(playerid, "Èãðîê óæå â íàðó÷íèêàõ.", BR_UI_COLOR_GOLD);
        gBRCuffed[targetid] = true;
        SetPlayerSpecialAction(targetid, SPECIAL_ACTION_CUFFED);
        TogglePlayerControllable(targetid, false);
        BR_UINotify(targetid, "Íà âàñ íàäåëè íàðó÷íèêè.", BR_UI_COLOR_RED);
        BR_UINotify(playerid, "Íàðó÷íèêè íàäåòû.", BR_UI_COLOR_GREEN);
    }
    else
    {
        if (!gBRCuffed[targetid]) return BR_UINotify(playerid, "Èãðîê íå â íàðó÷íèêàõ.", BR_UI_COLOR_GOLD);
        gBRCuffed[targetid] = false;
        SetPlayerSpecialAction(targetid, SPECIAL_ACTION_NONE);
        TogglePlayerControllable(targetid, true);
        BR_UINotify(targetid, "Ñ âàñ ñíÿëè íàðó÷íèêè.", BR_UI_COLOR_GREEN);
        BR_UINotify(playerid, "Íàðó÷íèêè ñíÿòû.", BR_UI_COLOR_GREEN);
    }
    return 1;
}

stock BR_LawFrisk(playerid, targetid)
{
    if (!BR_LawIsPolice(playerid)) return BR_UINotify(playerid, "Òðåáóåòñÿ äåéñòâóþùàÿ ñëóæáà ïîëèöèè.", BR_UI_COLOR_RED);
    if (!BR_LawIsNearPlayer(playerid, targetid, 2.5)) return BR_UINotify(playerid, "Èãðîê ñëèøêîì äàëåêî.", BR_UI_COLOR_RED);
    if (!gBRCuffed[targetid]) return BR_UINotify(playerid, "Äëÿ îáûñêà çàäåðæàííûé äîëæåí áûòü â íàðó÷íèêàõ.", BR_UI_COLOR_RED);
    new name[MAX_PLAYER_NAME], body[512], line[64];
    GetPlayerName(targetid, name, sizeof(name));
    format(body, sizeof(body), "Èãðîê: %s (%d)\nÍàëè÷íûå: $%d\nÓðîâåíü ðîçûñêà: %d\n\nÈÍÂÅÍÒÀÐÜ:\n", name, targetid, GetPlayerMoney(targetid), gBRWanted[targetid]);
    for (new i = 0; i < MAX_INVENTORY_ITEMS; i++)
    {
        if (gItemID[targetid][i] <= 0 || gItemAmount[targetid][i] <= 0) continue;
        new itemName[32];
        GetItemName(gItemID[targetid][i], itemName, sizeof(itemName));
        format(line, sizeof(line), "%s x%d\n", itemName, gItemAmount[targetid][i]);
        if (strlen(body) + strlen(line) < sizeof(body)) strcat(body, line, sizeof(body));
    }
    ShowPlayerDialog(playerid, BR_LAW_DIALOG_FINE + 10, DIALOG_STYLE_MSGBOX, "ÑËÓÆÅÁÍÛÉ ÎÁÛÑÊ", body, "Çàêðûòü", "");
    return 1;
}

stock BR_LawEscort(playerid, targetid)
{
    if (!BR_LawIsPolice(playerid) || !gBRCuffed[targetid])
        return BR_UINotify(playerid, "Íóæíà ñëóæáà ïîëèöèè è çàäåðæàííûé â íàðó÷íèêàõ.", BR_UI_COLOR_RED);
    if (!BR_LawIsNearPlayer(playerid, targetid, 4.0)) return BR_UINotify(playerid, "Èãðîê ñëèøêîì äàëåêî.", BR_UI_COLOR_RED);
    new Float:x, Float:y, Float:z, Float:a;
    GetPlayerPos(playerid, x, y, z);
    GetPlayerFacingAngle(playerid, a);
    x += floatsin(-a, degrees) * 1.2;
    y += floatcos(-a, degrees) * 1.2;
    SetPlayerPos(targetid, x, y, z);
    SetPlayerFacingAngle(targetid, a);
    SetPlayerInterior(targetid, GetPlayerInterior(playerid));
    SetPlayerVirtualWorld(targetid, GetPlayerVirtualWorld(playerid));
    return BR_UINotify(playerid, "Çàäåðæàííûé ñîïðîâîæäàåòñÿ ê âàì.", BR_UI_COLOR_GREEN), 1;
}

stock BR_LawArrest(playerid, targetid)
{
    if (!BR_LawIsPolice(playerid)) return BR_UINotify(playerid, "Òðåáóåòñÿ äåéñòâóþùàÿ ñëóæáà ïîëèöèè.", BR_UI_COLOR_RED);
    if (!BR_LawIsNearPlayer(playerid, targetid, 4.0)) return BR_UINotify(playerid, "Çàäåðæàííûé ñëèøêîì äàëåêî.", BR_UI_COLOR_RED);
    if (!gBRCuffed[targetid] || gBRWanted[targetid] <= 0)
        return BR_UINotify(playerid, "Äëÿ àðåñòà íóæíû íàðó÷íèêè è àêòèâíûé ðîçûñê.", BR_UI_COLOR_RED);
    if (!gBRJailPointReady)
        return BR_UINotify(playerid, "Òî÷êà ÊÏÇ íå íàñòðîåíà. Àäìèíèñòðàòîð: /setjailpoint.", BR_UI_COLOR_RED);
    GetPlayerPos(targetid, gBRReleaseX[targetid], gBRReleaseY[targetid], gBRReleaseZ[targetid]);
    gBRReleaseInterior[targetid] = GetPlayerInterior(targetid);
    gBRReleaseWorld[targetid] = GetPlayerVirtualWorld(targetid);
    new minutes = gBRWanted[targetid] * 2;
    if (minutes > BR_LAW_MAX_JAIL_MIN) minutes = BR_LAW_MAX_JAIL_MIN;
    gBRJailUntil[targetid] = gettime() + minutes * 60;
    gBRWanted[targetid] = 0;
    gBRCuffed[targetid] = false;
    SetPlayerSpecialAction(targetid, SPECIAL_ACTION_NONE);
    TogglePlayerControllable(targetid, true);
    SetPlayerInterior(targetid, gBRJailInterior);
    SetPlayerVirtualWorld(targetid, gBRJailWorld);
    SetPlayerPos(targetid, gBRJailX, gBRJailY, gBRJailZ);
    new query[160];
    mysql_format(g_SQL, query, sizeof(query),
        "UPDATE `accounts` SET `wanted_level`=0,`jail_until`=%d,`jail_release_x`=%f,`jail_release_y`=%f,`jail_release_z`=%f,`jail_release_interior`=%d,`jail_release_world`=%d WHERE `id`=%d",
        gBRJailUntil[targetid], gBRReleaseX[targetid], gBRReleaseY[targetid], gBRReleaseZ[targetid],
        gBRReleaseInterior[targetid], gBRReleaseWorld[targetid], gAccountID[targetid]);
    mysql_tquery(g_SQL, query);
    new message[128];
    format(message, sizeof(message), "Âû àðåñòîâàëè èãðîêà %d íà %d ìèíóò.", targetid, minutes);
    BR_UINotify(playerid, message, BR_UI_COLOR_GREEN);
    format(message, sizeof(message), "Âû àðåñòîâàíû íà %d ìèíóò.", minutes);
    BR_UINotify(targetid, message, BR_UI_COLOR_RED);
    return 1;
}

stock BR_LawRelease(targetid)
{
    if (!IsValidLoggedPlayer(targetid)) return 0;
    gBRJailUntil[targetid] = 0;
    new query[160];
    mysql_format(g_SQL, query, sizeof(query), "UPDATE `accounts` SET `jail_until`=0 WHERE `id`=%d", gAccountID[targetid]);
    mysql_tquery(g_SQL, query);
    SetPlayerInterior(targetid, gBRReleaseInterior[targetid]);
    SetPlayerVirtualWorld(targetid, gBRReleaseWorld[targetid]);
    SetPlayerPos(targetid, gBRReleaseX[targetid], gBRReleaseY[targetid], gBRReleaseZ[targetid]);
    TogglePlayerControllable(targetid, true);
    BR_UINotify(targetid, "Ñðîê çàêëþ÷åíèÿ îêîí÷åí. Âû îñâîáîæäåíû.", BR_UI_COLOR_GREEN);
    return 1;
}

stock BR_LawSetFine(playerid, targetid, amount, const reason[])
{
    if (!BR_LawIsPolice(playerid) || !BR_LawIsNearPlayer(playerid, targetid, 5.0))
        return BR_UINotify(playerid, "Íåäîñòàòî÷íî ïðàâ èëè èãðîê ñëèøêîì äàëåêî.", BR_UI_COLOR_RED);
    if (amount < 1 || amount > 50000) return BR_UINotify(playerid, "Øòðàô äîëæåí áûòü îò $1 äî $50 000.", BR_UI_COLOR_RED);
    if (GetPlayerMoney(targetid) < amount) return BR_UINotify(playerid, "Ó èãðîêà íåäîñòàòî÷íî íàëè÷íûõ.", BR_UI_COLOR_RED);
    RemovePlayerCash(targetid, amount);
    gBank[playerid] += amount / 2;
    SaveCharacter(targetid);
    SaveCharacter(playerid);
    new message[144];
    format(message, sizeof(message), "Âàì âûïèñàí øòðàô $%d. Îñíîâàíèå: %s", amount, reason);
    BR_UINotify(targetid, message, BR_UI_COLOR_RED);
    format(message, sizeof(message), "Øòðàô èãðîêó %d îôîðìëåí: $%d.", targetid, amount);
    BR_UINotify(playerid, message, BR_UI_COLOR_GREEN);
    return 1;
}

stock BR_MedicalHeal(playerid, targetid)
{
    if (!BR_LawIsMedic(playerid)) return BR_UINotify(playerid, "Òðåáóåòñÿ äåéñòâóþùàÿ ñëóæáà ìåäèöèíñêîé îðãàíèçàöèè.", BR_UI_COLOR_RED);
    if (!BR_LawIsNearPlayer(playerid, targetid, 4.0)) return BR_UINotify(playerid, "Ïàöèåíò ñëèøêîì äàëåêî.", BR_UI_COLOR_RED);
    if (gBRInjured[targetid]) return BR_UINotify(playerid, "Ïàöèåíòó òðåáóåòñÿ ïîëíîöåííàÿ ãîñïèòàëèçàöèÿ.", BR_UI_COLOR_GOLD);
    SetPlayerHealth(targetid, 100.0);
    SetPlayerArmour(targetid, 0.0);
    BR_UINotify(targetid, "Ìåäèöèíñêèé ñîòðóäíèê îêàçàë âàì ïîìîùü.", BR_UI_COLOR_GREEN);
    BR_UINotify(playerid, "Ïàöèåíò ñòàáèëèçèðîâàí.", BR_UI_COLOR_GREEN);
    return 1;
}

stock BR_MedicalSpawn(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (gBRJailUntil[playerid] > gettime() && gBRJailPointReady)
    {
        SetPlayerInterior(playerid, gBRJailInterior);
        SetPlayerVirtualWorld(playerid, gBRJailWorld);
        SetPlayerPos(playerid, gBRJailX, gBRJailY, gBRJailZ);
        TogglePlayerControllable(playerid, false);
        return 1;
    }
    if (gBRInjured[playerid])
    {
        SetPlayerHealth(playerid, 35.0);
        BR_UINotify(playerid, "Âû âîññòàíîâèëèñü ïîñëå òðàâìû. Îáðàòèòåñü â áîëüíèöó.", BR_UI_COLOR_GOLD);
        gBRInjured[playerid] = false;
    }
    return 1;
}

stock BR_LawOnSecond()
{
    new now = gettime();
    for (new playerid = 0; playerid < MAX_PLAYERS; playerid++)
    {
        if (!IsValidLoggedPlayer(playerid) || gBRJailUntil[playerid] <= 0) continue;
        if (gBRJailUntil[playerid] <= now)
        {
            BR_LawRelease(playerid);
            continue;
        }
        if (gBRJailPointReady)
        {
            if (GetPlayerInterior(playerid) != gBRJailInterior ||
                GetPlayerVirtualWorld(playerid) != gBRJailWorld ||
                GetPlayerDistanceFromPoint(playerid, gBRJailX, gBRJailY, gBRJailZ) > 8.0)
            {
                SetPlayerInterior(playerid, gBRJailInterior);
                SetPlayerVirtualWorld(playerid, gBRJailWorld);
                SetPlayerPos(playerid, gBRJailX, gBRJailY, gBRJailZ);
            }
            TogglePlayerControllable(playerid, false);
        }
    }
    return 1;
}

stock BR_LawCommand(playerid, const cmd[], const args[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new index, t[16], s[16], a[16], reason[128];
    if (!strcmp(cmd, "/setjailpoint", true)) return BR_LawSetJailPoint(playerid);
    if (!strcmp(cmd, "/cuff", true) || !strcmp(cmd, "/uncuff", true) || !strcmp(cmd, "/frisk", true) || !strcmp(cmd, "/escort", true) || !strcmp(cmd, "/arrest", true) || !strcmp(cmd, "/heal", true))
    {
        index = 0; GetToken(args, index, t, sizeof(t));
        if (!strlen(t)) return SendClientMessage(playerid, COLOR_ORANGE, "Óêàæèòå ID èãðîêà."), 1;
        new targetid = strval(t);
        if (!strcmp(cmd, "/cuff", true)) return BR_LawCuff(playerid, targetid, true);
        if (!strcmp(cmd, "/uncuff", true)) return BR_LawCuff(playerid, targetid, false);
        if (!strcmp(cmd, "/frisk", true)) return BR_LawFrisk(playerid, targetid);
        if (!strcmp(cmd, "/escort", true)) return BR_LawEscort(playerid, targetid);
        if (!strcmp(cmd, "/arrest", true)) return BR_LawArrest(playerid, targetid);
        return BR_MedicalHeal(playerid, targetid);
    }
    if (!strcmp(cmd, "/su", true))
    {
        index = 0; GetToken(args, index, t, sizeof(t)); GetToken(args, index, s, sizeof(s)); GetRemaining(args, index, reason, sizeof(reason));
        if (!strlen(t) || !strlen(s) || !strlen(reason))
            return SendClientMessage(playerid, COLOR_ORANGE, "Èñïîëüçîâàíèå: /su [id] [çâ¸çäû 1-6] [îñíîâàíèå]"), 1;
        return BR_LawSetWanted(playerid, strval(t), strval(s), reason);
    }
    if (!strcmp(cmd, "/ticket", true))
    {
        index = 0; GetToken(args, index, t, sizeof(t)); GetToken(args, index, a, sizeof(a)); GetRemaining(args, index, reason, sizeof(reason));
        if (!strlen(t) || !strlen(a) || !strlen(reason))
            return SendClientMessage(playerid, COLOR_ORANGE, "Èñïîëüçîâàíèå: /ticket [id] [ñóììà] [îñíîâàíèå]"), 1;
        return BR_LawSetFine(playerid, strval(t), strval(a), reason);
    }
    if (!strcmp(cmd, "/wanted", true))
    {
        index = 0; GetToken(args, index, t, sizeof(t));
        if (!strlen(t)) return SendClientMessage(playerid, COLOR_ORANGE, "Èñïîëüçîâàíèå: /wanted [id]"), 1;
        new targetid = strval(t), message[96];
        if (targetid < 0 || targetid >= MAX_PLAYERS || !IsValidLoggedPlayer(targetid)) return SendClientMessage(playerid, COLOR_RED, "Èãðîê íå íàéäåí."), 1;
        format(message, sizeof(message), "Èãðîê %d: óðîâåíü ðîçûñêà %d èç 6.", targetid, gBRWanted[targetid]);
        return SendClientMessage(playerid, COLOR_ORANGE, message), 1;
    }
    if (!strcmp(cmd, "/release", true))
    {
        if (gAdmin[playerid] < 10) return SendClientMessage(playerid, COLOR_RED, "Òðåáóåòñÿ 10-é óðîâåíü àäìèíèñòðàòîðà."), 1;
        index = 0; GetToken(args, index, t, sizeof(t));
        if (!strlen(t)) return SendClientMessage(playerid, COLOR_ORANGE, "Èñïîëüçîâàíèå: /release [id]"), 1;
        new targetid = strval(t);
        if (targetid < 0 || targetid >= MAX_PLAYERS || !IsValidLoggedPlayer(targetid)) return 0;
        return BR_LawRelease(targetid);
    }
    return 0;
}

stock BR_LawDialogResponse(playerid, dialogid, response, inputtext[])
{
    #pragma unused playerid
    #pragma unused response
    #pragma unused inputtext
    if (dialogid == BR_LAW_DIALOG_FINE + 10) return 1;
    return 0;
}

stock BR_LawOnConnect(playerid)
{
    gBRWanted[playerid] = 0;
    gBRCuffed[playerid] = false;
    gBRJailUntil[playerid] = 0;
    gBRInjured[playerid] = false;
    gBRReleaseX[playerid] = 0.0;
    gBRReleaseY[playerid] = 0.0;
    gBRReleaseZ[playerid] = 0.0;
    gBRReleaseInterior[playerid] = 0;
    gBRReleaseWorld[playerid] = 0;
    gBRFinePending[playerid] = 0;
    return 1;
}

stock BR_LawOnDisconnect(playerid)
{
    gBRCuffed[playerid] = false;
    gBRInjured[playerid] = false;
    return 1;
}
