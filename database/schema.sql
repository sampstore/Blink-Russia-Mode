-- Legacy RP 2.0 database baseline
-- Account persistence will be introduced with the MySQL module.
CREATE DATABASE IF NOT EXISTS legacy_rp
    CHARACTER SET utf8mb4
    COLLATE utf8mb4_unicode_ci;

USE legacy_rp;

CREATE TABLE IF NOT EXISTS accounts (
    id INT UNSIGNED NOT NULL AUTO_INCREMENT,
    username VARCHAR(24) NOT NULL,
    password_hash VARCHAR(255) NOT NULL,
    registered_at TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
    last_login TIMESTAMP NULL DEFAULT NULL,
    PRIMARY KEY (id),
    UNIQUE KEY uq_accounts_username (username)
) ENGINE=InnoDB;
