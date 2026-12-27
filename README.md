# Legacy RP 2.0

Clean-room SA-MP 0.3.7 R2 roleplay gamemode targeting a native Linux SA-MP server.

## Implemented systems

- MySQL-backed registration and login with bcrypt password hashes.
- Persistent character profile: level, cash, bank, skin, deaths, job, job rank, job experience and position; autosaved every five minutes and on player disconnect.
- Spawn selection for saved location, Los Santos, San Fierro and Las Venturas.
- Local IC chat with distance, interior and virtual-world filtering.
- RP action chat: /me, /do, /b, /low, /s and /w.
- Player economy: cash, bank balance, deposit, withdrawal, player-to-player payments and periodic payday.
- Courier job with a job-center start point, delivery checkpoints, rewards and rank progression.
- Account admin levels, admin chat, money adjustment, admin-level adjustment and player teleportation.
- Dialog-based help, statistics and unknown-command feedback.
- Modular Pawn source in gamemodes/legacy/.

## Dependencies

See docs/DEPENDENCIES.md. The project targets SA-MP 0.3.7 R2 and a Linux server. Install Linux .so plugins and matching Pawn includes; do not install Windows DLLs on the server.

Required plugins and includes:
- BlueG MySQL R41-4: mysql.so, a_mysql.inc
- sscanf: sscanf.so, sscanf2.inc
- bcrypt-samp: bcrypt-samp.so, bcrypt.inc
- Pawn.CMD: pawncmd.so, Pawn.CMD.inc
- Streamer: streamer.so, streamer.inc (currently reserved for dynamic world objects)
- CrashDetect: crashdetect.so (development)

## Installation

1. Install matching Linux plugins and compiler includes.
2. Create the database in the hosting control panel and select it in phpMyAdmin.
3. For a fresh database, import database/schema.sql into that selected database. The schema deliberately omits CREATE DATABASE and USE so it works with restricted hosting accounts.
4. For an existing Legacy RP database, take a backup and run database/migrations/001_economy_jobs_admin.sql once.
5. Copy scriptfiles/mysql.ini.example to scriptfiles/mysql.ini and fill in the real database host, username, password, database name and port. Keep the real mysql.ini private; it is ignored by Git.
6. Change the RCON password in server.cfg.
7. Compile gamemodes/legacy.pwn with the target Pawn compiler and upload the new legacy.amx.
8. Upload the real scriptfiles/mysql.ini to the server and start it. Inspect server_log.txt for the MySQL connection result.

## First administrator

New accounts receive admin level 0. After registering your account, grant the first administrator level 5 directly in MySQL using the exact in-game nickname:

UPDATE accounts SET admin_level = 5 WHERE username = 'Your_InGame_Nickname';

Take a backup before editing production account data. Never share the database password.

## Command reference

General: /help, /mm, /stats, /spawn
RP chat: normal chat, /me, /do, /b, /low, /s, /w
Economy: /balance, /deposit amount, /withdraw amount, /pay playerid amount
Work: /job, /job start, /job stop, /work
Admin: /a, /setmoney playerid amount, /setadmin playerid level, /goto playerid, /gethere playerid

## Limitations and verification

This is a playable RP core, not a feature-complete commercial RP network. It does not yet include vehicle ownership, houses, businesses, inventory, factions, police evidence, medical treatment, phone UI or anti-cheat.

The source has not yet been compiled or run with the target compiler/server in this environment. Complete docs/QA_CHECKLIST.md before public deployment. No claim of zero defects is made until compiler and runtime testing have passed.
