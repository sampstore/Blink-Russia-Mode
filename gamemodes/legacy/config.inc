#if defined LEGACY_CONFIG_INCLUDED
    #endinput
#endif
#define LEGACY_CONFIG_INCLUDED

#define COLOR_WHITE   (0xFFFFFFFF)
#define COLOR_GREY    (0xAFAFAFFF)
#define COLOR_RED     (0xD71920FF)
#define COLOR_GREEN   (0x55CC55FF)
#define COLOR_CHAT    (0xE6E6E6FF)
#define COLOR_PLAYER  (0xFFFFFFFF)
#define COLOR_YELLOW  (0xF5D76EFF)
#define COLOR_ADMIN   (0xFF6B6BFF)

#define LEGACY_SPAWN_X (1481.0750)
#define LEGACY_SPAWN_Y (-1771.3218)
#define LEGACY_SPAWN_Z (18.7958)
#define LEGACY_SPAWN_A (0.0)
#define LEGACY_SPAWN_SF_X (-1985.3381)
#define LEGACY_SPAWN_SF_Y (138.8721)
#define LEGACY_SPAWN_SF_Z (27.6875)
#define LEGACY_SPAWN_SF_A (90.0)
#define LEGACY_SPAWN_LV_X (1699.2300)
#define LEGACY_SPAWN_LV_Y (1447.0200)
#define LEGACY_SPAWN_LV_Z (10.7656)
#define LEGACY_SPAWN_LV_A (90.0)

#define LEGACY_START_MONEY (5000)
#define LEGACY_START_BANK_MONEY (10000)
#define LEGACY_START_SKIN (23)
#define LEGACY_MIN_PASSWORD (6)
#define LEGACY_MAX_PASSWORD (64)
#define LEGACY_MAX_MONEY (1000000000)
#define PAYDAY_INTERVAL_MS (1800000)
#define DATABASE_AUTOSAVE_INTERVAL_MS (300000)
#define PAYDAY_BASE_SALARY (500)

#define JOB_NONE (0)
#define JOB_COURIER (1)
#define JOB_CENTER_X (1481.0750)
#define JOB_CENTER_Y (-1771.3218)
#define JOB_CENTER_Z (18.7958)

#define DIALOG_REGISTER (2100)
#define DIALOG_LOGIN (2101)
#define DIALOG_UNKNOWN_COMMAND (2102)
#define DIALOG_HELP (2103)
#define DIALOG_JOB_INFO (2104)
#define BCRYPT_COST (12)

#define MENU_MODE_NONE (0)
#define MENU_MODE_REGISTER (1)
#define MENU_MODE_LOGIN (2)
#define MENU_MODE_SPAWN (3)
#define MENU_MODE_CHECKING (4)
#define MENU_MODE_DATABASE_ERROR (5)

// Maze-Host MySQL connection.
// Host and username are based on the panel details previously supplied.
// Copy the exact database name, password and port from the MySQL section
// of the hosting panel. Do not use the game server's 127.0.0.1 as DB host.
#define MYSQL_HOST "node1.maze-host.ru"
#define MYSQL_USER "gs354125"
#define MYSQL_PASSWORD "PUT_MYSQL_PASSWORD_HERE"
#define MYSQL_DATABASE "PUT_EXACT_DATABASE_NAME_FROM_PANEL_HERE"
#define MYSQL_PORT (3306)
