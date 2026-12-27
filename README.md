# Legacy RP 2.0

A clean-room roleplay gamemode for **SA-MP 0.3.7 R2**.

## Current foundation

- Standalone gamemode entry point: `gamemodes/legacy.pwn`
- Modular Pawn source under `gamemodes/legacy/`
- Custom TextDraw server title and per-player HUD
- Local chat with distance, interior, and virtual-world checks
- Initial RP commands: `/help`, `/stats`, `/spawn`, `/me`, `/do`, `/b`
- No legacy gameplay systems copied from the previous gamemode

## Build

Compile `gamemodes/legacy.pwn` with the Pawn compiler distributed for SA-MP 0.3.7. The standard `a_samp` include is required.

Place the resulting `legacy.amx` in the server's `gamemodes` directory and use the included `server.cfg` as a starting point.

## Configuration

Change the placeholder `rcon_password` in `server.cfg` before running a public server.

## Roadmap

1. Account registration, login, and database persistence
2. Character creation and spawn selection
3. Inventory, vehicles, properties, and jobs
4. Factions, organizations, and administration
5. Complete custom TextDraw interface
