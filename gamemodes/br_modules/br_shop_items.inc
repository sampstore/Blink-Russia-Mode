#if defined _BLINK_BR_SHOP_ITEMS_INC
    #endinput
#endif
#define _BLINK_BR_SHOP_ITEMS_INC

/* Item catalog, store TextDraw and usable survival/utility items. */
#define ITEM_MEDKIT          (5)
#define ITEM_BANDAGE         (6)
#define ITEM_TOOLKIT         (7)
#define ITEM_LOCKPICK        (8)
#define ITEM_MATERIALS       (9)
#define ITEM_CLOTH           (10)
#define ITEM_COFFEE          (11)
#define ITEM_BURGER          (12)
#define ITEM_JUICE           (13)
#define ITEM_FISHING_ROD     (14)
#define ITEM_BAIT            (15)
#define ITEM_FISH            (16)
#define ITEM_PHONE_SIM       (17)
#define ITEM_HAND_RADIO      (18)
#define ITEM_DOCUMENT_FOLDER (19)

#define BR_SHOP_COUNT        (8)
#define BR_SHOP_TD_COUNT     (15)
#define BR_DLG_CRAFT         (5200)

enum E_BR_SHOP_TD
{
    BRSHOP_BG,
    BRSHOP_TOP,
    BRSHOP_TITLE,
    BRSHOP_BALANCE,
    BRSHOP_WATER,
    BRSHOP_FOOD,
    BRSHOP_MEDKIT,
    BRSHOP_BANDAGE,
    BRSHOP_TOOLKIT,
    BRSHOP_COFFEE,
    BRSHOP_BURGER,
    BRSHOP_JUICE,
    BRSHOP_MATERIALS,
    BRSHOP_CLOSE,
    BRSHOP_FOOTER
};

new PlayerText:gBRShopTD[MAX_PLAYERS][BR_SHOP_TD_COUNT];
new bool:gBRShopReady[MAX_PLAYERS];
new bool:gBRShopOpen[MAX_PLAYERS];
new gBRShopSelected[MAX_PLAYERS];

stock BR_ItemCatalogName(itemid, output[], outputSize)
{
    switch (itemid)
    {
        case ITEM_WATER: format(output, outputSize, "Бутылка воды");
        case ITEM_FOOD: format(output, outputSize, "Продукты");
        case ITEM_REPAIR_KIT: format(output, outputSize, "Ремкомплект");
        case ITEM_PHONE: format(output, outputSize, "Телефон");
        case ITEM_MEDKIT: format(output, outputSize, "Аптечка");
        case ITEM_BANDAGE: format(output, outputSize, "Бинт");
        case ITEM_TOOLKIT: format(output, outputSize, "Набор инструментов");
        case ITEM_LOCKPICK: format(output, outputSize, "Отмычка");
        case ITEM_MATERIALS: format(output, outputSize, "Материалы");
        case ITEM_CLOTH: format(output, outputSize, "Ткань");
        case ITEM_COFFEE: format(output, outputSize, "Кофе");
        case ITEM_BURGER: format(output, outputSize, "Бургер");
        case ITEM_JUICE: format(output, outputSize, "Сок");
        case ITEM_FISHING_ROD: format(output, outputSize, "Удочка");
        case ITEM_BAIT: format(output, outputSize, "Наживка");
        case ITEM_FISH: format(output, outputSize, "Рыба");
        case ITEM_PHONE_SIM: format(output, outputSize, "SIM-карта");
        case ITEM_HAND_RADIO: format(output, outputSize, "Рация");
        case ITEM_DOCUMENT_FOLDER: format(output, outputSize, "Папка документов");
        default: format(output, outputSize, "Неизвестный предмет");
    }
    return 1;
}

