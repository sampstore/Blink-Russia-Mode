# Legacy RP 2.0

Clean-room SA-MP 0.3.7 R2 roleplay gamemode.

## Included foundation

- MySQL-backed account registration and login.
- Password hashing and verification through bcrypt.
- Character creation and persistence (level, cash, skin, deaths, position).
- Per-player custom TextDraw HUD.
- Local IC chat with distance/interior/virtual-world filtering.
- RP action channels: `/me`, `/do`, `/b`.
- Modular Pawn source in `gamemodes/legacy/`.

## Required server plugins

See [docs/DEPENDENCIES.md](docs/DEPENDENCIES.md). Binary plugins are not vendored in this repository; download the matching release for your OS and copy them into the server's `plugins` directory.

## Includes

The compiler include files must be installed in `pawno/include`:
`a_mysql.inc`, `sscanf2.inc`, `bcrypt.inc`, and `streamer.inc`.
The SA-MP server package supplies `a_samp.inc).

## Setup

1. Install the plugin binaries and Pawn includes listed in the dependencies guide.
2. Import `database/schema.sql` into MariaDB/MySQL.
3. Create a database user and grant it access to the `legacy_rp` database.
4. Set the database constants in `gamemodes/legacy/config.inc`.
5. Change the RCON password in `server.cfg`.
6. Compile `gamemodes/legacy.pwn` using the SA-MP 0.3.7 Pawn compiler.
7. Start the server and check `server_log.txt`.

## Security notes

- Passwords are stored as bcrypt hashes (cost 12).
- SQL string values are escaped with `mysql_format(..., %e)`.
- Replace all example credentials before deployment.
- Do not expose RCON or database credentials in public repositories.

## Status

This is an actively developed foundation, not a release-certified production gamemode. Compile and test it on the target server before public deployment. The next milestones are inventory, jobs, vehicles, properties, factions, economy transactions, admin tooling, and expanded UI.
