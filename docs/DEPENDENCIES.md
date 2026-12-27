# Legacy RP dependencies — Linux / SA-MP 0.3.7 R2

This project targets a native Linux SA-MP server. Install Linux `.so` plugins and matching Pawn includes. Do not use Windows DLL builds.

Copy plugin binaries into `plugins/` and Pawn include files into the compiler's `pawno/include/` directory.

## Required plugins and includes

| Component | Linux plugin | Pawn include | Purpose | Upstream |
|---|---|---|---|---|
| BlueG MySQL R41-4 | `mysql.so` | `a_mysql.inc` | Accounts and character persistence | https://github.com/pBlueG/SA-MP-MySQL/releases |
| sscanf | `sscanf.so` | `sscanf2.inc` | Parameter parsing | https://github.com/Y-Less/sscanf/releases |
| Streamer | `streamer.so` | `streamer.inc` | Dynamic world entities | https://github.com/samp-incognito/samp-streamer-plugin/releases |
| bcrypt-samp | `bcrypt-samp.so` | `bcrypt.inc` | Password hashing and verification | https://github.com/lassir/bcrypt-samp |
| Pawn.CMD | `pawncmd.so` | `Pawn.CMD.inc` | Command processor and command callbacks | https://github.com/katursis/Pawn.CMD |

## Development / diagnostics

| Component | Linux plugin | Include | Purpose | Upstream |
|---|---|---|---|---|
| CrashDetect | `crashdetect.so` | `crashdetect.inc` (optional) | Runtime errors and stack traces | https://github.com/sa-mp-kr/samp-plugin-crashdetect/releases |

CrashDetect is useful during development and may be removed from the production plugin list after testing.

## Include files

- `a_samp.inc` — supplied with the SA-MP server package.
- `a_mysql.inc` — supplied by BlueG MySQL.
- `sscanf2.inc` — supplied by sscanf.
- `streamer.inc` — supplied by Streamer.
- `bcrypt.inc` — supplied by bcrypt-samp.
- `Pawn.CMD.inc` — supplied in the `src/` directory of Pawn.CMD; include it as `#include <Pawn.CMD>`.

## MySQL connection settings

The gamemode uses BlueG MySQL R41-4 options. The connection port is configured with `mysql_init_options()` and `mysql_set_option(option_id, SERVER_PORT, MYSQL_PORT)`; it is not a fifth numeric argument to `mysql_connect`.

For Maze-Host, copy the exact host, database name, username, password and port from the server panel's **MySQL** section into `gamemodes/legacy/config.inc`. The game-server address and `127.0.0.1` are not automatically the database host. Recompile `gamemodes/legacy.pwn` after changing any included file, then upload the newly generated `.amx`.

## server.cfg

Linux plugin line:

```cfg
plugins mysql.so sscanf.so streamer.so bcrypt-samp.so pawncmd.so crashdetect.so
```

Some MySQL release packages distinguish dynamic and static plugin builds. Follow the selected release's Linux README and use its actual filename.

Do not download random re-uploads of plugin binaries. Verify that every `.so` loads on the target SA-MP 0.3.7 R2 server.