stock BR_ItemCatalogDescription(itemid, output[], outputSize)
{
    switch (itemid)
    {
        case ITEM_WATER: format(output, outputSize, "Восстанавливает жажду.");
        case ITEM_FOOD: format(output, outputSize, "Восстанавливает голод.");
        case ITEM_REPAIR_KIT: format(output, outputSize, "Ремонтирует автомобиль водителя.");
        case ITEM_PHONE: format(output, outputSize, "Устройство для личных сервисов.");
        case ITEM_MEDKIT: format(output, outputSize, "Восстанавливает здоровье до 100 HP.");
        case ITEM_BANDAGE: format(output, outputSize, "Останавливает кровотечение и лечит раны.");
        case ITEM_TOOLKIT: format(output, outputSize, "Инструменты для ремонта транспорта.");
        case ITEM_LOCKPICK: format(output, outputSize, "Инструмент для работы с замками.");
        case ITEM_MATERIALS: format(output, outputSize, "Ресурс для изготовления предметов.");
        case ITEM_CLOTH: format(output, outputSize, "Материал для изготовления бинтов.");
        case ITEM_COFFEE: format(output, outputSize, "Небольшое восстановление жажды и бодрости.");
        case ITEM_BURGER: format(output, outputSize, "Сытная еда для восстановления голода.");
        case ITEM_JUICE: format(output, outputSize, "Напиток для восстановления жажды.");
        case ITEM_FISHING_ROD: format(output, outputSize, "Инструмент для рыбалки.");
        case ITEM_BAIT: format(output, outputSize, "Расходный материал для рыбалки.");
        case ITEM_FISH: format(output, outputSize, "Свежая рыба. Можно продать в магазине.");
        case ITEM_PHONE_SIM: format(output, outputSize, "SIM-карта для мобильного телефона.");
        case ITEM_HAND_RADIO: format(output, outputSize, "Средство связи для сотрудников.");
        case ITEM_DOCUMENT_FOLDER: format(output, outputSize, "Личные документы персонажа.");
        default: format(output, outputSize, "Описание отсутствует.");
    }
    return 1;
}

stock BR_ItemCatalogPrice(itemid)
{
    switch (itemid)
    {
        case ITEM_WATER: return 60;
        case ITEM_FOOD: return 120;
        case ITEM_REPAIR_KIT: return 1800;
        case ITEM_MEDKIT: return 650;
        case ITEM_BANDAGE: return 180;
        case ITEM_TOOLKIT: return 2400;
        case ITEM_LOCKPICK: return 900;
        case ITEM_MATERIALS: return 250;
        case ITEM_CLOTH: return 90;
        case ITEM_COFFEE: return 75;
        case ITEM_BURGER: return 140;
        case ITEM_JUICE: return 85;
        case ITEM_FISHING_ROD: return 1250;
        case ITEM_BAIT: return 35;
        case ITEM_PHONE_SIM: return 300;
        case ITEM_HAND_RADIO: return 1100;
        case ITEM_DOCUMENT_FOLDER: return 100;
    }
    return 0;
}

stock BR_ShopCreateButton(playerid, E_BR_SHOP_TD:index, Float:x, Float:y, const label[], Float:right, Float:bottom, color, boxColor)
{
    gBRShopTD[playerid][index] = CreatePlayerTextDraw(playerid, x, y, label);
    PlayerTextDrawFont(playerid, gBRShopTD[playerid][index], 1);
    PlayerTextDrawLetterSize(playerid, gBRShopTD[playerid][index], 0.17, 0.92);
    PlayerTextDrawTextSize(playerid, gBRShopTD[playerid][index], right, bottom);
    PlayerTextDrawColor(playerid, gBRShopTD[playerid][index], color);
    PlayerTextDrawUseBox(playerid, gBRShopTD[playerid][index], 1);
    PlayerTextDrawBoxColor(playerid, gBRShopTD[playerid][index], boxColor);
    PlayerTextDrawSetOutline(playerid, gBRShopTD[playerid][index], 0);
    PlayerTextDrawSetShadow(playerid, gBRShopTD[playerid][index], 1);
    PlayerTextDrawSetSelectable(playerid, gBRShopTD[playerid][index], 1);
    return 1;
}

stock BR_ShopCreateLabel(playerid, E_BR_SHOP_TD:index, Float:x, Float:y, const label[], color, Float:sx = 0.16, Float:sy = 0.80)
{
    gBRShopTD[playerid][index] = CreatePlayerTextDraw(playerid, x, y, label);
    PlayerTextDrawFont(playerid, gBRShopTD[playerid][index], 1);
    PlayerTextDrawLetterSize(playerid, gBRShopTD[playerid][index], sx, sy);
    PlayerTextDrawColor(playerid, gBRShopTD[playerid][index], color);
    PlayerTextDrawSetOutline(playerid, gBRShopTD[playerid][index], 0);
    PlayerTextDrawSetShadow(playerid, gBRShopTD[playerid][index], 1);
    PlayerTextDrawSetProportional(playerid, gBRShopTD[playerid][index], 1);
    return 1;
}

