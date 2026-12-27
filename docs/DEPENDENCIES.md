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

The gamemode reads its connection settings at runtime from `scriptfiles/mysql.ini` using the standard SA-MP file natives. It opens `mysql.ini` with `fopen("mysql.ini", io_read)`; SA-MP resolves a bare filename inside the server's `scriptfiles/` directory.

Copy `scriptfiles/mysql.ini.example` to `scriptfiles/mysql.ini` and fill in these keys:

```ini
host=YOUR_MYSQL_HOST
user=YOUR_MYSQL_USERNAME
password=YOUR_MYSQL_PASSWORD
database=YOUR_DATABASE_NAME
port=3306
```

The parser accepts `host` or `hostname`, `user` or `username`, `password` or `pass`, and `database`, `dbname` or `db`. It ignores blank lines, `;` and `#` comments, and section headings such as `[mysql]`. Port defaults to `3306` when omitted.

For hosted databases, copy the exact host, database name, username, password and port from the hosting control panel's MySQL section. Use `127.0.0.1` only when the host explicitly specifies that the database is local to the game server. Never commit the real `mysql.ini`; `.gitignore` excludes it. Recompile `gamemodes/legacy.pwn` after changing Pawn source, then upload the newly generated `.amx` and the private `scriptfiles/mysql.ini`.

## server.cfg

Linux plugin line:

```cfg
plugins mysql.so sscanf.so streamer.so bcrypt-samp.so pawncmd.so crashdetect.so
```

Some MySQL release packages distinguish dynamic and static plugin builds. Follow the selected release's Linux README and use its actual filename.

Do not download random re-uploads of plugin binaries. Verify that every `.so` loads on the target SA-MP 0.3.7 R2 server.
