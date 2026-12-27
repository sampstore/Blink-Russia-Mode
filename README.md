# Legacy RP 2.0

Clean-room SA-MP 0.3.7 R2 roleplay gamemode targeting a native Linux SA-MP server.

## Included foundation

- MySQL-backed account registration and login.
- Password hashing and verification through bcrypt.
- Character creation and persistence (level, cash, skin, deaths, position).
- Per-player custom TextDraw HUD and clickable authentication/spawn menus.
- Russian Pawn UI strings are emitted as Windows-1251 byte escapes for SA-MP client compatibility.
- TextDraw-based registration and login screens; password entry uses a protected password dialog because SA-MP TextDraws cannot accept keyboard text input.
- TextDraw spawn-location selection shown only after account registration/login has completed.
- Dialog-based help, statistics, and unknown-command feedback.
- Pawn.CMD command processor.
- Local IC chat with distance/interior/virtual-world filtering.
- RP action channels: `/me`, `/do`, `/b`.
- Modular Pawn source in `gamemodes/legacy/`.

## Required server plugins

See [docs/DEPENDENCIES.md](docs/DEPENDENCIES.md). Binary plugins are not vendored in this repository; download matching Linux `.so` releases and copy them into the server's `plugins` directory.

## Includes

Install compiler includes in `pawno/include`: `a_mysql.inc`, `sscanf2.inc`, `bcrypt.inc`, `streamer.inc`, and `Pawn.CMD.inc` (included in source as `<Pawn.CMD>`). The SA-MP server package supplies `a_samp.inc`.

## Setup

1. Install the Linux plugin binaries and Pawn includes listed in the dependencies guide.
2. Import `database/schema.sql` into MariaDB/MySQL.
3. Create a database user and grant it access to the `legacy_rp` database.
4. Set the database constants in `gamemodes/legacy/config.inc`.
5. Change the RCON password in `server.cfg`.
6. Compile `gamemodes/legacy.pwn` using the SA-MP 0.3.7 Pawn compiler.
7. Start the server and check `server_log.txt`.

## Authentication and UI

On connection, the player is placed in spectator mode and immediately sees a connection-state panel while the account lookup runs. The panel then changes to registration or login. Database failures are shown in-game with a retry action rather than an immediate kick. After authentication, the player must select a spawn location; gameplay commands, local chat and the HUD remain locked until that selection is complete.

The registration, login and spawn panels share one TextDraw layout. Password entry still uses the protected SA-MP password dialog because TextDraws cannot receive keyboard text input.

## Verification status

This branch is source-updated but has not been compiled or runtime-tested in this environment. Compile using the target Pawn compiler and test on the target Linux server before public deployment.

## Security and status

- Passwords are stored as bcrypt hashes (cost 12).
- SQL string values are escaped with `mysql_format(..., %e)`.
- Replace all example credentials before deployment.
- This is an actively developed foundation, not a release-certified production gamemode. Compile and test on the target server before public deployment.