stock BR_ShopCreate(playerid)
{
    if (gBRShopReady[playerid]) return 1;
    gBRShopTD[playerid][BRSHOP_BG] = CreatePlayerTextDraw(playerid, 110.0, 62.0, " ");
    PlayerTextDrawFont(playerid, gBRShopTD[playerid][BRSHOP_BG], 1);
    PlayerTextDrawLetterSize(playerid, gBRShopTD[playerid][BRSHOP_BG], 0.0, 1.0);
    PlayerTextDrawTextSize(playerid, gBRShopTD[playerid][BRSHOP_BG], 530.0, 380.0);
    PlayerTextDrawUseBox(playerid, gBRShopTD[playerid][BRSHOP_BG], 1);
    PlayerTextDrawBoxColor(playerid, gBRShopTD[playerid][BRSHOP_BG], BR_UI_COLOR_BG);
    gBRShopTD[playerid][BRSHOP_TOP] = CreatePlayerTextDraw(playerid, 110.0, 62.0, " ");
    PlayerTextDrawFont(playerid, gBRShopTD[playerid][BRSHOP_TOP], 1);
    PlayerTextDrawLetterSize(playerid, gBRShopTD[playerid][BRSHOP_TOP], 0.0, 0.35);
    PlayerTextDrawTextSize(playerid, gBRShopTD[playerid][BRSHOP_TOP], 530.0, 65.0);
    PlayerTextDrawUseBox(playerid, gBRShopTD[playerid][BRSHOP_TOP], 1);
    PlayerTextDrawBoxColor(playerid, gBRShopTD[playerid][BRSHOP_TOP], BR_UI_COLOR_ACCENT);
    BR_ShopCreateLabel(playerid, BRSHOP_TITLE, 136.0, 82.0, "BLINK MARKET  /  CITY STORE", BR_UI_COLOR_TEXT, 0.25, 1.15);
    BR_ShopCreateLabel(playerid, BRSHOP_BALANCE, 136.0, 111.0, "CASH: $0", BR_UI_COLOR_GREEN);
    BR_ShopCreateButton(playerid, BRSHOP_WATER, 136.0, 151.0, "WATER  /  $60", 318.0, 183.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_ShopCreateButton(playerid, BRSHOP_FOOD, 328.0, 151.0, "FOOD  /  $120", 502.0, 183.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_ShopCreateButton(playerid, BRSHOP_MEDKIT, 136.0, 199.0, "MEDKIT  /  $650", 318.0, 231.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_ShopCreateButton(playerid, BRSHOP_BANDAGE, 328.0, 199.0, "BANDAGE  /  $180", 502.0, 231.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_ShopCreateButton(playerid, BRSHOP_TOOLKIT, 136.0, 247.0, "TOOLKIT  /  $2 400", 318.0, 279.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_ShopCreateButton(playerid, BRSHOP_COFFEE, 328.0, 247.0, "COFFEE  /  $75", 502.0, 279.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_ShopCreateButton(playerid, BRSHOP_BURGER, 136.0, 295.0, "BURGER  /  $140", 318.0, 327.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_ShopCreateButton(playerid, BRSHOP_JUICE, 328.0, 295.0, "JUICE  /  $85", 502.0, 327.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL2);
    BR_ShopCreateButton(playerid, BRSHOP_MATERIALS, 136.0, 343.0, "MATERIALS  /  $250", 318.0, 375.0, BR_UI_COLOR_TEXT, BR_UI_COLOR_PANEL);
    BR_ShopCreateButton(playerid, BRSHOP_CLOSE, 464.0, 82.0, "CLOSE", 502.0, 108.0, BR_UI_COLOR_TEXT, 0x55303AFF);
    BR_ShopCreateLabel(playerid, BRSHOP_FOOTER, 136.0, 393.0, "ITEMS ARE STORED IN YOUR PERSONAL INVENTORY", BR_UI_COLOR_MUTED, 0.11, 0.58);
    gBRShopReady[playerid] = true;
    gBRShopOpen[playerid] = false;
    return 1;
}

stock BR_ShopOpen(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    BR_ShopCreate(playerid);
    BR_UIHidePanel(playerid);
    if (gInventoryOpen[playerid]) HideInventory(playerid);
    new text[48];
    format(text, sizeof(text), "CASH: $%d", GetPlayerMoney(playerid));
    PlayerTextDrawSetString(playerid, gBRShopTD[playerid][BRSHOP_BALANCE], text);
    gBRShopOpen[playerid] = true;
    for (new i = 0; i < BR_SHOP_TD_COUNT; i++) PlayerTextDrawShow(playerid, gBRShopTD[playerid][i]);
    SelectTextDraw(playerid, BR_UI_COLOR_ACCENT);
    return 1;
}

stock BR_ShopClose(playerid)
{
    if (!gBRShopReady[playerid] || !gBRShopOpen[playerid]) return 0;
    for (new i = 0; i < BR_SHOP_TD_COUNT; i++) PlayerTextDrawHide(playerid, gBRShopTD[playerid][i]);
    gBRShopOpen[playerid] = false;
    CancelSelectTextDraw(playerid);
    return 1;
}

stock BR_ShopBuy(playerid, itemid, amount = 1)
{
    if (!IsValidLoggedPlayer(playerid) || amount < 1 || amount > 20) return 0;
    new price = BR_ItemCatalogPrice(itemid);
    if (price <= 0) return BR_UINotify(playerid, "Этот предмет нельзя купить в магазине.", BR_UI_COLOR_RED);
    if (price > 2000000000 / amount) return 0;
    new total = price * amount;
    if (GetPlayerMoney(playerid) < total) return BR_UINotify(playerid, "Недостаточно наличных.", BR_UI_COLOR_RED);
    if (!AddItem(playerid, itemid, amount)) return BR_UINotify(playerid, "В инвентаре нет свободного места.", BR_UI_COLOR_RED);
    if (!RemovePlayerCash(playerid, total))
    {
        RemoveItem(playerid, itemid, amount);
        return 0;
    }
    SaveCharacter(playerid);
    new name[40], message[128];
    BR_ItemCatalogName(itemid, name, sizeof(name));
    format(message, sizeof(message), "Покупка: %s x%d за $%d.", name, amount, total);
    BR_UINotify(playerid, message, BR_UI_COLOR_GREEN);
    if (gBRShopReady[playerid])
    {
        format(message, sizeof(message), "CASH: $%d", GetPlayerMoney(playerid));
        PlayerTextDrawSetString(playerid, gBRShopTD[playerid][BRSHOP_BALANCE], message);
    }
    return 1;
}

stock BR_ShopOnClick(playerid, PlayerText:clicked)
{
    if (!gBRShopOpen[playerid] || !gBRShopReady[playerid]) return 0;
    if (clicked == gBRShopTD[playerid][BRSHOP_WATER]) return BR_ShopBuy(playerid, ITEM_WATER);
    if (clicked == gBRShopTD[playerid][BRSHOP_FOOD]) return BR_ShopBuy(playerid, ITEM_FOOD);
    if (clicked == gBRShopTD[playerid][BRSHOP_MEDKIT]) return BR_ShopBuy(playerid, ITEM_MEDKIT);
    if (clicked == gBRShopTD[playerid][BRSHOP_BANDAGE]) return BR_ShopBuy(playerid, ITEM_BANDAGE);
    if (clicked == gBRShopTD[playerid][BRSHOP_TOOLKIT]) return BR_ShopBuy(playerid, ITEM_TOOLKIT);
    if (clicked == gBRShopTD[playerid][BRSHOP_COFFEE]) return BR_ShopBuy(playerid, ITEM_COFFEE);
    if (clicked == gBRShopTD[playerid][BRSHOP_BURGER]) return BR_ShopBuy(playerid, ITEM_BURGER);
    if (clicked == gBRShopTD[playerid][BRSHOP_JUICE]) return BR_ShopBuy(playerid, ITEM_JUICE);
    if (clicked == gBRShopTD[playerid][BRSHOP_MATERIALS]) return BR_ShopBuy(playerid, ITEM_MATERIALS);
    if (clicked == gBRShopTD[playerid][BRSHOP_CLOSE]) return BR_ShopClose(playerid);
    return 0;
}

stock BR_ShopOnEscape(playerid, Text:clickedid)
{
    if (clickedid == Text:INVALID_TEXT_DRAW && gBRShopOpen[playerid])
    {
        BR_ShopClose(playerid);
        return 1;
    }
    return 0;
}

stock BR_ShopOnConnect(playerid)
{
    gBRShopReady[playerid] = false;
    gBRShopOpen[playerid] = false;
    gBRShopSelected[playerid] = 0;
    return 1;
}

stock BR_ShopDestroy(playerid)
{
    if (!gBRShopReady[playerid]) return 0;
    if (gBRShopOpen[playerid]) CancelSelectTextDraw(playerid);
    for (new i = 0; i < BR_SHOP_TD_COUNT; i++) PlayerTextDrawDestroy(playerid, gBRShopTD[playerid][i]);
    gBRShopReady[playerid] = false;
    gBRShopOpen[playerid] = false;
    return 1;
}

stock BR_UseCatalogItem(playerid, slot)
{
    if (!IsValidLoggedPlayer(playerid) || slot < 0 || slot >= INVENTORY_SLOT_COUNT) return 0;
    new itemid = gItemID[playerid][slot];
    if (itemid < ITEM_MEDKIT || itemid > ITEM_JUICE) return 0;
    if (gItemAmount[playerid][slot] <= 0) return 0;
    switch (itemid)
    {
        case ITEM_MEDKIT:
        {
            new Float:health;
            GetPlayerHealth(playerid, health);
            if (health >= 100.0) return BR_UINotify(playerid, "Здоровье уже полное.", BR_UI_COLOR_GOLD), 1;
            RemoveItem(playerid, itemid, 1);
            SetPlayerHealth(playerid, 100.0);
        }
        case ITEM_BANDAGE:
        {
            if (gBRInjured[playerid]) gBRInjured[playerid] = false;
            RemoveItem(playerid, itemid, 1);
            new Float:health;
            GetPlayerHealth(playerid, health);
            if (health < 65.0) SetPlayerHealth(playerid, health + 35.0);
            else SetPlayerHealth(playerid, 100.0);
        }
        case ITEM_TOOLKIT:
        {
            if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
                return BR_UINotify(playerid, "Для использования набора сядьте за руль.", BR_UI_COLOR_RED), 1;
            RemoveItem(playerid, itemid, 1);
            RepairVehicle(GetPlayerVehicleID(playerid));
            SetVehicleHealth(GetPlayerVehicleID(playerid), 1000.0);
        }
        case ITEM_COFFEE:
        {
            RemoveItem(playerid, itemid, 1);
            gThirst[playerid] += 10;
            if (gThirst[playerid] > 100) gThirst[playerid] = 100;
        }
        case ITEM_BURGER:
        {
            RemoveItem(playerid, itemid, 1);
            gHunger[playerid] += 35;
            if (gHunger[playerid] > 100) gHunger[playerid] = 100;
        }
        case ITEM_JUICE:
        {
            RemoveItem(playerid, itemid, 1);
            gThirst[playerid] += 35;
            if (gThirst[playerid] > 100) gThirst[playerid] = 100;
        }
    }
    SaveCharacter(playerid);
    RefreshInventoryTextDraw(playerid);
    BR_UIRefreshHUD(playerid);
    BR_UINotify(playerid, "Предмет использован.", BR_UI_COLOR_GREEN);
    return 1;
}

stock BR_ShopCommand(playerid, const cmd[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (!strcmp(cmd, "/storeui", true) || !strcmp(cmd, "/itemstore", true))
        return BR_ShopOpen(playerid);
    return 0;
}

stock BR_ShopDialogResponse(playerid, dialogid, response, listitem)
{
    if (dialogid != BR_DLG_CRAFT) return 0;
    if (!IsValidLoggedPlayer(playerid) || !response) return 1;
    if (listitem == 0)
    {
        if (!RemoveItem(playerid, ITEM_CLOTH, 1)) return BR_UINotify(playerid, "Нужна 1 единица ткани.", BR_UI_COLOR_RED), 1;
        if (!AddItem(playerid, ITEM_BANDAGE, 1)) { AddItem(playerid, ITEM_CLOTH, 1); return BR_UINotify(playerid, "Нет места в инвентаре.", BR_UI_COLOR_RED), 1; }
    }
    else if (listitem == 1)
    {
        if (GetItemSlot(playerid, ITEM_MATERIALS) == -1 || GetItemSlot(playerid, ITEM_TOOLKIT) == -1)
            return BR_UINotify(playerid, "Нужны материалы и набор инструментов.", BR_UI_COLOR_RED), 1;
        if (!RemoveItem(playerid, ITEM_MATERIALS, 3)) return BR_UINotify(playerid, "Нужно 3 материала.", BR_UI_COLOR_RED), 1;
        if (!AddItem(playerid, ITEM_REPAIR_KIT, 1)) { AddItem(playerid, ITEM_MATERIALS, 3); return BR_UINotify(playerid, "Нет места в инвентаре.", BR_UI_COLOR_RED), 1; }
    }
    SaveCharacter(playerid);
    RefreshInventoryTextDraw(playerid);
    return BR_UINotify(playerid, "Предмет изготовлен.", BR_UI_COLOR_GREEN), 1;
}

