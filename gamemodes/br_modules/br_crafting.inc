#if defined _BLINK_BR_CRAFTING_INC
    #endinput
#endif
#define _BLINK_BR_CRAFTING_INC

/* Workbench recipes. Ingredients are consumed only after output capacity is checked. */
#define BR_CRAFT_DIALOG             (6300)
#define BR_CRAFT_RECIPE_COUNT        (6)
#define BR_CRAFT_COOLDOWN            (4)

new gBRCraftLastTick[MAX_PLAYERS];
new gBRCraftSelected[MAX_PLAYERS];
new gBRCraftCompletions[MAX_PLAYERS];

stock BR_CraftRecipeName(recipeid, output[], outputSize)
{
    switch (recipeid)
    {
        case 1: format(output, outputSize, "Бинт x2");
        case 2: format(output, outputSize, "Аптечка x1");
        case 3: format(output, outputSize, "Ремкомплект x1");
        case 4: format(output, outputSize, "Отмычка x1");
        case 5: format(output, outputSize, "Кофе x2");
        case 6: format(output, outputSize, "Набор материалов x1");
        default: format(output, outputSize, "Неизвестный рецепт");
    }
    return 1;
}

stock BR_CraftRecipeOutput(recipeid, &itemid, &amount)
{
    switch (recipeid)
    {
        case 1: { itemid = ITEM_BANDAGE; amount = 2; }
        case 2: { itemid = ITEM_MEDKIT; amount = 1; }
        case 3: { itemid = ITEM_REPAIR_KIT; amount = 1; }
        case 4: { itemid = ITEM_LOCKPICK; amount = 1; }
        case 5: { itemid = ITEM_COFFEE; amount = 2; }
        case 6: { itemid = ITEM_MATERIALS; amount = 1; }
        default: { itemid = 0; amount = 0; return 0; }
    }
    return 1;
}

stock BR_CraftIngredient(recipeid, ingredient, &itemid, &amount)
{
    itemid = 0;
    amount = 0;
    switch (recipeid)
    {
        case 1:
        {
            if (ingredient == 0) { itemid = ITEM_CLOTH; amount = 1; }
            else if (ingredient == 1) { itemid = ITEM_MATERIALS; amount = 1; }
        }
        case 2:
        {
            if (ingredient == 0) { itemid = ITEM_MATERIALS; amount = 3; }
            else if (ingredient == 1) { itemid = ITEM_CLOTH; amount = 2; }
            else if (ingredient == 2) { itemid = ITEM_BANDAGE; amount = 1; }
        }
        case 3:
        {
            if (ingredient == 0) { itemid = ITEM_MATERIALS; amount = 4; }
            else if (ingredient == 1) { itemid = ITEM_TOOLKIT; amount = 1; }
        }
        case 4:
        {
            if (ingredient == 0) { itemid = ITEM_MATERIALS; amount = 2; }
            else if (ingredient == 1) { itemid = ITEM_CLOTH; amount = 1; }
        }
        case 5:
        {
            if (ingredient == 0) { itemid = ITEM_COFFEE; amount = 1; }
            else if (ingredient == 1) { itemid = ITEM_JUICE; amount = 1; }
        }
        case 6:
        {
            if (ingredient == 0) { itemid = ITEM_MATERIALS; amount = 2; }
            else if (ingredient == 1) { itemid = ITEM_FISH; amount = 1; }
        }
    }
    return (itemid > 0 && amount > 0);
}

stock BR_CraftCountIngredients(recipeid)
{
    new count = 0, itemid, amount;
    for (new i = 0; i < 4; i++)
        if (BR_CraftIngredient(recipeid, i, itemid, amount)) count++;
    return count;
}

stock BR_CraftCheckIngredients(playerid, recipeid)
{
    new itemid, amount;
    for (new ingredient = 0; ingredient < BR_CraftCountIngredients(recipeid); ingredient++)
    {
        if (!BR_CraftIngredient(recipeid, ingredient, itemid, amount)) return 0;
        new slot = GetItemSlot(playerid, itemid);
        if (slot == -1 || gItemAmount[playerid][slot] < amount) return 0;
    }
    return 1;
}

stock BR_CraftConsumeIngredients(playerid, recipeid)
{
    new itemid, amount, consumed[4], consumedAmount[4], count = 0;
    for (new ingredient = 0; ingredient < BR_CraftCountIngredients(recipeid); ingredient++)
    {
        if (!BR_CraftIngredient(recipeid, ingredient, itemid, amount)) return 0;
        if (!RemoveItem(playerid, itemid, amount))
        {
            for (new rollback = 0; rollback < count; rollback++) AddItem(playerid, consumed[rollback], consumedAmount[rollback]);
            return 0;
        }
        consumed[count] = itemid;
        consumedAmount[count++] = amount;
    }
    return 1;
}

