-- Blink Russia RP schema
-- MySQL 5.7+/8.0, utf8mb4
-- Import this file into the database configured in blinkrp.pwn.

CREATE TABLE IF NOT EXISTS `accounts` (
    `id` INT UNSIGNED NOT NULL AUTO_INCREMENT,
    `username` VARCHAR(24) NOT NULL,
    `password_hash` CHAR(64) NOT NULL,
    `password_salt` CHAR(32) NOT NULL,
    `cash` INT NOT NULL DEFAULT 5000,
    `bank` INT NOT NULL DEFAULT 10000,
    `donate` INT NOT NULL DEFAULT 0,
    `skin` SMALLINT NOT NULL DEFAULT 0,
    `pos_x` FLOAT NOT NULL DEFAULT 1153.6,
    `pos_y` FLOAT NOT NULL DEFAULT -1770.2,
    `pos_z` FLOAT NOT NULL DEFAULT 16.6,
    `pos_a` FLOAT NOT NULL DEFAULT 0.0,
    `admin_level` TINYINT UNSIGNED NOT NULL DEFAULT 0,
    `faction_id` SMALLINT UNSIGNED NOT NULL DEFAULT 0,
    `faction_rank` TINYINT UNSIGNED NOT NULL DEFAULT 0,
    `job_id` TINYINT UNSIGNED NOT NULL DEFAULT 0,
    `level` SMALLINT UNSIGNED NOT NULL DEFAULT 1,
    `experience` INT UNSIGNED NOT NULL DEFAULT 0,
    `hunger` TINYINT UNSIGNED NOT NULL DEFAULT 100,
    `thirst` TINYINT UNSIGNED NOT NULL DEFAULT 100,
    `car_license` TINYINT(1) NOT NULL DEFAULT 0,
    `weapon_license` TINYINT(1) NOT NULL DEFAULT 0,
    `muted_until` INT UNSIGNED NOT NULL DEFAULT 0,
    `banned_until` INT UNSIGNED NOT NULL DEFAULT 0,
    `ban_reason` VARCHAR(128) NOT NULL DEFAULT '',
    `created_at` TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
    `last_login` TIMESTAMP NULL DEFAULT NULL,
    PRIMARY KEY (`id`),
    UNIQUE KEY `uq_accounts_username` (`username`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `player_items` (
    `account_id` INT UNSIGNED NOT NULL,
    `item_id` SMALLINT UNSIGNED NOT NULL,
    `amount` INT UNSIGNED NOT NULL DEFAULT 0,
    PRIMARY KEY (`account_id`, `item_id`),
    CONSTRAINT `fk_player_items_account` FOREIGN KEY (`account_id`) REFERENCES `accounts` (`id`) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `player_vehicles` (
    `id` INT UNSIGNED NOT NULL AUTO_INCREMENT,
    `account_id` INT UNSIGNED NOT NULL,
    `model` SMALLINT UNSIGNED NOT NULL,
    `color1` SMALLINT UNSIGNED NOT NULL DEFAULT 1,
    `color2` SMALLINT UNSIGNED NOT NULL DEFAULT 1,
    `x` FLOAT NOT NULL DEFAULT 0,
    `y` FLOAT NOT NULL DEFAULT 0,
    `z` FLOAT NOT NULL DEFAULT 0,
    `a` FLOAT NOT NULL DEFAULT 0,
    `fuel` TINYINT UNSIGNED NOT NULL DEFAULT 100,
    `plate` VARCHAR(8) NULL DEFAULT NULL,
    `created_at` TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
    PRIMARY KEY (`id`),
    KEY `idx_player_vehicles_account` (`account_id`),
    UNIQUE KEY `uq_player_vehicles_plate` (`plate`),
    CONSTRAINT `fk_player_vehicles_account` FOREIGN KEY (`account_id`) REFERENCES `accounts` (`id`) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `houses` (
    `id` INT UNSIGNED NOT NULL AUTO_INCREMENT,
    `owner_id` INT UNSIGNED NOT NULL DEFAULT 0,
    `price` INT UNSIGNED NOT NULL DEFAULT 100000,
    `x` FLOAT NOT NULL,
    `y` FLOAT NOT NULL,
    `z` FLOAT NOT NULL,
    `a` FLOAT NOT NULL DEFAULT 0,
    `interior` SMALLINT UNSIGNED NOT NULL DEFAULT 1,
    `locked` TINYINT(1) NOT NULL DEFAULT 1,
    `int_x` FLOAT NOT NULL DEFAULT 223.0,
    `int_y` FLOAT NOT NULL DEFAULT 1287.0,
    `int_z` FLOAT NOT NULL DEFAULT 1082.1,
    `int_a` FLOAT NOT NULL DEFAULT 0,
    PRIMARY KEY (`id`),
    KEY `idx_houses_owner` (`owner_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `businesses` (
    `id` INT UNSIGNED NOT NULL AUTO_INCREMENT,
    `owner_id` INT UNSIGNED NOT NULL DEFAULT 0,
    `price` INT UNSIGNED NOT NULL DEFAULT 250000,
    `safe_money` INT UNSIGNED NOT NULL DEFAULT 0,
    `x` FLOAT NOT NULL,
    `y` FLOAT NOT NULL,
    `z` FLOAT NOT NULL,
    PRIMARY KEY (`id`),
    KEY `idx_businesses_owner` (`owner_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `admin_logs` (
    `id` BIGINT UNSIGNED NOT NULL AUTO_INCREMENT,
    `admin_account_id` INT UNSIGNED NOT NULL,
    `target_account_id` INT UNSIGNED NOT NULL DEFAULT 0,
    `action` VARCHAR(32) NOT NULL,
    `details` VARCHAR(255) NOT NULL DEFAULT '',
    `created_at` TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
    PRIMARY KEY (`id`),
    KEY `idx_admin_logs_admin` (`admin_account_id`),
    KEY `idx_admin_logs_target` (`target_account_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

CREATE TABLE IF NOT EXISTS `factions` (
    `id` SMALLINT UNSIGNED NOT NULL AUTO_INCREMENT,
    `name` VARCHAR(48) NOT NULL,
    `leader_account_id` INT UNSIGNED NOT NULL DEFAULT 0,
    PRIMARY KEY (`id`),
    UNIQUE KEY `uq_factions_name` (`name`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

-- Optional starter locations. Delete these INSERTs if you want to configure
-- all properties manually. They are placed in Los Santos near the default spawn.
INSERT INTO `houses` (`owner_id`,`price`,`x`,`y`,`z`,`a`,`interior`,`locked`,`int_x`,`int_y`,`int_z`,`int_a`)
SELECT 0, 100000, 1150.0, -1765.0, 16.6, 90.0, 1, 1, 223.0, 1287.0, 1082.1, 0.0
WHERE NOT EXISTS (SELECT 1 FROM `houses` LIMIT 1);

INSERT INTO `businesses` (`owner_id`,`price`,`safe_money`,`x`,`y`,`z`)
SELECT 0, 250000, 0, 1140.0, -1765.0, 16.6
WHERE NOT EXISTS (SELECT 1 FROM `businesses` LIMIT 1);