stock BR_CraftOpen(playerid)
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    new point = BR_WorldFindNearest(playerid, BR_WORLD_TYPE_WORKBENCH, BR_WORLD_SERVICE_RANGE);
    if (point == -1) return BR_UINotify(playerid, "Рабочий стол находится не рядом с вами.", BR_UI_COLOR_RED);
    new body[700];
    format(body, sizeof(body),
        "1. Бинт x2  | ткань x1 + материалы x1\n\
2. Аптечка x1 | материалы x3 + ткань x2 + бинт x1\n\
3. Ремкомплект x1 | материалы x4 + набор инструментов x1\n\
4. Отмычка x1 | материалы x2 + ткань x1\n\
5. Кофе x2 | кофе x1 + сок x1\n\
6. Материалы x1 | материалы x2 + рыба x1");
    ShowPlayerDialog(playerid, BR_CRAFT_DIALOG, DIALOG_STYLE_LIST, "BLINK WORKSHOP  /  РЕЦЕПТЫ", body, "Изготовить", "Закрыть");
    return 1;
}

stock BR_CraftExecute(playerid, recipeid)
{
    if (!IsValidLoggedPlayer(playerid) || recipeid < 1 || recipeid > BR_CRAFT_RECIPE_COUNT) return 0;
    if (BR_WorldFindNearest(playerid, BR_WORLD_TYPE_WORKBENCH, BR_WORLD_SERVICE_RANGE) == -1)
        return BR_UINotify(playerid, "Для изготовления нужно находиться у рабочего стола.", BR_UI_COLOR_RED);
    if (gBRCraftLastTick[playerid] != 0 && gettime() - gBRCraftLastTick[playerid] < BR_CRAFT_COOLDOWN)
        return BR_UINotify(playerid, "Подождите перед следующим изготовлением.", BR_UI_COLOR_GOLD);
    new outputItem, outputAmount;
    if (!BR_CraftRecipeOutput(recipeid, outputItem, outputAmount)) return 0;
    new outputSlot = GetItemSlot(playerid, outputItem);
    if (outputSlot == -1)
    {
        new freeSlot = -1;
        for (new slot = 0; slot < MAX_INVENTORY_ITEMS; slot++)
            if (gItemID[playerid][slot] == 0) { freeSlot = slot; break; }
        if (freeSlot == -1) return BR_UINotify(playerid, "В инвентаре нет свободного места для результата.", BR_UI_COLOR_RED);
    }
    if (!BR_CraftCheckIngredients(playerid, recipeid))
        return BR_UINotify(playerid, "Не хватает ингредиентов по рецепту.", BR_UI_COLOR_RED);
    if (!BR_CraftConsumeIngredients(playerid, recipeid))
        return BR_UINotify(playerid, "Не удалось списать ингредиенты. Повторите попытку.", BR_UI_COLOR_RED);
    if (!AddItem(playerid, outputItem, outputAmount))
        return BR_UINotify(playerid, "Результат не помещается в инвентарь. Проверьте свободные ячейки.", BR_UI_COLOR_RED);
    gBRCraftLastTick[playerid] = gettime();
    gBRCraftCompletions[playerid]++;
    SaveCharacter(playerid);
    new name[48], message[128];
    BR_CraftRecipeName(recipeid, name, sizeof(name));
    format(message, sizeof(message), "Изготовлено: %s. Всего создано предметов: %d.", name, gBRCraftCompletions[playerid]);
    BR_UINotify(playerid, message, BR_UI_COLOR_GREEN);
    return 1;
}

stock BR_CraftDialogResponse(playerid, dialogid, response, listitem)
{
    if (dialogid != BR_CRAFT_DIALOG) return 0;
    if (!response) return 1;
    return BR_CraftExecute(playerid, listitem + 1);
}

stock BR_CraftCommand(playerid, const cmd[])
{
    if (!IsValidLoggedPlayer(playerid)) return 0;
    if (!strcmp(cmd, "/craft", true) || !strcmp(cmd, "/workbench", true)) return BR_CraftOpen(playerid);
    return 0;
}

stock BR_CraftOnConnect(playerid)
{
    gBRCraftLastTick[playerid] = 0;
    gBRCraftSelected[playerid] = -1;
    gBRCraftCompletions[playerid] = 0;
    return 1;
}
